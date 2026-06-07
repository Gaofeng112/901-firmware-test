#include <math.h>
#include <stdlib.h>

#include "bm3883yarab.h"
#include "npu.h"
#include "post_proc_tools.h"

// OUPUT_CONF_THRESH = inverse_sigmoid(CONF_THRESH)
// RADIX_REAL = 2 ^ RADIX
// OUTPUT_CONF_THRESH_INT = inverse_sigmoid(CONF_THRESH) * RADIX_REAL

#define YOLOV8S_CONF_THRESH 0.25
#define YOLOV8S_OUTPUT_4_RADIX 10
#define YOLOV8S_OUTPUT_4_RADIX_REAL 1024
#define YOLOV8S_OUTPUT_4_CONF_THRESH_INT -1125
#define YOLOV8S_OUTPUT_2_RADIX 10
#define YOLOV8S_OUTPUT_2_RADIX_REAL 1024
#define YOLOV8S_OUTPUT_2_CONF_THRESH_INT -1125
#define YOLOV8S_OUTPUT_0_RADIX 10
#define YOLOV8S_OUTPUT_0_RADIX_REAL 1024
#define YOLOV8S_OUTPUT_0_CONF_THRESH_INT -1125
#define YOLOV8S_OUTPUT_5_RADIX 11
#define YOLOV8S_OUTPUT_3_RADIX 11
#define YOLOV8S_OUTPUT_1_RADIX 11
#define YOLOV8S_IOU_THRESH 0.70

#define YOLOV8S_CLASS_NUM 80
#define YOLOV8S_IMG_INPUT_H_W 640
#define YOLOV8S_STRIDE_0 8
#define YOLOV8S_STRIDE_1 16
#define YOLOV8S_STRIDE_2 32

#define YOLOV8S_OUTPUT_FEAT_SHAPE_0 (YOLOV8S_IMG_INPUT_H_W / YOLOV8S_STRIDE_0)
#define YOLOV8S_OUTPUT_FEAT_SHAPE_1 (YOLOV8S_IMG_INPUT_H_W / YOLOV8S_STRIDE_1)
#define YOLOV8S_OUTPUT_FEAT_SHAPE_2 (YOLOV8S_IMG_INPUT_H_W / YOLOV8S_STRIDE_2)

#define YOLOV8S_OUTPUT_SHAPE_0 (4 + YOLOV8S_CLASS_NUM)
#define YOLOV8S_OUTPUT_SHAPE_1 (YOLOV8S_OUTPUT_FEAT_SHAPE_0 * YOLOV8S_OUTPUT_FEAT_SHAPE_0 + \
                                YOLOV8S_OUTPUT_FEAT_SHAPE_1 * YOLOV8S_OUTPUT_FEAT_SHAPE_1 + \
                                YOLOV8S_OUTPUT_FEAT_SHAPE_2 * YOLOV8S_OUTPUT_FEAT_SHAPE_2)

#define YOLOV8S_BOX_NUM_MAX 256
#define YOLOV8S_FINAL_BOX_NUM_MAX 62  // MAC MTU 1500, sizeof(yolov8s_box) == 24 bytes, 1500 / 24 = 62.5

typedef struct yolov8s_box {
    float x1, y1, x2, y2;
    float conf;
    unsigned int label_num;
} yolov8s_box;

typedef struct yolov8s_detect_box_idx {
    unsigned int nn_output_group;
    unsigned int h;
    unsigned int w;
} yolov8s_detect_box_idx;

static yolov8s_box detect_boxes[YOLOV8S_BOX_NUM_MAX];
static yolov8s_detect_box_idx detect_box_idx_list[YOLOV8S_BOX_NUM_MAX];
static unsigned int detect_box_num = 0;

static yolov8s_box *final_boxes;

float yolov8s_box_iou(unsigned int box_idx_1, unsigned int box_idx_2) {
    float inter_box_w = yolo_get_inter(detect_boxes[box_idx_1].x1, detect_boxes[box_idx_1].x2, detect_boxes[box_idx_2].x1, detect_boxes[box_idx_2].x2);
    float inter_box_h = yolo_get_inter(detect_boxes[box_idx_1].y1, detect_boxes[box_idx_1].y2, detect_boxes[box_idx_2].y1, detect_boxes[box_idx_2].y2);
    float inter_box_area = inter_box_w * inter_box_h;
    if (inter_box_area == 0) {
        return 0;
    } else {
        float union_area = (detect_boxes[box_idx_1].x2 - detect_boxes[box_idx_1].x1) * (detect_boxes[box_idx_1].y2 - detect_boxes[box_idx_1].y1) +
                           (detect_boxes[box_idx_2].x2 - detect_boxes[box_idx_2].x1) * (detect_boxes[box_idx_2].y2 - detect_boxes[box_idx_2].y1) -
                           inter_box_area;
        return inter_box_area / union_area;
    }
}

// qsort comparator
int yolov8s_nms_comparator(const void *pa, const void *pb) {
    float diff = (*(yolov8s_box *)pa).conf - (*(yolov8s_box *)pb).conf;
    return (diff > 0) ? -1 : 1;
}

void yolov8s_nms() {
    // Sort by the confidence
    qsort(detect_boxes, detect_box_num, sizeof(yolov8s_box), yolov8s_nms_comparator);

    // IOU
    for (unsigned int i = 0; i < detect_box_num; i++) {
        if (detect_boxes[i].conf == __FLT_MIN__) {
            continue;
        } else {
            for (unsigned int j = i + 1; j < detect_box_num; j++) {
                if (detect_boxes[j].conf == __FLT_MIN__) {
                    continue;
                } else {
                    if (yolov8s_box_iou(i, j) >= YOLOV8S_IOU_THRESH) {
                        detect_boxes[j].conf = __FLT_MIN__;
                    }
                }
            }
        }
    }
}

void yolov8s_get_class_scores(unsigned int output_node_num) {
    unsigned int shape = 0;
    // short radix = 0;
    short radix_real = 0;
    short conf_thresh_short = 0;
    unsigned int nn_output_group = 0;  // 0: 80x80, 1: 40x40, 2: 20x20
    if (output_node_num == 4) {
        // radix = YOLOV8S_OUTPUT_4_RADIX;
        radix_real = YOLOV8S_OUTPUT_4_RADIX_REAL;
        conf_thresh_short = YOLOV8S_OUTPUT_4_CONF_THRESH_INT;
        shape = YOLOV8S_OUTPUT_FEAT_SHAPE_0;
        nn_output_group = 0;
    } else if (output_node_num == 2) {
        // radix = YOLOV8S_OUTPUT_2_RADIX;
        radix_real = YOLOV8S_OUTPUT_2_RADIX_REAL;
        conf_thresh_short = YOLOV8S_OUTPUT_2_CONF_THRESH_INT;
        shape = YOLOV8S_OUTPUT_FEAT_SHAPE_1;
        nn_output_group = 1;
    } else if (output_node_num == 0) {
        // radix = YOLOV8S_OUTPUT_0_RADIX;
        radix_real = YOLOV8S_OUTPUT_0_RADIX_REAL;
        conf_thresh_short = YOLOV8S_OUTPUT_0_CONF_THRESH_INT;
        shape = YOLOV8S_OUTPUT_FEAT_SHAPE_2;
        nn_output_group = 2;
    } else {
        sp_log(LOG_ERROR_83Y, "Invalid output_node_num %u. Return.\n", output_node_num);
        return;
    }

    for (unsigned int h = 0; h < shape; h++) {
        for (unsigned int w = 0; w < shape; w++) {
            unsigned int label_num = 0;
            short conf_short_max = INT16_MIN;
            for (unsigned int c = 0; c < YOLOV8S_CLASS_NUM; c++) {
                short temp = npu_get_curr_output_node_chw_val_short(c, h, w);
                if (temp > conf_short_max) {
                    conf_short_max = temp;
                    label_num = c;
                }
            }
            if (conf_short_max > conf_thresh_short) {
                // sp_log(LOG_PRINT_83Y, "h %u, w %u label_num %u, conf %d\n", h, w, label_num, conf_short_max);
                if (detect_box_num < YOLOV8S_BOX_NUM_MAX) {
                    detect_boxes[detect_box_num].conf = sigmoid_float((float)conf_short_max / (float)radix_real);
                    detect_boxes[detect_box_num].label_num = label_num;
                    detect_box_idx_list[detect_box_num].nn_output_group = nn_output_group;
                    detect_box_idx_list[detect_box_num].h = h;
                    detect_box_idx_list[detect_box_num].w = w;
                    detect_box_num++;
                } else {
                    sp_log(LOG_WARN_83Y, "detect_box_num > YOLOV8S_BOX_NUM_MAX %u.\n", YOLOV8S_BOX_NUM_MAX);
                    return;
                }
            }
        }
    }
}

void yolov8s_get_dist_and_dist2bbox(unsigned int output_node_num) {
    // unsigned int shape = 0;
    short radix = 0;
    unsigned int nn_output_group = 0;  // 0: 80x80, 1: 40x40, 2: 20x20
    if (output_node_num == 5) {
        radix = YOLOV8S_OUTPUT_5_RADIX;
        // shape = YOLOV8S_OUTPUT_FEAT_SHAPE_0;
        nn_output_group = 0;
    } else if (output_node_num == 3) {
        radix = YOLOV8S_OUTPUT_3_RADIX;
        // shape = YOLOV8S_OUTPUT_FEAT_SHAPE_1;
        nn_output_group = 1;
    } else if (output_node_num == 1) {
        radix = YOLOV8S_OUTPUT_1_RADIX;
        // shape = YOLOV8S_OUTPUT_FEAT_SHAPE_2;
        nn_output_group = 2;
    } else {
        sp_log(LOG_ERROR_83Y, "Invalid output_node_num %u. Return.\n", output_node_num);
        return;
    }

    for (unsigned int i = 0; i < detect_box_num; i++) {
        if (detect_box_idx_list[i].nn_output_group == nn_output_group) {
            unsigned int h = detect_box_idx_list[i].h;
            unsigned int w = detect_box_idx_list[i].w;

            float yolov8s_dist[64];
            for (unsigned int c = 0; c < 64; c++) {
                yolov8s_dist[c] = npu_get_curr_output_node_chw_val_float(c, h, w, radix);
            }

            float temp_xyxy[4];
            for (unsigned int j = 0; j < 4; j++) {
                // Softmax
                float sum = 0;
                float temp[16];
                for (unsigned int k = 0; k < 16; k++) {
                    temp[k] = exp_fast_float(yolov8s_dist[j * 16 + k]);
                    sum += temp[k];
                }
                for (unsigned int k = 0; k < 16; k++) {
                    temp[k] = temp[k] / sum;
                }

                // Matmul
                sum = 0;
                for (unsigned int k = 0; k < 16; k++) {
                    sum += temp[k] * k;
                }

                temp_xyxy[j] = sum;
            }

            unsigned int stride = 0;
            if (nn_output_group == 0) {
                stride = YOLOV8S_STRIDE_0;
            } else if (nn_output_group == 1) {
                stride = YOLOV8S_STRIDE_1;
            } else {
                stride = YOLOV8S_STRIDE_2;
            }
            detect_boxes[i].x1 = (w + 0.5 - temp_xyxy[0]) * stride;
            detect_boxes[i].y1 = (h + 0.5 - temp_xyxy[1]) * stride;
            detect_boxes[i].x2 = (w + 0.5 + temp_xyxy[2]) * stride;
            detect_boxes[i].y2 = (h + 0.5 + temp_xyxy[3]) * stride;

            // sp_log(LOG_PRINT_83Y, "h %u, w %u\n", h, w);
            // sp_log(LOG_PRINT_83Y, "  temp_xyxy: %f %f %f %f, stride %u\n", temp_xyxy[0], temp_xyxy[1], temp_xyxy[2], temp_xyxy[3], stride);
            // sp_log(LOG_PRINT_83Y, "  xyxy: %f %f %f %f\n", detect_boxes[i].x1, detect_boxes[i].y1, detect_boxes[i].x2, detect_boxes[i].y2);
        }
    }
}

void yolov8s_post_proc(unsigned int result_output_addr) {
    final_boxes = (yolov8s_box *)(result_output_addr + sizeof(unsigned int));

    detect_box_num = 0;
    npu_set_curr_output_node(4);
    yolov8s_get_class_scores(4);
    npu_set_curr_output_node(2);
    yolov8s_get_class_scores(2);
    npu_set_curr_output_node(0);
    yolov8s_get_class_scores(0);

    npu_set_curr_output_node(5);
    yolov8s_get_dist_and_dist2bbox(5);
    npu_set_curr_output_node(3);
    yolov8s_get_dist_and_dist2bbox(3);
    npu_set_curr_output_node(1);
    yolov8s_get_dist_and_dist2bbox(1);

    sp_log(LOG_INFO_83Y, "detect_box_num %u\n", detect_box_num);
    yolov8s_nms();

    // Get final detect_boxes
    unsigned int final_total = 0;
    for (unsigned int i = 0; i < detect_box_num && final_total < YOLOV8S_FINAL_BOX_NUM_MAX; i++) {
        if (detect_boxes[i].conf != __FLT_MIN__) {
            final_boxes[final_total].conf = detect_boxes[i].conf;
            final_boxes[final_total].label_num = detect_boxes[i].label_num;
            final_boxes[final_total].x1 = detect_boxes[i].x1;
            final_boxes[final_total].y1 = detect_boxes[i].y1;
            final_boxes[final_total].x2 = detect_boxes[i].x2;
            final_boxes[final_total].y2 = detect_boxes[i].y2;

            // sp_log(LOG_PRINT_83Y, "final_boxes[%u].xyxy: %f %f %f %f\n", final_total, final_boxes[final_total].x1, final_boxes[final_total].y1, final_boxes[final_total].x2, final_boxes[final_total].y2);

            final_total++;
        }
    }
    // sp_log(LOG_INFO_83Y, "yolov8s final_total %u\n", final_total);
    // sp_log(LOG_PRINT_83Y, "\n");
    // sp_log(LOG_PRINT_83Y, "\n");
    // sp_log(LOG_PRINT_83Y, "\n");

    // Write result to DRAM
    *(unsigned int *)result_output_addr = final_total;
    sync_l1_l2_specified_only_clean(result_output_addr, (sizeof(unsigned int) + (final_total * sizeof(yolov8s_box))), IS_DCACHE);
}
