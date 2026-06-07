#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bm3883yarab.h"
#include "npu.h"
#include "post_proc_tools.h"
/*
#define VIT_LABEL_NUM 1000

void vit_post_proc(unsigned int result_output_addr) {
    // 将传入的地址直接转换为 float 指针
    float *output_v = (float *)result_output_addr;
    
    // Get NN output info and data
    npu_set_curr_output_node(0);

    // 直接读取 NPU 输出到目标内存地址
    for(int i = 0; i < VIT_LABEL_NUM; i++) {
        output_v[i] = npu_get_curr_output_node_chw_val_cpu_float(i, 0, 0);
    }
    
    // 确保缓存一致性
    sync_l1_l2_specified_only_clean(result_output_addr, sizeof(float) * VIT_LABEL_NUM, IS_DCACHE);
}
*/
// 1 197 768
void vit_post_proc(unsigned int result_output_addr, int output_c,int output_h, int output_w) {
    float *output_v = (float *)result_output_addr;
    unsigned int offset = 0;

    // Get NN output info and data
    npu_set_curr_output_node(0);

    for (int c = 0; c < output_c; c++)
        for (int h = 0; h < output_h; h++) {
            for (int w = 0; w < output_w; w++) {
                output_v[offset] = npu_get_curr_output_node_chw_val_cpu_float(c, h, w);
                offset++;
            }
        }
    
    sync_l1_l2_specified_only_clean(result_output_addr, sizeof(float) * output_c * output_h *output_w, IS_DCACHE);
}
