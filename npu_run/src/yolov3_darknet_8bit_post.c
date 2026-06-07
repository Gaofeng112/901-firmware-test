#include <math.h>
#include <stdlib.h>

#include "bm3883yarab.h"
#include "npu.h"
#include "post_proc_tools.h"

#define YOLOV3_INPUT_HEIGHT_SIZE 416
#define YOLOV3_INPUT_WIDTH_SIZE 416

// OUPUT_CONF_THRESH = inverse_sigmoid(CONF_THRESH)
// RADIX_REAL = 2 ^ RADIX
// OUTPUT_CONF_THRESH_INT = inverse_sigmoid(CONF_THRESH) * RADIX_REAL

#define YOLOV3_DARKNET_8BIT_CONF_THRESH 0.35
#define YOLOV3_DARKNET_8BIT_IOU_THRESH 0.35
#define YOLOV3_DARKNET_8BIT_OUTPUT_CONF_THRESH -0.6190
#define YOLOV3_DARKNET_8BIT_OUTPUT_0_RADIX 0
#define YOLOV3_DARKNET_8BIT_OUTPUT_0_RADIX_REAL 1
#define YOLOV3_DARKNET_8BIT_OUTPUT_0_CONF_THRESH_INT -1
#define YOLOV3_DARKNET_8BIT_OUTPUT_1_RADIX 2
#define YOLOV3_DARKNET_8BIT_OUTPUT_1_RADIX_REAL 4
#define YOLOV3_DARKNET_8BIT_OUTPUT_1_CONF_THRESH_INT -3
#define YOLOV3_DARKNET_8BIT_OUTPUT_2_RADIX 2
#define YOLOV3_DARKNET_8BIT_OUTPUT_2_RADIX_REAL 4
#define YOLOV3_DARKNET_8BIT_OUTPUT_2_CONF_THRESH_INT -3

#define YOLOV3_DARKNET_8BIT_BOX_NUM_MAX 256
#define YOLOV3_DARKNET_8BIT_FINAL_BOX_NUM_MAX 62  // MAC MTU 1500, sizeof(yolov3_darknet_8bit_box) == 24 bytes, 1500 / 24 = 62.5

#define YOLOV3_DARKNET_8BIT_CLASS_NUM 80

static unsigned int yolov3_darknet_8bit_stride[3] = {8, 16, 32};
static unsigned int yolov3_darknet_8bit_anchor[9][2] = {{10, 13}, {16, 30}, {33, 23}, {30, 61}, {62, 45}, {59, 119}, {116, 90}, {156, 198}, {373, 326}};

typedef struct yolov3_darknet_8bit_box {
    float x1, y1, x2, y2;
    float confidence;
    unsigned int max_prob_class_label_num;
} yolov3_darknet_8bit_box;

static unsigned int total_detect_box_num = 0;
static yolov3_darknet_8bit_box *boxes;
static yolov3_darknet_8bit_box *final_boxes;

static float box_xyxy_temp[4];

float yolov3_darknet_8bit_box_iou(unsigned int box_idx_1, unsigned int box_idx_2) {
    float inter_box_w = yolo_get_inter(boxes[box_idx_1].x1, boxes[box_idx_1].x2, boxes[box_idx_2].x1, boxes[box_idx_2].x2);
    float inter_box_h = yolo_get_inter(boxes[box_idx_1].y1, boxes[box_idx_1].y2, boxes[box_idx_2].y1, boxes[box_idx_2].y2);
    float inter_box_area = inter_box_w * inter_box_h;
    if (inter_box_area == 0) {
        return 0;
    } else {
        float union_area = (boxes[box_idx_1].x2 - boxes[box_idx_1].x1) * (boxes[box_idx_1].y2 - boxes[box_idx_1].y1) +
                           (boxes[box_idx_2].x2 - boxes[box_idx_2].x1) * (boxes[box_idx_2].y2 - boxes[box_idx_2].y1) -
                           inter_box_area;
        return inter_box_area / union_area;
    }
}

// qsort comparator
int yolov3_darknet_8bit_nms_comparator(const void *pa, const void *pb) {
    float diff = (*(yolov3_darknet_8bit_box *)pa).confidence - (*(yolov3_darknet_8bit_box *)pb).confidence;
    return (diff > 0) ? -1 : 1;
}

void yolov3_darknet_8bit_nms() {
    // Sort by the confidence
    qsort(boxes, total_detect_box_num, sizeof(yolov3_darknet_8bit_box), yolov3_darknet_8bit_nms_comparator);

    // IOU
    for (unsigned int i = 0; i < total_detect_box_num; i++) {
        if (boxes[i].confidence == __FLT_MIN__) {
            continue;
        } else {
            for (unsigned int j = i + 1; j < total_detect_box_num; j++) {
                if (boxes[j].confidence == __FLT_MIN__) {
                    continue;
                } else {
                    if (yolov3_darknet_8bit_box_iou(i, j) >= YOLOV3_DARKNET_8BIT_IOU_THRESH) {
                        boxes[j].confidence = __FLT_MIN__;
                    }
                }
            }
        }
    }
}

void yolov3_darknet_8bit_get_boxes(unsigned int output_node_num) {
    unsigned int height = 0;
    unsigned int width = 0;
    float output_n_conf_thresh = 0;
    short output_n_radix = 0;
    // short output_n_radix_real = 0;
    unsigned int stride = 0;
    unsigned int anchors[3][2];
    if (output_node_num == 0) {
        height = 13;
        width = 13;
        output_n_conf_thresh = YOLOV3_DARKNET_8BIT_OUTPUT_CONF_THRESH;
        output_n_radix = YOLOV3_DARKNET_8BIT_OUTPUT_0_RADIX;
        // output_n_radix_real = YOLOV3_DARKNET_8BIT_OUTPUT_0_RADIX_REAL;
        stride = yolov3_darknet_8bit_stride[2];
        anchors[0][0] = yolov3_darknet_8bit_anchor[6][0];
        anchors[0][1] = yolov3_darknet_8bit_anchor[6][1];
        anchors[1][0] = yolov3_darknet_8bit_anchor[7][0];
        anchors[1][1] = yolov3_darknet_8bit_anchor[7][1];
        anchors[2][0] = yolov3_darknet_8bit_anchor[8][0];
        anchors[2][1] = yolov3_darknet_8bit_anchor[8][1];
    } else if (output_node_num == 1) {
        height = 26;
        width = 26;
        output_n_conf_thresh = YOLOV3_DARKNET_8BIT_OUTPUT_CONF_THRESH;
        output_n_radix = YOLOV3_DARKNET_8BIT_OUTPUT_1_RADIX;
        // output_n_radix_real = YOLOV3_DARKNET_8BIT_OUTPUT_1_RADIX_REAL;
        stride = yolov3_darknet_8bit_stride[1];
        anchors[0][0] = yolov3_darknet_8bit_anchor[3][0];
        anchors[0][1] = yolov3_darknet_8bit_anchor[3][1];
        anchors[1][0] = yolov3_darknet_8bit_anchor[4][0];
        anchors[1][1] = yolov3_darknet_8bit_anchor[4][1];
        anchors[2][0] = yolov3_darknet_8bit_anchor[5][0];
        anchors[2][1] = yolov3_darknet_8bit_anchor[5][1];
    } else if (output_node_num == 2) {
        height = 52;
        width = 52;
        output_n_conf_thresh = YOLOV3_DARKNET_8BIT_OUTPUT_CONF_THRESH;
        output_n_radix = YOLOV3_DARKNET_8BIT_OUTPUT_2_RADIX;
        // output_n_radix_real = YOLOV3_DARKNET_8BIT_OUTPUT_2_RADIX_REAL;
        stride = yolov3_darknet_8bit_stride[0];
        anchors[0][0] = yolov3_darknet_8bit_anchor[0][0];
        anchors[0][1] = yolov3_darknet_8bit_anchor[0][1];
        anchors[1][0] = yolov3_darknet_8bit_anchor[1][0];
        anchors[1][1] = yolov3_darknet_8bit_anchor[1][1];
        anchors[2][0] = yolov3_darknet_8bit_anchor[2][0];
        anchors[2][1] = yolov3_darknet_8bit_anchor[2][1];
    } else {
        sp_log(LOG_ERROR_83Y, "Invalid output_node_num %u. Return.\n", output_node_num);
        return;
    }

    for (unsigned int h = 0; h < height; h++) {
        for (unsigned int w = 0; w < width; w++) {
            for (unsigned int group = 0; group < 3; group++) {
                unsigned int c_counter = group * (YOLOV3_DARKNET_8BIT_CLASS_NUM + 5);

                float box_confidence = npu_get_curr_output_node_chw_val_float((c_counter + 4), h, w, output_n_radix);
                if (box_confidence > output_n_conf_thresh && total_detect_box_num < YOLOV3_DARKNET_8BIT_BOX_NUM_MAX) {
                    float confidence = sigmoid_float(box_confidence);
                    char max_class_prob_int = INT8_MIN;
                    unsigned int max_prob_class_label_num = 0;
                    for (unsigned int class_idx = 0; class_idx < YOLOV3_DARKNET_8BIT_CLASS_NUM; class_idx++) {
                        char temp = npu_get_curr_output_node_chw_val_char((c_counter + 5 + class_idx), h, w);
                        if (temp > max_class_prob_int) {
                            max_class_prob_int = temp;
                            max_prob_class_label_num = class_idx;
                        }
                    }
                    boxes[total_detect_box_num].confidence = confidence;
                    boxes[total_detect_box_num].max_prob_class_label_num = max_prob_class_label_num;

                    float box_x = (sigmoid_float(npu_get_curr_output_node_chw_val_float((c_counter + 0), h, w, output_n_radix)) + w) * stride;
                    float box_y = (sigmoid_float(npu_get_curr_output_node_chw_val_float((c_counter + 1), h, w, output_n_radix)) + h) * stride;
                    float box_w = exp_fast_float(npu_get_curr_output_node_chw_val_float((c_counter + 2), h, w, output_n_radix)) * anchors[group][0];
                    float box_h = exp_fast_float(npu_get_curr_output_node_chw_val_float((c_counter + 3), h, w, output_n_radix)) * anchors[group][1];
                    yolo_xywh2xyxy(box_xyxy_temp, box_x, box_y, box_w, box_h);
                    // yolo_xyxy_clip(box_xyxy_temp, YOLOV3_DARKNET_8BIT_INPUT_HEIGHT, YOLOV3_DARKNET_8BIT_INPUT_WIDTH);
                    boxes[total_detect_box_num].x1 = box_xyxy_temp[0];
                    boxes[total_detect_box_num].y1 = box_xyxy_temp[1];
                    boxes[total_detect_box_num].x2 = box_xyxy_temp[2];
                    boxes[total_detect_box_num].y2 = box_xyxy_temp[3];

                    sp_log(LOG_PRINT_83Y, "%u: confidence %f, max_prob_class_label_num %u\n", total_detect_box_num, confidence, max_prob_class_label_num);
                    sp_log(LOG_PRINT_83Y, "  box_x %f, box_y %f, box_w %f, box_h %f\n", box_x, box_y, box_w, box_h);
                    sp_log(LOG_PRINT_83Y, "%u: boxes.confidence %f, boxes.max_prob_class_label_num %u\n", total_detect_box_num, boxes[total_detect_box_num].confidence, boxes[total_detect_box_num].max_prob_class_label_num);
                    sp_log(LOG_PRINT_83Y, "  boxes.x1 %f, boxes.y1 %f, boxes.x2 %f, boxes.y2 %f\n", boxes[total_detect_box_num].x1, boxes[total_detect_box_num].y1, boxes[total_detect_box_num].x2, boxes[total_detect_box_num].y2);

                    total_detect_box_num++;
                }
            }
        }
    }
    sp_log(LOG_PRINT_83Y, "\n");
}

void yolov3_darknet_8bit_post_proc(unsigned int result_output_addr) {
    boxes = (yolov3_darknet_8bit_box *)calloc(YOLOV3_DARKNET_8BIT_BOX_NUM_MAX, (sizeof(yolov3_darknet_8bit_box)));  // Must set all mem to zero
    final_boxes = (yolov3_darknet_8bit_box *)(result_output_addr + sizeof(unsigned int));

    total_detect_box_num = 0;

    npu_set_curr_output_node(0);
    yolov3_darknet_8bit_get_boxes(0);
    npu_set_curr_output_node(1);
    yolov3_darknet_8bit_get_boxes(1);
    npu_set_curr_output_node(2);
    yolov3_darknet_8bit_get_boxes(2);
    sp_log(LOG_PRINT_83Y, "\n");

    sp_log(LOG_INFO_83Y, "total_detect_box_num %u\n", total_detect_box_num);
    yolov3_darknet_8bit_nms();

    // Get final boxes
    unsigned int final_total = 0;
    for (unsigned int i = 0; i < total_detect_box_num && final_total < YOLOV3_DARKNET_8BIT_FINAL_BOX_NUM_MAX; i++) {
        if (boxes[i].confidence != __FLT_MIN__) {
            final_boxes[final_total].confidence = boxes[i].confidence;
            final_boxes[final_total].max_prob_class_label_num = boxes[i].max_prob_class_label_num;
            final_boxes[final_total].x1 = boxes[i].x1;
            final_boxes[final_total].y1 = boxes[i].y1;
            final_boxes[final_total].x2 = boxes[i].x2;
            final_boxes[final_total].y2 = boxes[i].y2;

            sp_log(LOG_PRINT_83Y, "final_total %u: final_boxes.confidence %f, final_boxes.max_prob_class_label_num %u\n", final_total, final_boxes[final_total].confidence, final_boxes[final_total].max_prob_class_label_num);
            sp_log(LOG_PRINT_83Y, "  final_boxes.x1 %f, final_boxes.y1 %f, final_boxes.x2 %f, final_boxes.y2 %f\n", final_boxes[final_total].x1, final_boxes[final_total].y1, final_boxes[final_total].x2, final_boxes[final_total].y2);

            final_total++;
        }
    }
    // sp_log(LOG_INFO_83Y, "yolov3_darknet_8bit_50m final_total %u\n", final_total);
    sp_log(LOG_PRINT_83Y, "\n");
    sp_log(LOG_PRINT_83Y, "\n");
    sp_log(LOG_PRINT_83Y, "\n");

    // Write result to DRAM
    *(unsigned int *)result_output_addr = final_total;
    sync_l1_l2_specified_only_clean(result_output_addr, (sizeof(unsigned int) + (final_total * sizeof(yolov3_darknet_8bit_box))), IS_DCACHE);

    free(boxes);
}
