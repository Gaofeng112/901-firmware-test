#include <math.h>
#include <stdlib.h>

#include "bm3883yarab.h"
#include "npu.h"
#include "post_proc_tools.h"

#define MOBILENET_V2_LABEL_NUM 1000
#define MOBILENET_V2_TOP_K 1

#define MOBILENET_V2_OUTPUT_Y_RADIX 11

static float prob[MOBILENET_V2_LABEL_NUM];

static unsigned int res_label_idx[MOBILENET_V2_TOP_K];
static float res_prob[MOBILENET_V2_TOP_K];

void get_mobilenet_v2_top_k() {
    for (unsigned int i = 0; i < MOBILENET_V2_TOP_K; i++) {
        unsigned int curr_max_prob_label_idx = 0;
        float curr_max_prob = __FLT_MIN__;
        for (unsigned int j = 0; j < MOBILENET_V2_LABEL_NUM; j++) {
            if (prob[j] > curr_max_prob) {
                curr_max_prob_label_idx = j;
                curr_max_prob = prob[j];
            }
        }
        res_label_idx[i] = curr_max_prob_label_idx;
        res_prob[i] = curr_max_prob;

        prob[curr_max_prob_label_idx] = __FLT_MIN__;
    }
}

// x -> short_type_input, y -> output & softmax -> prob
void mobilenet_v2_get_softmax_prob() {
    float sum = 0;
    for (int i = 0; i < MOBILENET_V2_LABEL_NUM; i++) {
        prob[i] = exp_fast_float(npu_get_curr_output_node_chw_val_float(i, 0, 0, MOBILENET_V2_OUTPUT_Y_RADIX));
        sum += prob[i];
    }
    for (int i = 0; i < MOBILENET_V2_LABEL_NUM; i++) {
        prob[i] = prob[i] / sum;
    }
}

void mobilenet_v2_post_proc(unsigned int result_output_addr) {
    // Get NN output info and data
    npu_set_curr_output_node(0);

    // find top k save as float
    mobilenet_v2_get_softmax_prob();

    get_mobilenet_v2_top_k();

#if MOBILENET_V2_TOP_K == 1
    *(unsigned int*)result_output_addr = res_label_idx[0];
    sync_l1_l2_specified_only_clean(result_output_addr, sizeof(unsigned int), IS_DCACHE);
#else
#error "MOBILENET_V2_TOP_K != 1"
#endif
}
