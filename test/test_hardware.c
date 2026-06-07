#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

// =================================================================
// 1. 模拟依赖的定义和桩函数 (Mocks and Stubs)
// 这些定义需要与您真实项目中的定义相匹配
// =================================================================

// --- 模拟日志函数 ---
#define LOG_INFO_83Y "INFO"
#define LOG_ERROR_83Y "ERROR"
#define sp_log(level, format, ...) printf("[%s] " format, level, ##__VA_ARGS__)

// --- 模拟必要的宏 ---
#define NPU_PRINT_VERBOSE 1
#define SWAP_SPACE_OFFSET 0
#define DRAM_WEIGHT_OFFSET 0

// --- 模拟数据结构定义 ---
typedef struct DATA_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    uintptr_t addr;
    // 0: 16bit, 8col x 4ch
    // 1: 16bit, 1col x 32ch
    // 3: 8bit, 16col x 4ch
    // 4: 8bit, 1col x 64ch
    unsigned int format;
    unsigned int height;  // row
    unsigned int width;   // col
    unsigned int channel;
} DATA_NODE_DEF;

typedef struct CPU_FLOAT_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int num_of_input_nodes;
    unsigned int *input_nodes_idx;
    unsigned int output_node_idx;
    uintptr_t start_addr;
} CPU_FLOAT_NODE_DEF;

// --- 模拟项目的全局变量或函数 ---
// 假设有一个全局的数据节点数组来模拟 get_data_node
#define MAX_NODES  8  // 足够容纳所有 mock_data_nodes 索引
DATA_NODE_DEF mock_data_nodes[MAX_NODES]; // 0: input, 1: output

// DATA_NODE_DEF* get_data_node(unsigned int idx) {
//     if (idx < 2) {
//         return &mock_data_nodes[idx];
//     }
//     return NULL;
// }

DATA_NODE_DEF* get_data_node(unsigned int idx) {
    if (idx < MAX_NODES) {
        return &mock_data_nodes[idx];
    }
    return NULL;
}

// 这是一个关键函数，我们需要根据其逻辑正确实现
// 假设 format=5 对应的是 CHW 连续布局 (Row-Major)
unsigned int get_dram_data_offset_format_5(unsigned int height, unsigned int width, unsigned int c, unsigned int h, unsigned int w) {
    return c * height * width + h * width + w;
}

// =================================================================
// 2. 包含您要测试的函数
// 将 exec_cpu_float_softmax_node 函数的实现粘贴在这里，或者通过 #include "softmax_impl.c" 引入
// =================================================================
int exec_cpu_float_softmax_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_SOFTMAX Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SOFTMAX node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_SOFTMAX Node, index %u >>>\n", node->index);

    DATA_NODE_DEF *input_data_node = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (input_data_node->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SOFTMAX input output format invalid. RETURN!\n");
        return 1;
    }

    unsigned int input_channel = input_data_node->channel;
    unsigned int input_height = input_data_node->height;
    unsigned int input_width = input_data_node->width;
    unsigned int output_channel = output_data_node->channel;
    unsigned int output_height = output_data_node->height;
    unsigned int output_width = output_data_node->width;
    if (input_channel != output_channel || input_height != output_height || input_width != output_width) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SOFTMAX input output channel/height/width invalid. RETURN!\n");
        return 1;
    }

    float *input_v = (float *)(input_data_node->addr + SWAP_SPACE_OFFSET);
    float *output_v = (float *)(output_data_node->addr + SWAP_SPACE_OFFSET);
    uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    int32_t axis = *(int32_t *)(weight_start_addr);
    if (axis < 0) {
        axis += 3;
    }
    // sync_l1_l2_specified_clean_and_invalid((unsigned int)input_v, input_channel * input_height * input_width * sizeof(float), IS_DCACHE);  // If there is any operation with DRAM (e.g. DMA), open this.
    switch (axis) {
        case 2:{
            for (unsigned int c = 0; c < input_channel; c++) {
                for (unsigned int h = 0; h < input_height; h++) {
                    unsigned int offset = get_dram_data_offset_format_5(input_height, input_width, c, h, 0);
                    float *vec_in = input_v + offset;
                    float *vec_out = output_v + offset;

                    float max_val = -FLT_MAX;
                    for (unsigned int w = 0; w < input_width; w++) {
                        if (vec_in[w] > max_val) {
                            max_val = vec_in[w];
                        }
                    }
                    float sum = 0.0f;
                    for (unsigned int w = 0; w < input_width; w++) {
                        sum += expf(vec_in[w] - max_val);
                    }
                    for (unsigned int w = 0; w < input_width; w++) {
                        vec_out[w] = expf(vec_in[w] - max_val) / sum;
                    }   
                }    
            }
            break;
        }
        case 1: {
            for (unsigned int c = 0; c < input_channel; c++) {
                for (unsigned int w = 0; w < input_width; w++) {
                    float max_val = -FLT_MAX;
                    for (unsigned int h = 0; h < input_height; h++) {
                        unsigned int offset = get_dram_data_offset_format_5(input_height, input_width, c, h, w);
                        float val = input_v[offset];
                        if (val > max_val) {
                            max_val = val;
                        }
                    }
                    float sum = 0.0f;
                    for (unsigned int h = 0; h < input_height; h++) {
                        unsigned int offset = get_dram_data_offset_format_5(input_height, input_width, c, h, w);
                        sum += expf(input_v[offset] - max_val);
                    }
                    for (unsigned int h = 0; h < input_height; h++) {
                        unsigned int offset = get_dram_data_offset_format_5(input_height, input_width, c, h, w);
                        output_v[offset] = expf(input_v[offset] - max_val) / sum;
                    }
                }
            }
            break;
        }
        default: {
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SOFTMAX invalid axis %ld. RETURN!\n", axis);
            return 1;
        }
    }
    // sync_l1_l2_specified_only_clean((unsigned int)output_v, output_channel * output_height * output_width * sizeof(float), IS_DCACHE);  // If there is any operation with DRAM (e.g. DMA), open this.

    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_SOFTMAX Node, index %d <<<\n", node->index);
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int exec_cpu_float_reshape_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_RESHAPE Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_RESHAPE node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    DATA_NODE_DEF *input_data_node = get_data_node(node->input_nodes_idx[0]);

    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (input_data_node->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_RESHAPE input output format invalid. RETURN!\n");
        return 1;
    }

    unsigned int input_channel = input_data_node->channel;
    unsigned int input_height = input_data_node->height;
    unsigned int input_width = input_data_node->width;
    unsigned int output_channel = output_data_node->channel;
    unsigned int output_height = output_data_node->height;
    unsigned int output_width = output_data_node->width;

    unsigned int total_elements = input_channel * input_height * input_width;

    if (total_elements == 0) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_RESHAPE input tensor has 0 elements. RETURN!\n");
    }

    // [rank, dim_1, dim_2,...dim_rank]
    uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    // unsigned int weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;

    uint32_t rank = *(uint32_t *)weight_start_addr;
    
    int64_t *target_dims = (int64_t *)(weight_start_addr + sizeof(uint32_t));

    if (rank > 4 || rank < 3) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_RESHAPE rank %u exceeds max supported rank %d. RETURN!\n", (unsigned int)rank, 4);
        return 1;
    }

    long long output_total_elements = 1;
    int infer_dim_idx = -1;
    
    for (uint32_t i = 0; i < rank; ++i) {
        if (target_dims[i] > 0) {
            output_total_elements *= target_dims[i];
        } else if (target_dims[i] == -1) {
            if (infer_dim_idx != -1) {
                sp_log(LOG_ERROR_83Y, "CPU_FLOAT_RESHAPE found multiple -1 in new shape. RETURN!\n");
                return 1;
            }
            infer_dim_idx = i;
        } else {
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_RESHAPE found invalid dim value %lld in new shape. RETURN!\n", target_dims[i]);
            return 1;
        }
    }

    if (infer_dim_idx != -1) {
        if (output_total_elements == 0 || total_elements % output_total_elements != 0) {
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_RESHAPE cannot infer shape, total size not divisible. RETURN!\n");
            return 1;
        }
        output_total_elements = total_elements;
    }

    if (total_elements != (unsigned int)output_total_elements || (unsigned int)output_total_elements != output_channel * output_height * output_width) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_RESHAPE input elements %u != output elements %lld. RETURN!\n", total_elements, output_total_elements);
        return 1;
    }

    float *input_v = (float *)(input_data_node->addr + SWAP_SPACE_OFFSET);
    float *output_v = (float *)(output_data_node->addr + SWAP_SPACE_OFFSET);

    // sync_l1_l2_specified_clean_and_invalid((unsigned int)input_v, total_bytes, IS_DCACHE);

    unsigned int o_offset = 0;

    for (unsigned int c = 0; c < input_channel; c++) {
        for (unsigned int h = 0; h < input_height; h++) {
            for (unsigned int w = 0; w < input_width; w++) {
                unsigned int i_offset = get_dram_data_offset_format_5(input_height, input_width, c, h, w);

                output_v[o_offset] = input_v[i_offset];

                o_offset++;
            }
        }
    }
    
    // sync_l1_l2_specified_only_clean((unsigned int)output_v, num_input_elements * sizeof(float), IS_DCACHE);

    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_RESHAPE Node, index %u <<<\n", node->index);

    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}
int exec_cpu_float_transpose_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_TRANSPOSE Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_TRANSPOSE node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    DATA_NODE_DEF *input_data_node = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (input_data_node->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_TRANSPOSE input output format invalid. RETURN!\n");
        return 1;
    }

    unsigned int input_channel = input_data_node->channel;
    unsigned int input_height = input_data_node->height;
    unsigned int input_width = input_data_node->width;
    unsigned int output_channel = output_data_node->channel;
    unsigned int output_height = output_data_node->height;
    unsigned int output_width = output_data_node->width;
    uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    unsigned int perm_len = *(unsigned int *)(weight_start_addr);
    unsigned int *perm = (unsigned int *)(weight_start_addr + sizeof(unsigned int));
    // if (input_channel != output_channel || input_height != output_width || input_width != output_height) {
    //     sp_log(LOG_ERROR_83Y, "CPU_FLOAT_TRANSPOSE input output channel/height/width invalid. RETURN!\n");
    //     return 1;
    // }

    float *input_v = (float *)(input_data_node->addr + SWAP_SPACE_OFFSET);
    float *output_v = (float *)(output_data_node->addr + SWAP_SPACE_OFFSET);
    // unsigned int o_offset = 0;

    switch (perm_len) {
        case 4: {
            // [b, c, h, w], b = 0
            unsigned int perm_chw[3];
            perm_chw[0] = perm[1] - 1;
            perm_chw[1] = perm[2] - 1;
            perm_chw[2] = perm[3] - 1;
            unsigned int inv_perm_chw[3];
            for (int i = 0; i < 3; i++) {
                inv_perm_chw[perm_chw[i]] = i;
            }

            for (unsigned int c_out = 0; c_out < output_channel; c_out++) {
                for (unsigned int h_out = 0; h_out < output_height; h_out++) {
                    for (unsigned int w_out = 0; w_out < output_width; w_out++) {
                        unsigned int output_coords_chw[3] = {c_out, h_out, w_out};
                        unsigned int c_in = output_coords_chw[inv_perm_chw[0]];
                        unsigned int h_in = output_coords_chw[inv_perm_chw[1]];
                        unsigned int w_in = output_coords_chw[inv_perm_chw[2]];

                        unsigned int dst_offset = get_dram_data_offset_format_5(output_height, output_width, c_out, h_out, w_out);
                        unsigned int src_offset = get_dram_data_offset_format_5(input_height, input_width, c_in, h_in, w_in);
                        
                        output_v[dst_offset] = input_v[src_offset];
                    }
                } 
            }
            break;
        }
        case 3: {
            // [b, h, w], b = 0
            if (input_channel != 1 || output_channel != 1) {
                sp_log(LOG_ERROR_83Y, "CPU_FLOAT_TRANSPOSE with perm_len=3 requires channel=1. RETURN!\n");
                return 1;
            }

            unsigned int perm_hw[2];
            perm_hw[0] = perm[1] - 1; 
            perm_hw[1] = perm[2] - 1;

            unsigned int inv_perm_hw[2];
            inv_perm_hw[perm_hw[0]] = 0;
            inv_perm_hw[perm_hw[1]] = 1;

            const unsigned int c_coord = 0;

            for (unsigned int h_out = 0; h_out < output_height; h_out++) {
                for (unsigned int w_out = 0; w_out < output_width; w_out++) {
                    unsigned int output_coords_hw[2] = {h_out, w_out};

                    unsigned int h_in = output_coords_hw[inv_perm_hw[0]];
                    unsigned int w_in = output_coords_hw[inv_perm_hw[1]];

                    unsigned int dst_offset = get_dram_data_offset_format_5(output_height, output_width, c_coord, h_out, w_out);
                    unsigned int src_offset = get_dram_data_offset_format_5(input_height, input_width, c_coord, h_in, w_in);

                    output_v[dst_offset] = input_v[src_offset];
                }
            }
            break;
        }
        default : {
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_TRANSPOSE unsupported perm_len %u. RETURN!\n", perm_len);
            return 1;
        }
        
    }
    
    // sync_l1_l2_specified_clean_and_invalid((unsigned int)input_v, input_channel * input_height * input_width * sizeof(float), IS_DCACHE);  // If there is any operation with DRAM (e.g. DMA), open this.
    // for (unsigned int c = 0; c < output_channel; c++) {
    //     for (unsigned int h = 0; h < output_height; h++) {
    //         unsigned int i_offset = get_dram_data_offset_format_5(input_height, input_width, c, 0, h);
    //         for (unsigned int w = 0; w < output_width; w++) {
    //             output_v[o_offset] = input_v[i_offset];
    //             i_offset += input_width;
    //             o_offset++;
    //         }
    //     }
    // }
    // sync_l1_l2_specified_only_clean((unsigned int)output_v, output_channel * output_height * output_width * sizeof(float), IS_DCACHE);  // If there is any operation with DRAM (e.g. DMA), open this.
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_TRANSPOSE Node, index %d <<<\n", node->index);
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int exec_cpu_float_conv_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_CONV Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_CONV node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    DATA_NODE_DEF *input_data_node = get_data_node(node->input_nodes_idx[0]);

    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (input_data_node->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_CONV input output format invalid. RETURN!\n");
        return 1;
    }

    unsigned int input_channel = input_data_node->channel;
    unsigned int input_height = input_data_node->height;
    unsigned int input_width = input_data_node->width;
    unsigned int output_channel = output_data_node->channel;
    unsigned int output_height = output_data_node->height;
    unsigned int output_width = output_data_node->width;

    uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    unsigned int offset = 0;

    // Dilations : [h, w]
    unsigned int dilation_h = *(uint32_t*) (weight_start_addr + offset);
    offset += sizeof(uint32_t);
    unsigned int dilation_w = *(uint32_t*) (weight_start_addr + offset);
    offset += sizeof(uint32_t);

    // Group
    unsigned int group = *(uint32_t*)(weight_start_addr + offset);
    offset += sizeof(uint32_t);

    // Kernel : [h, w]
    unsigned int kernel_h = *(uint32_t*)(weight_start_addr + offset);
    offset += sizeof(uint32_t);
    unsigned int kernel_w = *(uint32_t*)(weight_start_addr + offset);
    offset += sizeof(uint32_t);

    // Pads
    unsigned int pad_t = *(uint32_t*)(weight_start_addr + offset);
    offset += sizeof(uint32_t);
    unsigned int pad_l = *(uint32_t*)(weight_start_addr + offset);
    offset += sizeof(uint32_t) * 3; // Skip pad_b、pad_r

    // Strides : [h, w]
    unsigned int stride_h = *(uint32_t*)(weight_start_addr + offset);
    offset += sizeof(uint32_t);
    unsigned int stride_w = *(uint32_t*)(weight_start_addr + offset);
    offset += sizeof(uint32_t);

    // Weight : [N * float]
    float *weight = (float*)(weight_start_addr + offset);
    unsigned int in_channel_per_group = input_channel / group;
    unsigned int weight_count = output_channel * in_channel_per_group * kernel_h * kernel_w
    ;
    offset += weight_count * sizeof(float);

    // Has Bias
    bool has_bias = (bool)(*(uint32_t*)(weight_start_addr+ offset));
    offset += sizeof(uint32_t);

    float *bias = NULL;
    if (has_bias) {
        bias = (float*)(weight_start_addr + offset);
    }

    float *input_v = (float *)(input_data_node->addr + SWAP_SPACE_OFFSET);
    float *output_v = (float *)(output_data_node->addr + SWAP_SPACE_OFFSET);

    unsigned int out_channel_per_group = output_channel / group;

    for (unsigned int oc = 0; oc < output_channel; oc++) {
        for (unsigned int oh = 0; oh < output_height; oh++) {
            for (unsigned int ow = 0; ow < output_width; ow++) {
                float sum = has_bias ? bias[oc] : 0.0f;
                unsigned int g = oc / out_channel_per_group;

                for (unsigned int ic_g = 0; ic_g < in_channel_per_group; ic_g++) {
                    unsigned int ic = g * in_channel_per_group + ic_g;

                    for (unsigned int kh = 0; kh < kernel_h; kh++) {
                        for (unsigned int kw = 0; kw < kernel_w; kw++) {
                            int ih = (int)(oh * stride_h) - (int)pad_t + (int)(kh * dilation_h);
                            int iw = (int)(ow * stride_w) - (int)pad_l + (int)(kw * dilation_w);

                            if (ih >= 0 && ih < (int)input_height && iw >= 0 && iw < (int)input_width) {
                                unsigned int weight_offset = oc * (in_channel_per_group * kernel_h * kernel_w) + ic_g * (kernel_h * kernel_w) + kh * kernel_w + kw;
                                unsigned int in_offset = get_dram_data_offset_format_5(input_height, input_width, ic, ih, iw);
                                sum += input_v[in_offset] * weight[weight_offset];
                            }
                        }
                    }
                }

                unsigned int out_offset = get_dram_data_offset_format_5(output_height, output_width, oc, oh, ow);
                output_v[out_offset] = sum;
            }
        }
    }

    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_CONV Node, index %u <<<\n", node->index);

    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int exec_cpu_float_mul_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_MUL Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1 && node->num_of_input_nodes != 2) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_MUL node->num_of_input_nodes %u != 1 or 2. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    DATA_NODE_DEF *input_data_node_0 = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (input_data_node_0->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_CONV input output format invalid. RETURN!\n");
        return 1;
    }

    unsigned int input_0_channel = input_data_node_0->channel;
    unsigned int input_0_height = input_data_node_0->height;
    unsigned int input_0_width = input_data_node_0->width;
    float *input_0_v = (float*)(input_data_node_0->addr + SWAP_SPACE_OFFSET);

    unsigned int output_channel = output_data_node->channel;
    unsigned int output_height = output_data_node->height;
    unsigned int output_width = output_data_node->width;
    float *output_v = (float*)(output_data_node->addr + SWAP_SPACE_OFFSET);

    if (node->num_of_input_nodes == 2) {
        DATA_NODE_DEF *input_data_node_1 = get_data_node(node->input_nodes_idx[1]);
        if (input_data_node_1->format != 5) {
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_CONV input format invalid. RETURN!\n");
            return 1;
        }

        unsigned int input_1_channel = input_data_node_1->channel
        ;
        unsigned int input_1_height = input_data_node_1->height;
        unsigned int input_1_width = input_data_node_1
        ->width;
        float *input_1_v = (float*)(input_data_node_1->addr + SWAP_SPACE_OFFSET);

        for (unsigned int oc = 0; oc < output_channel; oc++) {
            for (unsigned int oh = 0; oh < output_height; oh++) {
                for (unsigned int ow = 0; ow < output_width; ow++) {
                    unsigned int ic_0 = (input_0_channel == 1) ? 0 : oc;
                    unsigned int ih_0 = (input_0_height == 1) ? 0 : oh;
                    unsigned int iw_0 = (input_0_width == 1) ? 0 : ow;
                    unsigned int i_offset_0 = get_dram_data_offset_format_5(input_0_height, input_0_width, ic_0, ih_0, iw_0);

                    unsigned int ic_1 = (input_1_channel == 1) ? 0 : oc;
                    unsigned int ih_1 = (input_1_height == 1) ? 0 : oh;
                    unsigned int iw_1 = (input_1_width == 1) ? 0 : ow;
                    unsigned int i_offset_1 = get_dram_data_offset_format_5(input_1_height, input_1_width, ic_1, ih_1, iw_1);

                    unsigned int o_offset = get_dram_data_offset_format_5(output_height, output_width, oc, oh, ow);
                    output_v[o_offset] = input_0_v[i_offset_0] * input_1_v[i_offset_1];
                }
            }
        }
    } else {
        uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
        unsigned int offset = 0;

        // Mul_B's len of shape
        uint32_t shape_len = *(uint32_t*)(weight_start_addr + offset);
        offset += sizeof(uint32_t);

        if (shape_len == 0) {
            float val_b = *(float*)(weight_start_addr + offset);
            for (unsigned int i = 0; i < output_channel * output_height * output_width; ++i) {
                unsigned int oc = i / (output_height * output_width);
                unsigned int oh = (i / output_width) % output_height;
                unsigned int ow = i % output_width;
                unsigned int ic_0 = (input_0_channel == 1) ? 0 : oc;
                unsigned int ih_0 = (input_0_height == 1) ? 0 : oh;
                unsigned int iw_0 = (input_0_width == 1) ? 0 : ow;
                unsigned int i_offset = get_dram_data_offset_format_5(input_0_height, input_0_width, ic_0, ih_0, iw_0);
                output_v[i] = input_0_v[i_offset] * val_b;
            }
        } else {
            if (shape_len > 3) {
                sp_log(LOG_ERROR_83Y, "CPU_FLOAT_MUL operand B rank %u > 3 is not supported. RETURN!\n", shape_len);
                return 1;
            }

            unsigned int *strides_b = (unsigned int*)malloc(shape_len * sizeof(unsigned int));
            if (strides_b == NULL) {
                sp_log(LOG_ERROR_83Y, "Failed to allocate memory for strides_b. EXIT!\n");
                exit(1);
            }

            uint32_t *shape = (uint32_t*)(weight_start_addr + offset);
            offset += shape_len * sizeof(uint32_t);

            float *data_b = (float*)(weight_start_addr + offset);

            // compute strides
            strides_b[shape_len - 1] = 1;
            for (int i = shape_len - 2; i >= 0; i--) {
                strides_b[i] = strides_b[i + 1] * shape[i + 1];
            }

            unsigned int out_indices[3];
            for (unsigned int oc = 0; oc < output_channel; oc++) {
                out_indices[0] = oc;
                for (unsigned int oh = 0; oh < output_height; oh++) {
                    out_indices[1] = oh;
                    for (unsigned int ow = 0; ow < output_width; ow++) {
                        out_indices[2] = ow;

                        // idx of A
                        unsigned int ic_0 = (input_0_channel == 1) ? 0 : oc;
                        unsigned int ih_0 = (input_0_height == 1) ? 0 : oh;
                        unsigned int iw_0 = (input_0_width == 1) ? 0 : ow;
                        unsigned int i_offset = get_dram_data_offset_format_5(input_0_height, input_0_width, ic_0, ih_0, iw_0);
                        float val_0 = input_0_v[i_offset];

                        // idx of B
                        unsigned int offset_b = 0;
                        for (unsigned int i = 0; i < shape_len; i++) {
                            int out_shape_idx = 3 - shape_len + i;
                            unsigned int b_shape_size = shape[i];
                            unsigned int out_shape_idx_val = out_indices[out_shape_idx];

                            unsigned int idx_b_i = (b_shape_size == 1) ? 0 : out_shape_idx_val;
                            offset_b += idx_b_i * strides_b[i];
                        }
                        float val_b = data_b[offset_b];

                        unsigned int o_offset = get_dram_data_offset_format_5(output_height, output_width, oc, oh, ow);
                        output_v[o_offset] = val_0 * val_b;
                    }
                }
            }
            free(strides_b);
        }
    }
        
    // sync_l1_l2_specified_only_clean((unsigned int)val_Out, cO * hO * wO * sizeof(float), IS_DCACHE);

    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_MUL Node, index %u <<<\n", node->index);

    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;

}

int exec_cpu_float_add_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_ADD Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1 && node->num_of_input_nodes != 2) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_ADD node->num_of_input_nodes %u != 1 or 2. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    DATA_NODE_DEF *input_data_node_0 = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (input_data_node_0->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_ADD input/output format invalid. RETURN!\n");
        return 1;
    }

    unsigned int input_0_channel = input_data_node_0->channel;
    unsigned int input_0_height = input_data_node_0->height;
    unsigned int input_0_width = input_data_node_0->width;
    float *input_0_v = (float*)(input_data_node_0->addr + SWAP_SPACE_OFFSET);

    unsigned int output_channel = output_data_node->channel;
    unsigned int output_height = output_data_node->height;
    unsigned int output_width = output_data_node->width;
    float *output_v = (float*)(output_data_node->addr + SWAP_SPACE_OFFSET);

    if (node->num_of_input_nodes == 2) {
        DATA_NODE_DEF *input_data_node_1 = get_data_node(node->input_nodes_idx[1]);

        if (input_data_node_1->format != 5) {
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_ADD input format invalid. RETURN!\n");
            return 1;
        }

        unsigned int input_1_channel = input_data_node_1->channel;
        unsigned int input_1_height = input_data_node_1->height;
        unsigned int input_1_width = input_data_node_1->width;
        float *input_1_v = (float*)(input_data_node_1->addr + SWAP_SPACE_OFFSET);

        for (unsigned int oc = 0; oc < output_channel; oc++) {
            for (unsigned int oh = 0; oh < output_height; oh++) {
                for (unsigned int ow = 0; ow < output_width; ow++) {
                    unsigned int ic_0 = (input_0_channel == 1) ? 0 : oc;
                    unsigned int ih_0 = (input_0_height == 1) ? 0 : oh;
                    unsigned int iw_0 = (input_0_width == 1) ? 0 : ow;
                    unsigned int i_offset_0 = get_dram_data_offset_format_5(input_0_height, input_0_width, ic_0, ih_0, iw_0);

                    unsigned int ic_1 = (input_1_channel == 1) ? 0 : oc;
                    unsigned int ih_1 = (input_1_height == 1) ? 0 : oh;
                    unsigned int iw_1 = (input_1_width == 1) ? 0 : ow;
                    unsigned int i_offset_1 = get_dram_data_offset_format_5(input_1_height, input_1_width, ic_1, ih_1, iw_1);

                    unsigned int o_offset = get_dram_data_offset_format_5(output_height, output_width, oc, oh, ow);

                    output_v[o_offset] = input_0_v[i_offset_0] + input_1_v[i_offset_1]; 
                }
            }
        }
    } else {
        uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
        unsigned int offset = 0;

        uint32_t shape_len = *(uint32_t*)(weight_start_addr + offset);
        offset += sizeof(uint32_t);

        if (shape_len == 0) {
            float val_b = *(float*)(weight_start_addr + offset);

            for (unsigned int i = 0; i < output_channel * output_height * output_width; ++i) {
                unsigned int oc = i / (output_height * output_width);
                unsigned int oh = (i / output_width) % output_height;
                unsigned int ow = i % output_width;
                
                unsigned int ic_0 = (input_0_channel == 1) ? 0 : oc;
                unsigned int ih_0 = (input_0_height == 1) ? 0 : oh;
                unsigned int iw_0 = (input_0_width == 1) ? 0 : ow;
                unsigned int i_offset = get_dram_data_offset_format_5(input_0_height, input_0_width, ic_0, ih_0, iw_0);

                output_v[i_offset] = input_0_v[i_offset] + val_b; 
            }
        } else {
            if (shape_len > 3) {
                sp_log(LOG_ERROR_83Y, "CPU_FLOAT_ADD operand B rank %lu > 3 is not supported. RETURN!\n", shape_len);
                return 1;
            }

            unsigned int *strides_b = (unsigned int*)malloc(shape_len * sizeof(unsigned int));
            if (strides_b == NULL) {
                sp_log(LOG_ERROR_83Y, "Failed to allocate memory for strides_b. EXIT!\n");
                exit(1);
            }

            uint32_t *shape = (uint32_t*)(weight_start_addr + offset);
            offset += shape_len * sizeof(uint32_t);

            float *data_b = (float*)(weight_start_addr + offset);

            strides_b[shape_len - 1] = 1;
            for (int i = shape_len - 2; i >= 0; i--) {
                strides_b[i] = strides_b[i + 1] * shape[i + 1];
            }

            unsigned int out_indices[3];
            for (unsigned int oc = 0; oc < output_channel; oc++) {
                out_indices[0] = oc;
                for (unsigned int oh = 0; oh < output_height; oh++) {
                    out_indices[1] = oh;
                    for (unsigned int ow = 0; ow < output_width; ow++) {
                        out_indices[2] = ow;

                        unsigned int ic_0 = (input_0_channel == 1) ? 0 : oc;
                        unsigned int ih_0 = (input_0_height == 1) ? 0 : oh;
                        unsigned int iw_0 = (input_0_width == 1) ? 0 : ow;
                        unsigned int i_offset = get_dram_data_offset_format_5(input_0_height, input_0_width, ic_0, ih_0, iw_0);
                        float val_0 = input_0_v[i_offset];

                        unsigned int offset_b = 0;
                        for (unsigned int i = 0; i < shape_len; i++) {
                            int out_shape_idx = 3 - shape_len + i;
                            unsigned int b_shape_size = shape[i];
                            unsigned int out_shape_idx_val = out_indices[out_shape_idx];

                            unsigned int idx_b_i = (b_shape_size == 1) ? 0 : out_shape_idx_val;
                            offset_b += idx_b_i * strides_b[i];
                        }
                        float val_b = data_b[offset_b];

                        unsigned int o_offset = get_dram_data_offset_format_5(output_height, output_width, oc, oh, ow);

                        output_v[o_offset] = val_0 + val_b;
                    }
                }
            }
            free(strides_b);
        }
    }
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_ADD Node, index %u <<<\n", node->index);
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int run_add_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Add Test -----------\n");

    // Input 0 (A) - vit_190, from Div_31
    const unsigned int INPUT_A_C = 1;
    const unsigned int INPUT_A_H = 197;
    const unsigned int INPUT_A_W = 768;

    // Output - vit_191 (广播后的形状)
    const unsigned int OUTPUT_C = 1;
    const unsigned int OUTPUT_H = 197;
    const unsigned int OUTPUT_W = 768;

    const char* CONSTANT_B_BIN_FILE = "add_b.bin";      // 从 ONNX 提取的常量参数文件
    const char* OUTPUT_BIN_FILE = "c_output.bin";       // 输出到 c_output.bin

    size_t input_a_elements = INPUT_A_C * INPUT_A_H * INPUT_A_W;
    size_t output_elements = OUTPUT_C * OUTPUT_H * OUTPUT_W;

    float* input_a_buffer = (float*)malloc(input_a_elements * sizeof(float));
    float* output_buffer = (float*)malloc(output_elements * sizeof(float));
    char* param_b_buffer = NULL; // 用于存放常量 B 的形状和数据

    if (!input_a_buffer || !output_buffer) {
        sp_log(LOG_ERROR_83Y, "Add Test: 内存分配失败!\n");
        free(input_a_buffer); free(output_buffer);
        return 1;
    }

    // 生成输入数据 A
    sp_log(LOG_INFO_83Y, "Add Test: 正在生成输入 A 数据...\n");
    for (size_t i = 0; i < input_a_elements; ++i) {
        input_a_buffer[i] = (float)i * 0.01f + 0.1f;
    }

    // 加载常量 B (通过 export_add_b.py 脚本生成)
    FILE *fp_b = fopen(CONSTANT_B_BIN_FILE, "rb");
    if (!fp_b) {
        sp_log(LOG_ERROR_83Y, "Add Test: 无法打开常量文件 '%s'. 请运行 'python export_add_b.py' 生成此文件。\n", CONSTANT_B_BIN_FILE);
        free(input_a_buffer); free(output_buffer);
        return 1;
    }
    // 获取文件大小
    fseek(fp_b, 0, SEEK_END);
    size_t param_b_bytes = ftell(fp_b);
    fseek(fp_b, 0, SEEK_SET); // 重置文件指针
    
    param_b_buffer = (char*)malloc(param_b_bytes);
    if (!param_b_buffer) {
        sp_log(LOG_ERROR_83Y, "Add Test: 常量B内存分配失败!\n");
        fclose(fp_b); free(input_a_buffer); free(output_buffer);
        return 1;
    }
    fread(param_b_buffer, 1, param_b_bytes, fp_b);
    fclose(fp_b);
    sp_log(LOG_INFO_83Y, "Add Test: 已从 %s 加载常量数据 B (%zu bytes)。\n", CONSTANT_B_BIN_FILE, param_b_bytes);

    // 设置模拟的 DATA_NODE_DEF 结构
    // 节点 0: 输入 A
    mock_data_nodes[0].index = 0;
    mock_data_nodes[0].addr = (uintptr_t)input_a_buffer;
    mock_data_nodes[0].channel = INPUT_A_C;
    mock_data_nodes[0].height = INPUT_A_H;
    mock_data_nodes[0].width = INPUT_A_W;
    mock_data_nodes[0].format = 5;

    // 节点 1: 输出
    mock_data_nodes[1].index = 1;
    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = OUTPUT_C;
    mock_data_nodes[1].height = OUTPUT_H;
    mock_data_nodes[1].width = OUTPUT_W;
    mock_data_nodes[1].format = 5;

    // 设置 CPU_FLOAT_NODE_DEF 结构用于 Add 算子
    CPU_FLOAT_NODE_DEF add_node;
    add_node.index = 32; // 根据 ONNX 图的节点名称
    add_node.num_of_input_nodes = 1; // 仅一个张量输入 (input_data_node_0)，另一个操作数通过 start_addr 提供
    unsigned int input_indices[] = {0}; // 引用 mock_data_nodes[0]
    add_node.input_nodes_idx = input_indices;
    add_node.output_node_idx = 1; // 输出到 mock_data_nodes[1]
    add_node.start_addr = (uintptr_t)param_b_buffer; // 指向常量 B 的数据

    // 执行 Add 算子
    int result = exec_cpu_float_add_node(&add_node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "Add Test: exec_cpu_float_add_node 执行失败，返回码: %d\n", result);
    } else {
        sp_log(LOG_INFO_83Y, "Add Test: 执行成功，输出结果将保存到 %s\n", OUTPUT_BIN_FILE);
        FILE *fp_out = fopen(OUTPUT_BIN_FILE, "wb");
        if (fp_out) {
            fwrite(output_buffer, sizeof(float), output_elements, fp_out);
            fclose(fp_out);
            sp_log(LOG_INFO_83Y, "Add Test: 已将结果写入 %s。\n", OUTPUT_BIN_FILE);
        } else {
            sp_log(LOG_ERROR_83Y, "Add Test: 无法创建输出文件 %s\n", OUTPUT_BIN_FILE);
            result = 1;
        }
    }

    // 清理内存
    free(input_a_buffer);
    free(output_buffer);
    if (param_b_buffer) free(param_b_buffer); // 如果分配了，则释放
    return result;
}

int exec_cpu_float_erf_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_ERF Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_ERF node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    DATA_NODE_DEF *input_data_node = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (input_data_node->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_ERF input/output format invalid. RETURN!\n");
        return 1;
    }

    if (input_data_node->channel != output_data_node->channel ||
        input_data_node->height != output_data_node->height ||
        input_data_node->width != output_data_node->width) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_ERF input output shape mismatch. RETURN!\n");
        return 1;
    }

    unsigned int channel = input_data_node->channel;
    unsigned int height = input_data_node->height;
    unsigned int width = input_data_node->width;
    float *input_v = (float*)(input_data_node->addr + SWAP_SPACE_OFFSET);

    // 获取输出张量的数据指针
    float *output_v = (float*)(output_data_node->addr + SWAP_SPACE_OFFSET);
    uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    // 遍历输入张量的所有元素，并对其执行erf操作
    unsigned int total_elements = channel * height * width;
    for (unsigned int i = 0; i < total_elements; ++i) {
        output_v[i] = erf(input_v[i]);
    }
    
    // 如果需要缓存同步，请取消注释以下行
    // sync_l1_l2_specified_clean_and_invalid((unsigned int)input_v, total_elements * sizeof(float), IS_DCACHE);
    // sync_l1_l2_specified_only_clean((unsigned int)output_v, total_elements * sizeof(float), IS_DCACHE);

    // 打印结束日志
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_ERF Node, index %u <<<\n", node->index);
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int exec_cpu_float_matmul_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_MATMUL Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_MATMUL node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    DATA_NODE_DEF *input_data_node_0 = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (!input_data_node_0 || !output_data_node ||
        input_data_node_0->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_MATMUL input/output format invalid. RETURN!\n");
        return 1;
    }

    unsigned int input_0_channel = input_data_node_0->channel;
    unsigned int input_0_height = input_data_node_0->height;
    unsigned int input_0_width  = input_data_node_0->width;

    unsigned int output_channel = output_data_node->channel;
    unsigned int output_height  = output_data_node->height;
    unsigned int output_width   = output_data_node->width;

    float *input_0_v = (float *)(input_data_node_0->addr + SWAP_SPACE_OFFSET);
    float *output_v = (float *)(output_data_node->addr + SWAP_SPACE_OFFSET);
    uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    unsigned int offset = 0;

    // matmul_b shape：[K, M]
    uint32_t shape_len = *(uint32_t *)(weight_start_addr + offset);
    offset += sizeof(uint32_t);

    if (shape_len != 2) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_MATMUL weight shape_len %u != 2. RETURN!\n", shape_len);
        return 1;
    }

    uint32_t *shape = (uint32_t *)(weight_start_addr + offset);
    uint32_t K = shape[0];  // input dimension
    uint32_t M = shape[1];  // output dimension
    offset += shape_len * sizeof(uint32_t);

    float *weight_b = (float *)(weight_start_addr + offset);

    // 校验 input和weight是否匹配
    if (input_0_width != K || output_width != M || input_0_height != output_height) {
        sp_log(LOG_ERROR_83Y, 
               "CPU_FLOAT_MATMUL shape mismatch: A[%u,%u], B[%u,%u], Out[%u,%u,%u] RETURN!\n",
               input_0_height, input_0_width, K, M, output_channel, output_height, output_width);
        return 1;
    }

    for (unsigned int oc = 0; oc < output_channel; oc++) {
        for (unsigned int oh = 0; oh < output_height; oh++) {
            for (unsigned int ow = 0; ow < output_width; ow++) {
                unsigned int in_offset_base = get_dram_data_offset_format_5(input_0_height, input_0_width, oc, oh, 0);
                unsigned int out_offset = get_dram_data_offset_format_5(output_height, output_width, oc, oh, ow);

                float acc = 0.0f;
                for (unsigned int k = 0; k < K; k++) {
                    float val_a = input_0_v[in_offset_base + k];
                    float val_b = weight_b[k * M + ow];  // B is [K, M]
                    acc += val_a * val_b;
                }
                output_v[out_offset] = acc;
            }
        }
    }

    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_MATMUL Node, index %u <<<\n", node->index);
    return 0;
}

int run_matmul_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running MatMul Test -----------\n");

    // 输入维度
    const unsigned int INPUT_C = 1;
    const unsigned int INPUT_H = 197;
    const unsigned int INPUT_W = 768;

    // 输出维度
    const unsigned int OUTPUT_C = 1;
    const unsigned int OUTPUT_H = 197;
    const unsigned int OUTPUT_W = 768;

    const char* INPUT_BIN_FILE = "c_input.bin";
    const char* OUTPUT_BIN_FILE = "c_output.bin";
    const char* MATMUL_B_BIN_FILE = "matmul_b.bin";  // 权重文件

    size_t input_bytes = INPUT_C * INPUT_H * INPUT_W * sizeof(float);
    size_t output_bytes = OUTPUT_C * OUTPUT_H * OUTPUT_W * sizeof(float);

    // 计算 B 权重参数大小
    size_t weight_elements = INPUT_W * OUTPUT_W;
    size_t weight_bytes = weight_elements * sizeof(float);

    float* input_buffer = (float*)malloc(input_bytes);
    float* output_buffer = (float*)malloc(output_bytes);
    char* weight_buffer = NULL;

    if (!input_buffer || !output_buffer) {
        sp_log(LOG_ERROR_83Y, "内存分配失败!\n");
        return 1;
    }

    // 加载输入数据
    FILE* fp_in = fopen(INPUT_BIN_FILE, "rb");
    fread(input_buffer, sizeof(float), INPUT_H * INPUT_W, fp_in);
    fclose(fp_in);

    // 加载权重
    FILE* fp_b = fopen(MATMUL_B_BIN_FILE, "rb");
    // 获取文件大小
    fseek(fp_b, 0, SEEK_END);
    size_t param_size = ftell(fp_b);
    fseek(fp_b, 0, SEEK_SET);
    weight_buffer = (char*)malloc(param_size);

    // 读取整个文件
    fread(weight_buffer, 1, param_size, fp_b);
    fclose(fp_b);

    // 模拟 data_node 设置
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = INPUT_C;
    mock_data_nodes[0].height = INPUT_H;
    mock_data_nodes[0].width = INPUT_W;
    mock_data_nodes[0].format = 5;

    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = OUTPUT_C;
    mock_data_nodes[1].height = OUTPUT_H;
    mock_data_nodes[1].width = OUTPUT_W;
    mock_data_nodes[1].format = 5;

    CPU_FLOAT_NODE_DEF matmul_node;
    matmul_node.index = 120;
    matmul_node.num_of_input_nodes = 1;
    unsigned int input_idx = 0;
    matmul_node.input_nodes_idx = &input_idx;
    matmul_node.output_node_idx = 1;
    matmul_node.start_addr = (uintptr_t)weight_buffer;

    int result = exec_cpu_float_matmul_node(&matmul_node);
    if (result == 0) {
        FILE* fp_out = fopen(OUTPUT_BIN_FILE, "wb");
        fwrite(output_buffer, sizeof(float), OUTPUT_H * OUTPUT_W, fp_out);
        fclose(fp_out);
        sp_log(LOG_INFO_83Y, "MatMul 执行成功，输出写入 %s\n", OUTPUT_BIN_FILE);
    }

    free(input_buffer);
    free(output_buffer);
    free(weight_buffer);
    return result;
}

int exec_cpu_float_pow_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE)
    sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_POW Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_POW node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    DATA_NODE_DEF *input_data_node = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (input_data_node->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_POW input/output format invalid. RETURN!\n");
        return 1;
    }

    if (input_data_node->channel != output_data_node->channel ||
        input_data_node->height  != output_data_node->height  ||
        input_data_node->width   != output_data_node->width) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_POW input/output shape mismatch. RETURN!\n");
        return 1;
    }

    unsigned int channel         = input_data_node->channel;
    unsigned int height          = input_data_node->height;
    unsigned int width           = input_data_node->width;
    unsigned int total_elements  = channel * height* width;

    float *input_v  = (float*)(input_data_node->addr + SWAP_SPACE_OFFSET);
    float *output_v = (float*)(output_data_node->addr + SWAP_SPACE_OFFSET);
    // 获取权重起始地址
    uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    // 从参数中读取指数 y
    float exponent = *(float*)(weight_start_addr);
    for (unsigned int i = 0; i < total_elements; ++i) {
        output_v[i] = powf(input_v[i], exponent);
    }

    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_POW Node, index %u <<<\n", node->index);
    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int run_pow_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Pow Test (Model) -----------\n");

    // 模型定义的输入输出维度
    const unsigned int CHANNEL = 1;
    const unsigned int HEIGHT  = 197;
    const unsigned int WIDTH   = 768;
    const float EXPONENT_Y     = 2.0f;

    // 路径根据模型训练数据定义
    const char* INPUT_BIN_FILE  = "c_input.bin";
    const char* OUTPUT_BIN_FILE = "c_output.bin";

    unsigned int total_elements = CHANNEL * HEIGHT * WIDTH;
    size_t total_bytes = total_elements * sizeof(float);

    // 分配资源
    float* input_buffer  = (float*)malloc(total_bytes);
    float* output_buffer = (float*)malloc(total_bytes);
    float* param_buffer  = (float*)malloc(sizeof(float));   // Pow 的参数 y

    if (!input_buffer || !output_buffer || !param_buffer) {
        sp_log(LOG_ERROR_83Y, "POW测试内存分配失败。\n");
        return 1;
    }

    // 读取输入张量
    FILE *fp_in = fopen(INPUT_BIN_FILE, "rb");
    if (!fp_in) {
        sp_log(LOG_ERROR_83Y, "无法打开输入文件: %s\n", INPUT_BIN_FILE);
        free(input_buffer); free(output_buffer); free(param_buffer);
        return 1;
    }
    fread(input_buffer, sizeof(float), total_elements, fp_in);
    fclose(fp_in);
    sp_log(LOG_INFO_83Y, "读取输入数据成功，共 %u 个元素。\n", total_elements);

    // 写入指数参数 Y
    *param_buffer = EXPONENT_Y;

    // 设置数据节点信息
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = CHANNEL;
    mock_data_nodes[0].height = HEIGHT;
    mock_data_nodes[0].width = WIDTH;
    mock_data_nodes[0].format = 5;

    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = CHANNEL;
    mock_data_nodes[1].height = HEIGHT;
    mock_data_nodes[1].width = WIDTH;
    mock_data_nodes[1].format = 5;

    // 设置计算图节点（POW）
    CPU_FLOAT_NODE_DEF pow_node;
    pow_node.index = 186;
    pow_node.num_of_input_nodes = 1;
    unsigned int input_idx = 0;
    pow_node.input_nodes_idx = &input_idx;
    pow_node.output_node_idx = 1;
    pow_node.start_addr = (uintptr_t)param_buffer;

    // 执行 Pow 节点
    int result = exec_cpu_float_pow_node(&pow_node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "exec_cpu_float_pow_node 执行失败，返回码: %d\n", result);
        free(input_buffer); free(output_buffer); free(param_buffer);
        return result;
    }

    // 写入输出结果
    FILE* fp_out = fopen(OUTPUT_BIN_FILE, "wb");
    if (!fp_out) {
        sp_log(LOG_ERROR_83Y, "无法创建输出文件: %s\n", OUTPUT_BIN_FILE);
        free(input_buffer); free(output_buffer); free(param_buffer);
        return 1;
    }
    fwrite(output_buffer, sizeof(float), total_elements, fp_out);
    fclose(fp_out);

    sp_log(LOG_INFO_83Y, "POW执行完成，结果写入至 %s\n", OUTPUT_BIN_FILE);

    // 清理资源
    free(input_buffer);
    free(output_buffer);
    free(param_buffer);

    return 0;
}

int exec_cpu_float_sqrt_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_SQRT Node, index %u >>>\n", node->index);
    
    // 校验输入数量
    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SQRT node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }
    // 获取输入输出节点
    DATA_NODE_DEF *input_data_node = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);
    // 检查浮点格式
    if (input_data_node->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SQRT input/output format invalid. RETURN!\n");
        return 1;
    }
    // 检查 shape 是否一致
    if (input_data_node->channel != output_data_node->channel ||
        input_data_node->height  != output_data_node->height  ||
        input_data_node->width   != output_data_node->width) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SQRT input/output shape mismatch. RETURN!\n");
        return 1;
    }
    // 获取维度信息
    unsigned int channel        = input_data_node->channel;
    unsigned int height         = input_data_node->height;
    unsigned int width          = input_data_node->width;
    unsigned int total_elements = channel * height* width;
    // 获取数据指针
    float *input_v  = (float*)(input_data_node->addr + SWAP_SPACE_OFFSET);
    float *output_v = (float*)(output_data_node->addr + SWAP_SPACE_OFFSET);
    // 统一风格：获取权重起始地址（即使当前未使用）
    unsigned int weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    // 👉 若未来需要可控参数，可在这里读取
    // float scale = *(float*)(weight_start_addr);
    // 例：output[i] = scale * sqrtf(input_v[i])
    // 执行逐元素 sqrt
    for (unsigned int i = 0; i < total_elements; ++i) {
        if (input_v[i] < 0.0f) {
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SQRT 输入为负数：index %u, value=%f. 设置为0.\n", i, input_v[i]);
            output_v[i] = 0.0f; // 安全处理 √负数
        } else {
            output_v[i] = sqrtf(input_v[i]);
        }
    }
    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_SQRT Node, index %u <<<\n", node->index);
    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int run_sqrt_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Sqrt Test (from ONNX) -----------\n");

    // 输入尺寸来源于：onnx图：1×197×1
    const unsigned int CHANNEL = 1;
    const unsigned int HEIGHT  = 197;
    const unsigned int WIDTH   = 1;

    const unsigned int total_elements = CHANNEL * HEIGHT * WIDTH;
    const size_t total_bytes = total_elements * sizeof(float);

    const char* INPUT_BIN_FILE  = "c_input.bin";
    const char* OUTPUT_BIN_FILE = "c_output.bin";

    // 分配内存
    float* input_buffer  = (float*)malloc(total_bytes);
    float* output_buffer = (float*)malloc(total_bytes);
    if (!input_buffer || !output_buffer) {
        sp_log(LOG_ERROR_83Y, "💥 分配内存失败\n");
        return 1;
    }

    // 加载输入数据
    FILE* fp_in = fopen(INPUT_BIN_FILE, "rb");
    if (!fp_in) {
        sp_log(LOG_ERROR_83Y, "❌ 无法读取输入文件: %s\n", INPUT_BIN_FILE);
        free(input_buffer); free(output_buffer);
        return 1;
    }

    fread(input_buffer, sizeof(float), total_elements, fp_in);
    fclose(fp_in);
    sp_log(LOG_INFO_83Y, "✅ 成功加载 %s\n", INPUT_BIN_FILE);

    // 设置 input_data_node
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = CHANNEL;
    mock_data_nodes[0].height  = HEIGHT;
    mock_data_nodes[0].width   = WIDTH;
    mock_data_nodes[0].format  = 5;  // float 格式

    // 设置 output_data_node
    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = CHANNEL;
    mock_data_nodes[1].height  = HEIGHT;
    mock_data_nodes[1].width   = WIDTH;
    mock_data_nodes[1].format  = 5;

    // 构造 sqrt 执行节点
    CPU_FLOAT_NODE_DEF sqrt_node;
    sqrt_node.index = 190;  // 对应 vit_190 输出
    sqrt_node.num_of_input_nodes = 1;
    static unsigned int input_idx = 0;
    sqrt_node.input_nodes_idx = &input_idx;
    sqrt_node.output_node_idx = 1;
    sqrt_node.start_addr = 0;  // 无参数

    // 执行
    int ret = exec_cpu_float_sqrt_node(&sqrt_node);
    if (ret != 0) {
        sp_log(LOG_ERROR_83Y, "sqrt_node 执行失败\n");
        free(input_buffer); free(output_buffer);
        return ret;
    }

    // 保存输出
    FILE* fp_out = fopen(OUTPUT_BIN_FILE, "wb");
    if (!fp_out) {
        sp_log(LOG_ERROR_83Y, "无法写入输出文件: %s\n", OUTPUT_BIN_FILE);
        free(input_buffer); free(output_buffer);
        return 1;
    }

    fwrite(output_buffer, sizeof(float), total_elements, fp_out);
    fclose(fp_out);
    sp_log(LOG_INFO_83Y, "输出成功保存至 %s\n", OUTPUT_BIN_FILE);

    // 清理资源
    free(input_buffer);
    free(output_buffer);
    return 0;
}

int exec_cpu_float_gather_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_GATHER Node, index %u >>>\n", node->index);

    // This implementation handles a specific Gather case seen in the ONNX graph:
    // It has one data input tensor.
    // The 'axis' and a single 'index' are read from the weight parameters.
    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_GATHER node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    // Get input and output node definitions
    DATA_NODE_DEF *data_node = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_node = get_data_node(node->output_node_idx);

    // Check data format consistency (format 5 is float).
    if (data_node->format != 5 || output_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_GATHER input/output format invalid (must be format 5). RETURN!\n");
        return 1;
    }

    // Get 'data' tensor information
    unsigned int data_c = data_node->channel;
    unsigned int data_h = data_node->height;
    unsigned int data_w = data_node->width;
    float *data_v = (float *)(data_node->addr + SWAP_SPACE_OFFSET);

    // Get 'output' tensor information
    unsigned int output_c = output_node->channel;
    unsigned int output_h = output_node->height;
    unsigned int output_w = output_node->width;
    float *output_v = (float *)(output_node->addr + SWAP_SPACE_OFFSET);

    // Get parameters from the weight section.
    // The Python rule `struct.pack('>q', ...)` writes two 8-byte integers.
    uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    int64_t axis = *(int64_t *)weight_start_addr;
    int64_t index_to_gather = *(int64_t *)(weight_start_addr + 8);

    // Handle negative axis value, assuming data rank is 3 (CHW)
    if (axis < 0) {
        axis += 3;
    }
    
    unsigned int out_offset = 0;

    // Perform the gather operation.
    // It copies the selected slice into the output tensor, assuming the output tensor is contiguous.
    switch (axis) {
        case 0: { // Gather along the channel axis. Output shape [1, H, W]
            if (index_to_gather < 0) index_to_gather += data_c;
            if (index_to_gather < 0 || (unsigned long long)index_to_gather >= data_c) {
                sp_log(LOG_ERROR_83Y, "GATHER Error: index %lld is out of bounds for axis 0 size %u.\n", index_to_gather, data_c);
                return 1;
            }

            for (unsigned int h = 0; h < data_h; ++h) {
                for (unsigned int w = 0; w < data_w; ++w) {
                    unsigned int in_offset = get_dram_data_offset_format_5(data_h, data_w, index_to_gather, h, w);
                    output_v[out_offset++] = data_v[in_offset];
                }
            }
            break;
        }
        case 1: { // Gather along the height axis. Output shape [C, 1, W]
            if (index_to_gather < 0) index_to_gather += data_h;
            if (index_to_gather < 0 || (unsigned long long)index_to_gather >= data_h) {
                sp_log(LOG_ERROR_83Y, "GATHER Error: index %lld is out of bounds for axis 1 size %u.\n", index_to_gather, data_h);
                return 1;
            }
            
            for (unsigned int c = 0; c < data_c; ++c) {
                for (unsigned int w = 0; w < data_w; ++w) {
                    unsigned int in_offset = get_dram_data_offset_format_5(data_h, data_w, c, index_to_gather, w);
                    output_v[out_offset++] = data_v[in_offset];
                }
            }
            break;
        }
        case 2: { // Gather along the width axis. Output shape [C, H, 1]
            if (index_to_gather < 0) index_to_gather += data_w;
            if (index_to_gather < 0 || (unsigned long long)index_to_gather >= data_w) {
               sp_log(LOG_ERROR_83Y, "GATHER Error: index %lld is out of bounds for axis 2 size %u.\n", index_to_gather, data_w);
               return 1;
            }

            for (unsigned int c = 0; c < data_c; ++c) {
                for (unsigned int h = 0; h < data_h; ++h) {
                    unsigned int in_offset = get_dram_data_offset_format_5(data_h, data_w, c, h, index_to_gather);
                    output_v[out_offset++] = data_v[in_offset];
                }
            }
            break;
        }
        default:
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_GATHER unsupported axis %lld for 3D tensor. RETURN!\n", axis);
            return 1;
    }

    // Verify if the number of copied elements matches the output tensor size.
    unsigned int output_total_elements = output_c * output_h * output_w;
    if (out_offset != output_total_elements) {
        sp_log(LOG_ERROR_83Y, "GATHER Error: Mismatch in element count. Copied %u, expected %u.\n", out_offset, output_total_elements);
        return 1;
    }

    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_GATHER Node, index %u <<<\n", node->index);
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int run_gather_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Gather Test -----------\n");

    // 模拟的输入信息（来自 ONNX 图）
    const unsigned int C = 1;
    const unsigned int H = 197;
    const unsigned int W = 768;

    // gather(axis=1, index=0) => 输出 1×1×768
    const int64_t axis = 1;
    const int64_t gather_index = 0;

    const char *INPUT_BIN_FILE = "c_input.bin";
    const char *OUTPUT_BIN_FILE = "c_output.bin";

    unsigned int input_elements = C * H * W;
    unsigned int output_elements = C * 1 * W;
    size_t input_bytes = input_elements * sizeof(float);
    size_t output_bytes = output_elements * sizeof(float);

    float* input_buffer = (float*)malloc(input_bytes);
    float* output_buffer = (float*)malloc(output_bytes);
    int64_t* param_buffer = (int64_t*)malloc(2 * sizeof(int64_t)); // axis & index

    for (int i = 0; i < 5; i++) {
        printf("INPUT[%d] = %.6f\n", i, ((float*)input_buffer)[i]);
    }

    if (!input_buffer || !output_buffer || !param_buffer) {
        sp_log(LOG_ERROR_83Y, "内存分配失败!\n");
        return 1;
    }

    // 加载输入数据
    FILE *fp = fopen(INPUT_BIN_FILE, "rb");
    if (!fp) {
        sp_log(LOG_ERROR_83Y, "无法打开输入文件 %s\n", INPUT_BIN_FILE);
        free(input_buffer); free(output_buffer); free(param_buffer);
        return 1;
    }
    fread(input_buffer, sizeof(float), input_elements, fp);
    fclose(fp);

    // 设置 Gather 参数
    param_buffer[0] = axis;
    param_buffer[1] = gather_index;

    // 设置模拟数据节点结构
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = C;
    mock_data_nodes[0].height = H;
    mock_data_nodes[0].width = W;
    mock_data_nodes[0].format = 5;

    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = C;
    mock_data_nodes[1].height = 1;
    mock_data_nodes[1].width = W;
    mock_data_nodes[1].format = 5;

    // 设置计算图节点
    CPU_FLOAT_NODE_DEF node = {0};
    node.index = 962;
    node.num_of_input_nodes = 1;
    unsigned int input_idx = 0;
    node.input_nodes_idx = &input_idx;
    node.output_node_idx = 1;
    node.start_addr = (uintptr_t)param_buffer;

    int result = exec_cpu_float_gather_node(&node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "Gather 节点执行失败！\n");
        return result;
    }

    // 保存输出内容
    FILE* fp_out = fopen(OUTPUT_BIN_FILE, "wb");
    if (!fp_out) {
        sp_log(LOG_ERROR_83Y, "无法创建输出文件 %s\n", OUTPUT_BIN_FILE);
        return 1;
    }
    fwrite(output_buffer, sizeof(float), output_elements, fp_out);
    fclose(fp_out);

    sp_log(LOG_INFO_83Y, "Gather 测试成功，输出写入文件 %s\n", OUTPUT_BIN_FILE);

    // 清理内存
    free(input_buffer);
    free(output_buffer);
    free(param_buffer);

    return 0;
}

int exec_cpu_float_reducemean_node(CPU_FLOAT_NODE_DEF *node){
    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_REDUCEMEAN Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_REDUCEMEAN node->num_of_input_nodes %u != 1. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    DATA_NODE_DEF *input_data_node = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_data_node = get_data_node(node->output_node_idx);

    if (input_data_node->format != 5 || output_data_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_REDUCEMEAN input/output format invalid. RETURN!\n");
        return 1;
    }

    // Get input tensor info
    unsigned int input_c = input_data_node->channel;
    unsigned int input_h = input_data_node->height;
    unsigned int input_w = input_data_node->width;
    float *input_v = (float *)(input_data_node->addr + SWAP_SPACE_OFFSET);

    // Get output tensor info
    unsigned int output_c = output_data_node->channel;
    unsigned int output_h = output_data_node->height;
    unsigned int output_w = output_data_node->width;
    float *output_v = (float *)(output_data_node->addr + SWAP_SPACE_OFFSET);

    // Get parameters from weight section
    uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
    unsigned int offset = 0;

    // 1. Read the number of axes to reduce
    uint32_t num_axes = *(uint32_t*)(weight_start_addr + offset);
    offset += sizeof(uint32_t);

    // 2. Read the axes values (assuming int32_t based on byte_num+=4)
    int32_t* axes_to_reduce = (int32_t*)(weight_start_addr + offset);
    for (uint32_t i = 0; i < num_axes; i++) {
        if (axes_to_reduce[i] < 0) {
            axes_to_reduce[i] += 3; // 将负轴转换为正索引 (0:C, 1:H, 2:W)
        }
    }
    // Handle cases based on the number of axes to reduce
    if (num_axes == 0) { // Reduce nothing, just copy
        if (input_c != output_c || input_h != output_h || input_w != output_w) {
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_REDUCEMEAN with no axes requires input and output shapes to be identical. RETURN!\n");
            return 1;
        }
        for (unsigned int i = 0; i < input_c * input_h * input_w; ++i) {
            output_v[i] = input_v[i];
        }
    } else if (num_axes == 1) { // Reduce a single axis
        int32_t axis = axes_to_reduce[0];
        if (axis < 0) axis += 3; // Support negative axis for rank 3 tensor

        switch(axis) {
            case 0: // Reduce along channel (C)
                for (unsigned int h = 0; h < input_h; ++h) {
                    for (unsigned int w = 0; w < input_w; ++w) {
                        float sum = 0.0f;
                        for (unsigned int c = 0; c < input_c; ++c) {
                            sum += input_v[get_dram_data_offset_format_5(input_h, input_w, c, h, w)];
                        }
                        // Assuming keepdims=true, output shape is [1, H, W]
                        output_v[get_dram_data_offset_format_5(output_h, output_w, 0, h, w)] = sum / input_c;
                    }
                }
                break;
            case 1: // Reduce along height (H)
                for (unsigned int c = 0; c < input_c; ++c) {
                    for (unsigned int w = 0; w < input_w; ++w) {
                        float sum = 0.0f;
                        for (unsigned int h = 0; h < input_h; ++h) {
                            sum += input_v[get_dram_data_offset_format_5(input_h, input_w, c, h, w)];
                        }
                        // Assuming keepdims=true, output shape is [C, 1, W]
                        output_v[get_dram_data_offset_format_5(output_h, output_w, c, 0, w)] = sum / input_h;
                    }
                }
                break;
            case 2: // Reduce along width (W)
                for (unsigned int c = 0; c < input_c; ++c) {
                    for (unsigned int h = 0; h < input_h; ++h) {
                        float sum = 0.0f;
                        for (unsigned int w = 0; w < input_w; ++w) {
                            sum += input_v[get_dram_data_offset_format_5(input_h, input_w, c, h, w)];
                        }
                        // Assuming keepdims=true, output shape is [C, H, 1]
                        output_v[get_dram_data_offset_format_5(output_h, output_w, c, h, 0)] = sum / input_w;
                    }
                }
                break;
            default:
                sp_log(LOG_ERROR_83Y, "CPU_FLOAT_REDUCEMEAN invalid axis %ld. RETURN!\n", axis);
                return 1;
        }
    } else if (num_axes == 2) { // Reduce two axes
        bool reduce_c = false, reduce_h = false, reduce_w = false;
        for (uint32_t i = 0; i < num_axes; ++i) {
            int32_t axis = axes_to_reduce[i];
            if (axis < 0) axis += 3;
            if (axis == 0) reduce_c = true;
            else if (axis == 1) reduce_h = true;
            else if (axis == 2) reduce_w = true;
        }

        if (reduce_h && reduce_w) { // Reduce H and W, keep C
            for (unsigned int c = 0; c < input_c; c++) {
                float sum = 0.0f;
                for (unsigned int h = 0; h < input_h; h++) {
                    for (unsigned int w = 0; w < input_w; w++) {
                        sum += input_v[get_dram_data_offset_format_5(input_h, input_w, c, h, w)];
                    }
                }
                // Assuming output shape [C, 1, 1]
                output_v[get_dram_data_offset_format_5(output_h, output_w, c, 0, 0)] = sum / (input_h * input_w);
            }
        } else {
             sp_log(LOG_ERROR_83Y, "CPU_FLOAT_REDUCEMEAN unsupported combination of 2 axes. RETURN!\n");
             return 1;
        }

    } else if (num_axes == 3) { // Reduce all axes
        float sum = 0.0f;
        unsigned int total_elements = input_c * input_h * input_w;
        for (unsigned int i = 0; i < total_elements; ++i) {
            sum += input_v[i];
        }
        // Output is a single scalar value [1, 1, 1]
        output_v[0] = sum / total_elements;
    } else {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_REDUCEMEAN unsupported number of axes: %lu. RETURN!\n", num_axes);
        return 1;
    }

    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_REDUCEMEAN Node, index %u <<<\n", node->index);
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int run_reducemean_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running ReduceMean Test -----------\n");

    const unsigned int C = 1;
    const unsigned int H = 197;
    const unsigned int W = 768;

    // reduce axis = -1 → width axis
    const int32_t NUM_AXES = 1;
    const int32_t AXIS = -1;

    const char* INPUT_BIN_FILE  = "c_input.bin";
    const char* OUTPUT_BIN_FILE = "c_output.bin";

    unsigned int input_elements = C * H * W;
    unsigned int output_elements = C * H * 1;

    size_t input_bytes = input_elements * sizeof(float);
    size_t output_bytes = output_elements * sizeof(float);

    float* input_buffer = (float*)malloc(input_bytes);
    float* output_buffer = (float*)malloc(output_bytes);
    char* param_buffer = (char*)malloc(sizeof(uint32_t) + NUM_AXES * sizeof(int32_t));

    if (!input_buffer || !output_buffer || !param_buffer) {
        sp_log(LOG_ERROR_83Y, "内存分配失败!\n");
        return 1;
    }

    // 读取输入数据
    FILE* fp = fopen(INPUT_BIN_FILE, "rb");
    if (!fp) {
        sp_log(LOG_ERROR_83Y, "无法打开输入文件 %s\n", INPUT_BIN_FILE);
        free(input_buffer); free(output_buffer); free(param_buffer);
        return 1;
    }
    fread(input_buffer, sizeof(float), input_elements, fp);
    fclose(fp);

    // 写入 reduce 参数：num_axes + axis_values
    *(uint32_t*)param_buffer = NUM_AXES;
    *(int32_t*)(param_buffer + sizeof(uint32_t)) = AXIS;

    // 设置 mock 节点
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = C;
    mock_data_nodes[0].height = H;
    mock_data_nodes[0].width = W;
    mock_data_nodes[0].format = 5;

    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = C;
    mock_data_nodes[1].height = H;
    mock_data_nodes[1].width = 1;
    mock_data_nodes[1].format = 5;

    // 配置计算图节点
    CPU_FLOAT_NODE_DEF node = {0};
    node.index = 187;
    node.num_of_input_nodes = 1;
    static unsigned int input_idx = 0;
    node.input_nodes_idx = &input_idx;
    node.output_node_idx = 1;
    node.start_addr = (uintptr_t)param_buffer;

    // 执行 ReduceMean 节点
    int result = exec_cpu_float_reducemean_node(&node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "ReduceMean 执行失败！返回码: %d\n", result);
    } else {
        sp_log(LOG_INFO_83Y, "ReduceMean 执行成功。\n");
    }

    // 输出结果
    FILE* fp_out = fopen(OUTPUT_BIN_FILE, "wb");
    fwrite(output_buffer, sizeof(float), output_elements, fp_out);
    fclose(fp_out);

    sp_log(LOG_INFO_83Y, "ReduceMean 输出写入 %s\n", OUTPUT_BIN_FILE);

    // 清理
    free(input_buffer); free(output_buffer); free(param_buffer);
    return result;
}

int exec_cpu_float_sub_node(CPU_FLOAT_NODE_DEF *node) {
    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, ">>> Execute CPU_FLOAT_SUB Node, index %u >>>\n", node->index);

    if (node->num_of_input_nodes != 1 && node->num_of_input_nodes != 2) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SUB node->num_of_input_nodes %u is not 1 or 2. RETURN!\n", node->num_of_input_nodes);
        return 1;
    }

    // Get input tensor A and output tensor C
    DATA_NODE_DEF *input_A_node = get_data_node(node->input_nodes_idx[0]);
    DATA_NODE_DEF *output_C_node = get_data_node(node->output_node_idx);

    if (input_A_node->format != 5 || output_C_node->format != 5) {
        sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SUB input/output format invalid. RETURN!\n");
        return 1;
    }

    // Get shapes and data pointers for A and C
    unsigned int input_A_c = input_A_node->channel;
    unsigned int input_A_h = input_A_node->height;
    unsigned int input_A_w = input_A_node->width;
    float *input_A_v = (float *)(input_A_node->addr + SWAP_SPACE_OFFSET);

    unsigned int output_c = output_C_node->channel;
    unsigned int output_h = output_C_node->height;
    unsigned int output_w = output_C_node->width;
    float *output_v = (float *)(output_C_node->addr + SWAP_SPACE_OFFSET);
    
    // --- Logic to handle both 2-input and 1-input+weight cases ---

    if (node->num_of_input_nodes == 2) {
        // --- CASE 1: B is the second input tensor ---
        DATA_NODE_DEF *input_B_node = get_data_node(node->input_nodes_idx[1]);
        if (input_B_node->format != 5) {
            sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SUB input B format invalid. RETURN!\n");
            return 1;
        }

        unsigned int input_B_c = input_B_node->channel;
        unsigned int input_B_h = input_B_node->height;
        unsigned int input_B_w = input_B_node->width;
        float *input_B_v = (float *)(input_B_node->addr + SWAP_SPACE_OFFSET);

        // Perform element-wise subtraction with broadcasting
        for (unsigned int c = 0; c < output_c; c++) {
            for (unsigned int h = 0; h < output_h; h++) {
                for (unsigned int w = 0; w < output_w; w++) {
                    unsigned int c_a = (input_A_c == 1) ? 0 : c;
                    unsigned int h_a = (input_A_h == 1) ? 0 : h;
                    unsigned int w_a = (input_A_w == 1) ? 0 : w;
                    unsigned int offset_a = get_dram_data_offset_format_5(input_A_h, input_A_w, c_a, h_a, w_a);
                    
                    unsigned int c_b = (input_B_c == 1) ? 0 : c;
                    unsigned int h_b = (input_B_h == 1) ? 0 : h;
                    unsigned int w_b = (input_B_w == 1) ? 0 : w;
                    unsigned int offset_b = get_dram_data_offset_format_5(input_B_h, input_B_w, c_b, h_b, w_b);

                    unsigned int offset_out = get_dram_data_offset_format_5(output_h, output_w, c, h, w);
                    output_v[offset_out] = input_A_v[offset_a] - input_B_v[offset_b];
                }
            }
        }
    } else { // num_of_input_nodes == 1
        // --- CASE 2: B is a constant from the weight section ---
        uintptr_t weight_start_addr = node->start_addr + DRAM_WEIGHT_OFFSET;
        unsigned int offset = 0;

        uint32_t shape_len_b = *(uint32_t*)(weight_start_addr + offset);
        offset += sizeof(uint32_t);

        if (shape_len_b == 0) {
            // B is a scalar
            float val_b = *(float*)(weight_start_addr + offset);
            for (unsigned int i = 0; i < output_c * output_h * output_w; ++i) {
                output_v[i] = input_A_v[i] - val_b; // No broadcasting needed for A if B is scalar
            }
        } else {
            // B is a tensor
            if (shape_len_b > 3) {
                sp_log(LOG_ERROR_83Y, "CPU_FLOAT_SUB operand B rank %u > 3 is not supported. RETURN!\n", shape_len_b);
                return 1;
            }

            uint32_t *shape_b = (uint32_t*)(weight_start_addr + offset);
            offset += shape_len_b * sizeof(uint32_t);
            float *data_b = (float*)(weight_start_addr + offset);
            
            // Infer B's dimensions from its shape array
            unsigned int c_b = (shape_len_b == 3) ? shape_b[0] : 1;
            unsigned int h_b = (shape_len_b >= 2) ? shape_b[shape_len_b - 2] : 1;
            unsigned int w_b = (shape_len_b >= 1) ? shape_b[shape_len_b - 1] : 1;

            // Perform element-wise subtraction with broadcasting A - B(from weight)
            for (unsigned int c = 0; c < output_c; c++) {
                for (unsigned int h = 0; h < output_h; h++) {
                    for (unsigned int w = 0; w < output_w; w++) {
                        unsigned int c_a = (input_A_c == 1) ? 0 : c;
                        unsigned int h_a = (input_A_h == 1) ? 0 : h;
                        unsigned int w_a = (input_A_w == 1) ? 0 : w;
                        unsigned int offset_a = get_dram_data_offset_format_5(input_A_h, input_A_w, c_a, h_a, w_a);
                        
                        unsigned int c_idx_b = (c_b == 1) ? 0 : c;
                        unsigned int h_idx_b = (h_b == 1) ? 0 : h;
                        unsigned int w_idx_b = (w_b == 1) ? 0 : w;
                        unsigned int offset_b = get_dram_data_offset_format_5(h_b, w_b, c_idx_b, h_idx_b, w_idx_b);

                        unsigned int offset_out = get_dram_data_offset_format_5(output_h, output_w, c, h, w);
                        output_v[offset_out] = input_A_v[offset_a] - data_b[offset_b];
                    }
                }
            }
        }
    }

    if (NPU_PRINT_VERBOSE)
        sp_log(LOG_INFO_83Y, "<<< Execute CPU_FLOAT_SUB Node, index %u <<<\n", node->index);
    if (NPU_PRINT_VERBOSE) sp_log(LOG_INFO_83Y, "<<< FINISH! <<<\n");
    return 0;
}

int run_add_normalize_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Add + ReduceMean + Sub 测试 -----------\n");

    // 输入形状: (1, 197, 768)
    const unsigned int CHANNEL = 1;
    const unsigned int HEIGHT  = 197;
    const unsigned int WIDTH   = 768;
    const unsigned int TOTAL_ELEMENTS = CHANNEL * HEIGHT * WIDTH;
    const size_t TOTAL_BYTES = TOTAL_ELEMENTS * sizeof(float);

    const char* INPUT_FILE         = "c_input.bin";
    const char* ADD_B_PARAM_FILE   = "add_b.bin";         // ✅ Python 写出的带 shape 的参数
    const char* OUTPUT_FILE        = "c_output.bin";
    const char* ADD_OUTPUT_FILE    = "debug_add_out.bin";
    const char* MEAN_OUTPUT_FILE   = "debug_mean_out.bin";

    // 分配必要内存
    float *input_buffer  = (float*)malloc(TOTAL_BYTES);
    float *add_out       = (float*)malloc(TOTAL_BYTES);
    float *mean_output   = (float*)malloc(HEIGHT * sizeof(float));  // (1,197,1)
    float *final_output  = (float*)malloc(TOTAL_BYTES);

    if (!input_buffer || !add_out || !mean_output || !final_output) {
        sp_log(LOG_ERROR_83Y, "[内存错误] 资源分配失败！\n");
        return 1;
    }

    // 读取原始输入
    FILE* fp = fopen(INPUT_FILE, "rb");
    fread(input_buffer, sizeof(float), TOTAL_ELEMENTS, fp);
    fclose(fp);

    // ✅ 加载 add_b.bin（包含形状 + 数据）
    FILE* fp_add_b = fopen(ADD_B_PARAM_FILE, "rb");
    if (!fp_add_b) {
        sp_log(LOG_ERROR_83Y, "无法打开参数文件: %s\n", ADD_B_PARAM_FILE);
        return 1;
    }
    fseek(fp_add_b, 0, SEEK_END);
    size_t add_b_param_size = ftell(fp_add_b);
    fseek(fp_add_b, 0, SEEK_SET);
    char* param_add = (char*)malloc(add_b_param_size);
    fread(param_add, 1, add_b_param_size, fp_add_b);
    fclose(fp_add_b);

    // mock_data_nodes[0]: 输入 vit_181
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = 1;
    mock_data_nodes[0].height = HEIGHT;
    mock_data_nodes[0].width  = WIDTH;
    mock_data_nodes[0].format = 5;

    // mock_data_nodes[1]: Add 输出 vit_182
    mock_data_nodes[1].addr = (uintptr_t)add_out;
    mock_data_nodes[1].channel = 1;
    mock_data_nodes[1].height = HEIGHT;
    mock_data_nodes[1].width  = WIDTH;
    mock_data_nodes[1].format = 5;

    // === Step 1: Add 操作 ===
    CPU_FLOAT_NODE_DEF add_node = {0};
    add_node.index = 200;
    add_node.num_of_input_nodes = 1;
    static unsigned int input_idx_add = 0;
    add_node.input_nodes_idx = &input_idx_add;
    add_node.output_node_idx = 1;
    add_node.start_addr = (uintptr_t)param_add;

    if (exec_cpu_float_add_node(&add_node)) {
        sp_log(LOG_ERROR_83Y, "Add 节点执行失败\n");
        return 1;
    }

    FILE* fp_add_out = fopen(ADD_OUTPUT_FILE, "wb");
    fwrite(add_out, sizeof(float), TOTAL_ELEMENTS, fp_add_out);
    fclose(fp_add_out);
    sp_log(LOG_INFO_83Y, "✅ Add 输出已写入: %s\n", ADD_OUTPUT_FILE);

    // mock_data_nodes[2]: ReduceMean 输出
    mock_data_nodes[2].addr = (uintptr_t)mean_output;
    mock_data_nodes[2].channel = 1;
    mock_data_nodes[2].height  = HEIGHT;
    mock_data_nodes[2].width   = 1;
    mock_data_nodes[2].format  = 5;

    // === Step 2: ReduceMean 操作 ===
    // 参数 shape: 1 个 axis [-1]
    char* param_reduce = (char*)malloc(sizeof(uint32_t) + sizeof(int32_t));
    *(uint32_t*)param_reduce = 1;
    *(int32_t*)(param_reduce + 4) = -1;

    CPU_FLOAT_NODE_DEF reduce_node = {0};
    reduce_node.index = 201;
    static unsigned int input_idx_reduce = 1;
    reduce_node.num_of_input_nodes = 1;
    reduce_node.input_nodes_idx = &input_idx_reduce;
    reduce_node.output_node_idx = 2;
    reduce_node.start_addr = (uintptr_t)param_reduce;

    if (exec_cpu_float_reducemean_node(&reduce_node)) {
        sp_log(LOG_ERROR_83Y, "ReduceMean 节点执行失败\n");
        return 1;
    }

    FILE* fp_mean = fopen(MEAN_OUTPUT_FILE, "wb");
    fwrite(mean_output, sizeof(float), HEIGHT, fp_mean);
    fclose(fp_mean);
    sp_log(LOG_INFO_83Y, "✅ ReduceMean 输出保存到: %s\n", MEAN_OUTPUT_FILE);

    // === Step 3: Sub 操作 ===
    // 构造带 shape 的参数 buffer：shape=(1,197,1)
    size_t param_sub_size = sizeof(uint32_t) + 3 * sizeof(uint32_t) + HEIGHT * sizeof(float);
    char* param_sub = (char*)malloc(param_sub_size);
    *(uint32_t*)param_sub = 3;
    uint32_t* sub_shape = (uint32_t*)(param_sub + sizeof(uint32_t));
    sub_shape[0] = 1;
    sub_shape[1] = HEIGHT;
    sub_shape[2] = 1;
    memcpy(param_sub + 16, mean_output, HEIGHT * sizeof(float));

    mock_data_nodes[3].addr = (uintptr_t)final_output;
    mock_data_nodes[3].channel = 1;
    mock_data_nodes[3].height = HEIGHT;
    mock_data_nodes[3].width  = WIDTH;
    mock_data_nodes[3].format = 5;

    CPU_FLOAT_NODE_DEF sub_node = {0};
    static unsigned int input_idx_sub = 1;
    sub_node.index = 202;
    sub_node.num_of_input_nodes = 1;
    sub_node.input_nodes_idx = &input_idx_sub;
    sub_node.output_node_idx = 3;
    sub_node.start_addr = (uintptr_t)param_sub;

    if (exec_cpu_float_sub_node(&sub_node)) {
        sp_log(LOG_ERROR_83Y, "Sub 节点执行失败\n");
        return 1;
    }

    FILE* fp_out = fopen(OUTPUT_FILE, "wb");
    fwrite(final_output, sizeof(float), TOTAL_ELEMENTS, fp_out);
    fclose(fp_out);
    sp_log(LOG_INFO_83Y, "✅ 最终输出保存至: %s\n", OUTPUT_FILE);

    // 清理资源
    free(input_buffer);
    free(add_out);
    free(mean_output);
    free(final_output);
    free(param_add);
    free(param_reduce);
    free(param_sub);

    return 0;
}

// =================================================================
// 3. 测试主程序 (Main Test Logic)
// =================================================================
int run_softmax_test() {
    sp_log(LOG_INFO_83Y, "----------- Running Softmax Test -----------\n");
    // --- 用户需要配置的参数 ---
    const unsigned int INPUT_C = 768;
    const unsigned int INPUT_H = 14;
    const unsigned int INPUT_W = 14;
    const int32_t      AXIS_TO_TEST = 2;
    const char*        INPUT_BIN_FILE = "softmax_input.bin";
    const char*        OUTPUT_BIN_FILE = "softmax_output.bin";
    // ---------------------------------------------------

    unsigned int total_elements = INPUT_C * INPUT_H * INPUT_W;
    size_t total_bytes = total_elements * sizeof(float);

    // --- 分配内存 ---
    float* input_buffer = (float*)malloc(total_bytes);
    float* output_buffer = (float*)malloc(total_bytes);
    int32_t* weight_buffer = (int32_t*)malloc(sizeof(int32_t));

    if (!input_buffer || !output_buffer || !weight_buffer) {
        sp_log(LOG_ERROR_83Y, "内存分配失败!\n");
        return 1;
    }
    
    // 省略文件加载逻辑，专注于节点执行
    sp_log(LOG_INFO_83Y, "正在为测试生成顺序数据...\n");
    for(unsigned int i = 0; i < total_elements; ++i) {
        input_buffer[i] = (float)i;
    }

    // --- 准备模拟的节点数据 ---
    *weight_buffer = AXIS_TO_TEST;

    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = INPUT_C;
    mock_data_nodes[0].height = INPUT_H;
    mock_data_nodes[0].width = INPUT_W;
    mock_data_nodes[0].format = 5;

    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = INPUT_C;
    mock_data_nodes[1].height = INPUT_H;
    mock_data_nodes[1].width = INPUT_W;
    mock_data_nodes[1].format = 5;

    CPU_FLOAT_NODE_DEF softmax_node;
    softmax_node.index = 99;
    softmax_node.num_of_input_nodes = 1;
    unsigned int input_idx = 0;
    softmax_node.input_nodes_idx = &input_idx;
    softmax_node.output_node_idx = 1;
    softmax_node.start_addr = (uintptr_t)weight_buffer;

    // --- 执行待测函数 ---
    int result = exec_cpu_float_softmax_node(&softmax_node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "exec_cpu_float_softmax_node 执行失败，返回码: %d\n", result);
    } else {
        sp_log(LOG_INFO_83Y, "Softmax 测试执行成功!\n");
    }

    // --- 清理 ---
    free(input_buffer);
    free(output_buffer);
    free(weight_buffer);

    return result;
}
/**
 * @brief 测试 Reshape 节点的函数
 * (严格仿照原始 main 函数的 I/O 行为)
 */
int run_reshape_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Reshape Test -----------\n");
    // --- 用户需要配置的参数 ---
    // 输入张量维度
    const unsigned int INPUT_C = 768;
    const unsigned int INPUT_H = 14;
    const unsigned int INPUT_W = 14;
    
    // 目标（输出）张量维度
    const int64_t TARGET_C = 1;
    const int64_t TARGET_H = 768;
    const int64_t TARGET_W = 196;

    // !! 注意：这里的文件名可以根据需要修改为 "c_input.bin" 和 "c_output.bin"
    const char* INPUT_BIN_FILE = "c_input.bin";
    const char* OUTPUT_BIN_FILE = "c_output.bin";
    // ---------------------------------------------------

    // --- 校验 Reshape 的前提条件 ---
    unsigned int input_total_elements = INPUT_C * INPUT_H * INPUT_W;
    unsigned int output_total_elements = TARGET_C * TARGET_H * TARGET_W;

    if (input_total_elements != output_total_elements) {
        sp_log(LOG_ERROR_83Y, "Reshape 维度配置错误：输入总元素数 (%u) != 输出总元素数 (%u)\n", 
               input_total_elements, output_total_elements);
        return 1;
    }
    
    sp_log(LOG_INFO_83Y, "张量将从 (%u, %u, %u) reshape 为 (%lld, %lld, %lld)\n",
           INPUT_C, INPUT_H, INPUT_W, TARGET_C, TARGET_H, TARGET_W);

    size_t total_bytes = input_total_elements * sizeof(float);

    // --- 分配内存 ---
    float* input_buffer = (float*)malloc(total_bytes);
    float* output_buffer = (float*)malloc(total_bytes);
    
    const uint32_t rank = 3;
    size_t param_bytes = sizeof(uint32_t) + rank * sizeof(int64_t);
    char* param_buffer = (char*)malloc(param_bytes);

    if (!input_buffer || !output_buffer || !param_buffer) {
        sp_log(LOG_ERROR_83Y, "内存分配失败!\n");
        free(input_buffer);
        free(output_buffer);
        free(param_buffer);
        return 1;
    }
    
    // --- 从文件加载输入数据 ---
    FILE *fp_in = fopen(INPUT_BIN_FILE, "rb");
    if (!fp_in) {
        sp_log(LOG_ERROR_83Y, "无法打开输入文件: %s\n", INPUT_BIN_FILE);
        free(input_buffer);
        free(output_buffer);
        free(param_buffer);
        return 1;
    }
    fread(input_buffer, sizeof(float), input_total_elements, fp_in);
    fclose(fp_in);
    sp_log(LOG_INFO_83Y, "已从 %s 加载输入数据。\n", INPUT_BIN_FILE);

    // --- 准备模拟的节点数据 ---
    *(uint32_t*)param_buffer = rank;
    int64_t* target_dims = (int64_t*)(param_buffer + sizeof(uint32_t));
    target_dims[0] = TARGET_C;
    target_dims[1] = TARGET_H;
    target_dims[2] = TARGET_W;
    
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = INPUT_C;
    mock_data_nodes[0].height = INPUT_H;
    mock_data_nodes[0].width = INPUT_W;
    mock_data_nodes[0].format = 5;

    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = (unsigned int)TARGET_C;
    mock_data_nodes[1].height = (unsigned int)TARGET_H;
    mock_data_nodes[1].width = (unsigned int)TARGET_W;
    mock_data_nodes[1].format = 5;

    CPU_FLOAT_NODE_DEF reshape_node;
    reshape_node.index = 101;
    reshape_node.num_of_input_nodes = 1;
    unsigned int input_idx = 0;
    reshape_node.input_nodes_idx = &input_idx;
    reshape_node.output_node_idx = 1;
    reshape_node.start_addr = (uintptr_t)param_buffer;

    // --- 执行待测函数 ---
    int result = exec_cpu_float_reshape_node(&reshape_node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "exec_cpu_float_reshape_node 执行失败，返回码: %d\n", result);
        free(input_buffer);
        free(output_buffer);
        free(param_buffer);
        return 1;
    }

    // --- 保存输出结果到文件 ---
    FILE *fp_out = fopen(OUTPUT_BIN_FILE, "wb");
    if (!fp_out) {
        sp_log(LOG_ERROR_83Y, "无法创建输出文件: %s\n", OUTPUT_BIN_FILE);
        free(input_buffer);
        free(output_buffer);
        free(param_buffer);
        return 1;
    }
    fwrite(output_buffer, sizeof(float), output_total_elements, fp_out);
    fclose(fp_out);
    
    sp_log(LOG_INFO_83Y, "测试完成，输出已保存到: %s\n", OUTPUT_BIN_FILE);

    // --- 清理 ---
    free(input_buffer);
    free(output_buffer);
    free(param_buffer);
    
    return 0;
}

/**
 * @brief 测试 Transpose 节点的函数
 * (严格仿照原始 main 函数的 I/O 行为)
 */
int run_transpose_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Transpose Test -----------\n");
    
    // --- 用户需要配置的参数 ---
    // 输入张量维度
    const unsigned int INPUT_C = 12;
    const unsigned int INPUT_H = 197; 
    const unsigned int INPUT_W = 64;
    
    // Transpose permutation: [0, 2, 1, 3] (4D) 或 [0, 2, 1] (3D)
    // 这里以4D为例，假设batch=1，所以实际操作维度是 [C, H, W]
    // permutation [0, 1, 3, 2] 表示 (C, H, W) -> (C, W, H)
    const unsigned int PERM_LEN = 4;
    const unsigned int PERM[4] = {0, 2, 1, 3}; // batch, channel, width, height
    
    // 输出张量维度 (根据transpose操作调整)
    const unsigned int OUTPUT_C = INPUT_H;  // channel不变
    const unsigned int OUTPUT_H = INPUT_C;  // height = 原width 
    const unsigned int OUTPUT_W = INPUT_W;  // width = 原height
    
    const char* INPUT_BIN_FILE = "c_input.bin";
    const char* OUTPUT_BIN_FILE = "c_output.bin";
    // ---------------------------------------------------

    // --- 校验 Transpose 的前提条件 ---
    unsigned int input_total_elements = INPUT_C * INPUT_H * INPUT_W;
    unsigned int output_total_elements = OUTPUT_C * OUTPUT_H * OUTPUT_W;

    if (input_total_elements != output_total_elements) {
        sp_log(LOG_ERROR_83Y, "Transpose 维度配置错误：输入总元素数 (%u) != 输出总元素数 (%u)\n", 
               input_total_elements, output_total_elements);
        return 1;
    }
    
    sp_log(LOG_INFO_83Y, "张量将从 (%u, %u, %u) transpose 为 (%u, %u, %u)\n",
           INPUT_C, INPUT_H, INPUT_W, OUTPUT_C, OUTPUT_H, OUTPUT_W);

    size_t total_input_bytes = input_total_elements * sizeof(float);
    size_t total_output_bytes = output_total_elements * sizeof(float);

    // --- 分配内存 ---
    float* input_buffer = (float*)malloc(total_input_bytes);
    float* output_buffer = (float*)malloc(total_output_bytes);
    
    // 准备permutation参数
    size_t param_bytes = sizeof(unsigned int) + PERM_LEN * sizeof(unsigned int);
    char* param_buffer = (char*)malloc(param_bytes);

    if (!input_buffer || !output_buffer || !param_buffer) {
        sp_log(LOG_ERROR_83Y, "内存分配失败!\n");
        free(input_buffer);
        free(output_buffer);
        free(param_buffer);
        return 1;
    }
    
    // --- 从文件加载输入数据 ---
    FILE *fp_in = fopen(INPUT_BIN_FILE, "rb");
    if (!fp_in) {
        sp_log(LOG_ERROR_83Y, "无法打开输入文件: %s，将使用顺序测试数据\n", INPUT_BIN_FILE);
        // 如果文件不存在，生成测试数据
        for(unsigned int i = 0; i < input_total_elements; ++i) {
            input_buffer[i] = (float)i;
        }
    } else {
        size_t read_elements = fread(input_buffer, sizeof(float), input_total_elements, fp_in);
        fclose(fp_in);
        if (read_elements != input_total_elements) {
            sp_log(LOG_ERROR_83Y, "输入文件读取不完整: 期望 %u 元素，实际读取 %zu 元素\n", 
                   input_total_elements, read_elements);
            free(input_buffer);
            free(output_buffer);
            free(param_buffer);
            return 1;
        }
        sp_log(LOG_INFO_83Y, "已从 %s 加载输入数据。\n", INPUT_BIN_FILE);
    }

    // --- 准备模拟的节点数据 ---
    // 设置permutation参数
    *(unsigned int*)param_buffer = PERM_LEN;
    unsigned int* perm_data = (unsigned int*)(param_buffer + sizeof(unsigned int));
    for (unsigned int i = 0; i < PERM_LEN; i++) {
        perm_data[i] = PERM[i];
    }
    
    // 设置输入数据节点
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = INPUT_C;
    mock_data_nodes[0].height = INPUT_H;
    mock_data_nodes[0].width = INPUT_W;
    mock_data_nodes[0].format = 5;

    // 设置输出数据节点
    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = OUTPUT_C;
    mock_data_nodes[1].height = OUTPUT_H;
    mock_data_nodes[1].width = OUTPUT_W;
    mock_data_nodes[1].format = 5;

    // 设置运算节点
    CPU_FLOAT_NODE_DEF transpose_node;
    transpose_node.index = 102;
    transpose_node.num_of_input_nodes = 1;
    unsigned int input_idx = 0;
    transpose_node.input_nodes_idx = &input_idx;
    transpose_node.output_node_idx = 1;
    transpose_node.start_addr = (uintptr_t)param_buffer;

    // --- 执行待测函数 ---
    int result = exec_cpu_float_transpose_node(&transpose_node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "exec_cpu_float_transpose_node 执行失败，返回码: %d\n", result);
        free(input_buffer);
        free(output_buffer);
        free(param_buffer);
        return 1;
    }

    // --- 保存输出结果到文件 ---
    FILE *fp_out = fopen(OUTPUT_BIN_FILE, "wb");
    if (!fp_out) {
        sp_log(LOG_ERROR_83Y, "无法创建输出文件: %s\n", OUTPUT_BIN_FILE);
        free(input_buffer);
        free(output_buffer);
        free(param_buffer);
        return 1;
    }
    size_t written_elements = fwrite(output_buffer, sizeof(float), output_total_elements, fp_out);
    fclose(fp_out);
    
    if (written_elements != output_total_elements) {
        sp_log(LOG_ERROR_83Y, "输出文件写入不完整: 期望 %u 元素，实际写入 %zu 元素\n", 
               output_total_elements, written_elements);
        free(input_buffer);
        free(output_buffer);
        free(param_buffer);
        return 1;
    }
    
    sp_log(LOG_INFO_83Y, "测试完成，输出已保存到: %s\n", OUTPUT_BIN_FILE);

    // --- 清理内存 ---
    free(input_buffer);
    free(output_buffer);
    free(param_buffer);
    
    return 0;
}

/**
 * @brief 测试 Conv (卷积) 节点的函数
 * (根据提供的 ONNX 模型图配置，并从文件加载真实权重和偏置)
 */
int run_conv_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Conv Test (ViT Patch Embedding) -----------\n");

    // --- 1. 参数配置 (根据ONNX图更新) ---
    // 输入张量维度 (C, H, W)
    const unsigned int INPUT_C = 3;
    const unsigned int INPUT_H = 224;
    const unsigned int INPUT_W = 224;

    // 输出张量通道数
    const unsigned int OUTPUT_C = 768;

    // 卷积参数
    const unsigned int KERNEL_H = 16;
    const unsigned int KERNEL_W = 16;
    const unsigned int STRIDE_H = 16;
    const unsigned int STRIDE_W = 16;
    const unsigned int PAD_T = 0;    // Top padding
    const unsigned int PAD_L = 0;    // Left padding
    const unsigned int PAD_B = 0;    // Bottom padding
    const unsigned int PAD_R = 0;    // Right padding
    const unsigned int GROUP = 1;
    const unsigned int DILATION_H = 1;
    const unsigned int DILATION_W = 1;
    const bool         HAS_BIAS = true; // 图中有 'B' 输入, 所以为 true

    // 文件名
    const char* INPUT_BIN_FILE = "c_input.bin";
    const char* OUTPUT_BIN_FILE = "c_output.bin";
    const char* WEIGHT_BIN_FILE = "conv_weight.bin";
    const char* BIAS_BIN_FILE = "conv_bias.bin";
    // ---------------------------------------------------

    // --- 2. 计算派生值和内存大小 ---
    const unsigned int OUTPUT_H = (INPUT_H + PAD_T + PAD_B - DILATION_H * (KERNEL_H - 1) - 1) / STRIDE_H + 1;
    const unsigned int OUTPUT_W = (INPUT_W + PAD_L + PAD_R - DILATION_W * (KERNEL_W - 1) - 1) / STRIDE_W + 1;
    
    sp_log(LOG_INFO_83Y, "Input: (%u, %u, %u), Calculated Output: (%u, %u, %u)\n", 
           INPUT_C, INPUT_H, INPUT_W, OUTPUT_C, OUTPUT_H, OUTPUT_W);

    if (INPUT_C % GROUP != 0 || OUTPUT_C % GROUP != 0) {
        sp_log(LOG_ERROR_83Y, "Conv 配置错误: INPUT_C (%u) 或 OUTPUT_C (%u) 必须能被 GROUP (%u) 整除。\n", 
               INPUT_C, OUTPUT_C, GROUP);
        return 1;
    }

    unsigned int in_channel_per_group = INPUT_C / GROUP;
    unsigned int weight_count = OUTPUT_C * in_channel_per_group * KERNEL_H * KERNEL_W;
    unsigned int bias_count = HAS_BIAS ? OUTPUT_C : 0;
    
    size_t input_bytes = INPUT_C * INPUT_H * INPUT_W * sizeof(float);
    size_t output_bytes = OUTPUT_C * OUTPUT_H * OUTPUT_W * sizeof(float);
    // 参数区 = 控制参数 + 权重 + has_bias标志 + 偏置
    size_t param_ctrl_bytes = 11 * sizeof(uint32_t); 
    size_t weight_bytes = weight_count * sizeof(float);
    size_t has_bias_bytes = sizeof(uint32_t);
    size_t bias_bytes = bias_count * sizeof(float);
    size_t total_param_bytes = param_ctrl_bytes + weight_bytes + has_bias_bytes + bias_bytes;

    // --- 3. 分配内存 ---
    float* input_buffer = (float*)malloc(input_bytes);
    float* output_buffer = (float*)malloc(output_bytes);
    char* param_buffer = (char*)malloc(total_param_bytes);

    if (!input_buffer || !output_buffer || !param_buffer) {
        sp_log(LOG_ERROR_83Y, "内存分配失败!\n");
        free(input_buffer); free(output_buffer); free(param_buffer);
        return 1;
    }

    // --- 4. 加载所有输入数据 ---
    // 加载输入张量数据
    FILE *fp_in = fopen(INPUT_BIN_FILE, "rb");
    if (!fp_in) {
        sp_log(LOG_INFO_83Y, "无法打开输入文件: %s，将使用全零测试数据\n", INPUT_BIN_FILE);
        for(size_t i = 0; i < input_bytes / sizeof(float); ++i) { input_buffer[i] = 0.0f; }
    } else {
        fread(input_buffer, 1, input_bytes, fp_in);
        fclose(fp_in);
        sp_log(LOG_INFO_83Y, "已从 %s 加载输入数据。\n", INPUT_BIN_FILE);
    }
    
    // --- 5. 构造参数内存块 (param_buffer) ---
    // 这个内存块的布局必须与 exec_cpu_float_conv_node 函数的读取顺序严格匹配
    char* param_ptr = param_buffer;
    
    // 填充控制参数
    *(uint32_t*)param_ptr = DILATION_H; param_ptr += sizeof(uint32_t);
    *(uint32_t*)param_ptr = DILATION_W; param_ptr += sizeof(uint32_t);
    *(uint32_t*)param_ptr = GROUP;      param_ptr += sizeof(uint32_t);
    *(uint32_t*)param_ptr = KERNEL_H;   param_ptr += sizeof(uint32_t);
    *(uint32_t*)param_ptr = KERNEL_W;   param_ptr += sizeof(uint32_t);
    // 注意: exec_cpu_float_conv_node 中对 padding 的读取方式很特殊
    // 它读取 pad_t, 然后读取 pad_l, 之后偏移量跳过3个uint32_t
    // 所以这里我们需要填充 pad_t, pad_l, pad_b, pad_r 来正确地占据空间
    *(uint32_t*)param_ptr = PAD_T;      param_ptr += sizeof(uint32_t);
    *(uint32_t*)param_ptr = PAD_L;      param_ptr += sizeof(uint32_t);
    *(uint32_t*)param_ptr = PAD_B;      param_ptr += sizeof(uint32_t);
    *(uint32_t*)param_ptr = PAD_R;      param_ptr += sizeof(uint32_t);
    *(uint32_t*)param_ptr = STRIDE_H;   param_ptr += sizeof(uint32_t);
    *(uint32_t*)param_ptr = STRIDE_W;   param_ptr += sizeof(uint32_t);
    
    // 从文件加载权重数据
    FILE *fp_w = fopen(WEIGHT_BIN_FILE, "rb");
    if (!fp_w) {
        sp_log(LOG_ERROR_83Y, "无法打开权重文件: %s\n", WEIGHT_BIN_FILE);
        free(input_buffer); free(output_buffer); free(param_buffer); return 1;
    }
    size_t read_w = fread(param_ptr, 1, weight_bytes, fp_w);
    fclose(fp_w);
    if (read_w != weight_bytes) {
        sp_log(LOG_ERROR_83Y, "权重文件读取不完整: 期望 %zu bytes, 实际读取 %zu bytes\n", weight_bytes, read_w);
        free(input_buffer); free(output_buffer); free(param_buffer); return 1;
    }
    sp_log(LOG_INFO_83Y, "已从 %s 加载权重数据 (%zu bytes)\n", WEIGHT_BIN_FILE, read_w);
    param_ptr += weight_bytes;

    // 填充 has_bias 标志并加载偏置数据
    *(uint32_t*)param_ptr = (uint32_t)HAS_BIAS;
    param_ptr += has_bias_bytes;

    if (HAS_BIAS) {
        FILE *fp_b = fopen(BIAS_BIN_FILE, "rb");
        if (!fp_b) {
            sp_log(LOG_ERROR_83Y, "无法打开偏置文件: %s\n", BIAS_BIN_FILE);
            free(input_buffer); free(output_buffer); free(param_buffer); return 1;
        }
        size_t read_b = fread(param_ptr, 1, bias_bytes, fp_b);
        fclose(fp_b);
        if (read_b != bias_bytes) {
            sp_log(LOG_ERROR_83Y, "偏置文件读取不完整: 期望 %zu bytes, 实际读取 %zu bytes\n", bias_bytes, read_b);
            free(input_buffer); free(output_buffer); free(param_buffer); return 1;
        }
        sp_log(LOG_INFO_83Y, "已从 %s 加载偏置数据 (%zu bytes)\n", BIAS_BIN_FILE, read_b);
    }

    // --- 6. 设置模拟节点并执行 ---
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = INPUT_C;
    mock_data_nodes[0].height = INPUT_H;
    mock_data_nodes[0].width = INPUT_W;
    mock_data_nodes[0].format = 5;

    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = OUTPUT_C;
    mock_data_nodes[1].height = OUTPUT_H;
    mock_data_nodes[1].width = OUTPUT_W;
    mock_data_nodes[1].format = 5;

    CPU_FLOAT_NODE_DEF conv_node;
    conv_node.index = 103;
    conv_node.num_of_input_nodes = 1;
    unsigned int input_idx = 0;
    conv_node.input_nodes_idx = &input_idx;
    conv_node.output_node_idx = 1;
    conv_node.start_addr = (uintptr_t)param_buffer;

    int result = exec_cpu_float_conv_node(&conv_node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "exec_cpu_float_conv_node 执行失败，返回码: %d\n", result);
    }

    // --- 7. 保存输出结果 ---
    FILE *fp_out = fopen(OUTPUT_BIN_FILE, "wb");
    if (!fp_out) {
        sp_log(LOG_ERROR_83Y, "无法创建输出文件: %s\n", OUTPUT_BIN_FILE);
        result = 1; // 标记最终状态为失败
    } else {
        fwrite(output_buffer, 1, output_bytes, fp_out);
        fclose(fp_out);
        if (result == 0) {
            sp_log(LOG_INFO_83Y, "测试成功，输出已保存到: %s\n", OUTPUT_BIN_FILE);
        }
    }
    
    // --- 8. 清理内存 ---
    free(input_buffer);
    free(output_buffer);
    free(param_buffer);
    
    return result;
}

// =================================================================
// 放在其他 run_..._test() 函数旁边
// =================================================================

/**
 * @brief 测试 erf 节点的函数
 * (严格仿照原始 main 函数的 I/O 行为)
 */
int run_erf_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Erf Test -----------\n");

    const unsigned int CHANNEL = 1;
    const unsigned int HEIGHT = 197;
    const unsigned int WIDTH  = 3072;

    const char* INPUT_BIN_FILE = "c_input.bin";
    const char* OUTPUT_BIN_FILE = "c_output.bin";

    unsigned int total_elements = CHANNEL * HEIGHT * WIDTH;
    size_t total_bytes = total_elements * sizeof(float);

    float* input_buffer = (float*)malloc(total_bytes);
    float* output_buffer = (float*)malloc(total_bytes);

    if (!input_buffer || !output_buffer) {
        sp_log(LOG_ERROR_83Y, "ERF测试数据内存分配失败！\n");
        free(input_buffer); free(output_buffer);
        return 1;
    }

    FILE* fp_in = fopen(INPUT_BIN_FILE, "rb");
    if (!fp_in) {
        sp_log(LOG_ERROR_83Y, "无法打开输入文件: %s\n", INPUT_BIN_FILE);
        free(input_buffer); free(output_buffer);
        return 1;
    }
    fread(input_buffer, sizeof(float), total_elements, fp_in);
    fclose(fp_in);
    sp_log(LOG_INFO_83Y, "已从 %s 加载输入数据。\n", INPUT_BIN_FILE);

    // ✅ [关键修改点] 设置 index 字段
    mock_data_nodes[0].addr = (uintptr_t)input_buffer;
    mock_data_nodes[0].channel = CHANNEL;
    mock_data_nodes[0].height = HEIGHT;
    mock_data_nodes[0].width = WIDTH;
    mock_data_nodes[0].format = 5;
    mock_data_nodes[0].index = 0;  // 💡 添加这个！

    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = CHANNEL;
    mock_data_nodes[1].height = HEIGHT;
    mock_data_nodes[1].width = WIDTH;
    mock_data_nodes[1].format = 5;
    mock_data_nodes[1].index = 1;  // 💡 添加这个！

    CPU_FLOAT_NODE_DEF erf_node;
    erf_node.index = 105;
    erf_node.num_of_input_nodes = 1;
    unsigned int input_idx = 0;
    erf_node.input_nodes_idx = &input_idx;
    erf_node.output_node_idx = 1;
    erf_node.start_addr = 0;  // ERF 无参数

    int result = exec_cpu_float_erf_node(&erf_node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "exec_cpu_float_erf_node 执行失败，返回码: %d\n", result);
        free(input_buffer); free(output_buffer);
        return 1;
    }

    FILE* fp_out = fopen(OUTPUT_BIN_FILE, "wb");
    if (!fp_out) {
        sp_log(LOG_ERROR_83Y, "无法创建输出文件: %s\n", OUTPUT_BIN_FILE);
        free(input_buffer); free(output_buffer);
        return 1;
    }
    fwrite(output_buffer, sizeof(float), total_elements, fp_out);
    fclose(fp_out);
    sp_log(LOG_INFO_83Y, "ERF 结果已保存到 %s\n", OUTPUT_BIN_FILE);

    free(input_buffer);
    free(output_buffer);
    return 0;
}
/**
 * @brief 测试 Matmul 节点的函数
 * (模拟第二个输入来自 ONNX initializers 的情况)
 */

/**
 * @brief  【新增】测试 Mul 节点的函数
 * (模拟第二个输入来自 ONNX initializers 的情况)
 */
int run_mul_test() {
    sp_log(LOG_INFO_83Y, "\n----------- Running Mul Test -----------\n");

    // --- 1. 参数配置 (根据您的 onnx 模型 `update.onnx` 配置) ---
    // 输入张量 A 的维度 (C, H, W)
    const unsigned int INPUT_A_C = 1;
    const unsigned int INPUT_A_H = 197;
    const unsigned int INPUT_A_W = 768;

    // 输出张量的维度应与广播后的结果一致
    const unsigned int OUTPUT_C = 1;
    const unsigned int OUTPUT_H = 197;
    const unsigned int OUTPUT_W = 768;

    // 文件名
    const char* INPUT_A_BIN_FILE = "c_input.bin";
    const char* CONSTANT_B_BIN_FILE = "mul_b.bin"; // 包含shape和数据的权重文件
    const char* OUTPUT_BIN_FILE = "c_output.bin";
    // ---------------------------------------------------

    // --- 2. 计算内存大小 ---
    size_t input_a_elements = INPUT_A_C * INPUT_A_H * INPUT_A_W;
    size_t output_elements = OUTPUT_C * OUTPUT_H * OUTPUT_W;
    
    size_t input_a_bytes = input_a_elements * sizeof(float);
    size_t output_bytes = output_elements * sizeof(float);

    FILE *fp_b_check = fopen(CONSTANT_B_BIN_FILE, "rb");
    if (!fp_b_check) {
        sp_log(LOG_ERROR_83Y, "无法打开常量文件: %s\n", CONSTANT_B_BIN_FILE);
        return 1;
    }
    fseek(fp_b_check, 0, SEEK_END);
    size_t param_b_bytes = ftell(fp_b_check);
    fclose(fp_b_check);
     if (param_b_bytes == 0) {
        sp_log(LOG_ERROR_83Y, "常量文件 %s 为空.\n", CONSTANT_B_BIN_FILE);
        return 1;
    }

    sp_log(LOG_INFO_83Y, "Input A: (%u, %u, %u), Output: (%u, %u, %u)\n", 
           INPUT_A_C, INPUT_A_H, INPUT_A_W, OUTPUT_C, OUTPUT_H, OUTPUT_W);
    sp_log(LOG_INFO_83Y, "常量 B 的参数大小: %zu bytes\n", param_b_bytes);

    // --- 3. 分配内存 ---
    float* input_a_buffer = (float*)malloc(input_a_bytes);
    float* output_buffer = (float*)malloc(output_bytes);
    char* param_b_buffer = (char*)malloc(param_b_bytes); 

    if (!input_a_buffer || !output_buffer || !param_b_buffer) {
        sp_log(LOG_ERROR_83Y, "内存分配失败!\n");
        free(input_a_buffer); free(output_buffer); free(param_b_buffer);
        return 1;
    }

    // --- 4. 加载所有输入数据 ---
    FILE *fp_in_a = fopen(INPUT_A_BIN_FILE, "rb");
    if (!fp_in_a) {
        sp_log(LOG_ERROR_83Y, "无法打开输入文件: %s\n", INPUT_A_BIN_FILE);
        free(input_a_buffer); free(output_buffer); free(param_b_buffer); return 1;
    }
    fread(input_a_buffer, 1, input_a_bytes, fp_in_a);
    fclose(fp_in_a);
    sp_log(LOG_INFO_83Y, "已从 %s 加载输入数据 A。\n", INPUT_A_BIN_FILE);

    FILE *fp_in_b = fopen(CONSTANT_B_BIN_FILE, "rb");
    fread(param_b_buffer, 1, param_b_bytes, fp_in_b);
    fclose(fp_in_b);
    sp_log(LOG_INFO_83Y, "已从 %s 加载常量数据 B。\n", CONSTANT_B_BIN_FILE);

    // --- 5. 设置模拟节点并执行 ---
    mock_data_nodes[0].addr = (uintptr_t)input_a_buffer;
    mock_data_nodes[0].channel = INPUT_A_C;
    mock_data_nodes[0].height = INPUT_A_H;
    mock_data_nodes[0].width = INPUT_A_W;
    mock_data_nodes[0].format = 5;

    mock_data_nodes[1].addr = (uintptr_t)output_buffer;
    mock_data_nodes[1].channel = OUTPUT_C;
    mock_data_nodes[1].height = OUTPUT_H;
    mock_data_nodes[1].width = OUTPUT_W;
    mock_data_nodes[1].format = 5;

    CPU_FLOAT_NODE_DEF mul_node;
    mul_node.index = 104;
    mul_node.num_of_input_nodes = 1; 
    unsigned int input_idx = 0;
    mul_node.input_nodes_idx = &input_idx;
    mul_node.output_node_idx = 1;
    mul_node.start_addr = (uintptr_t)param_b_buffer; 

    int result = exec_cpu_float_mul_node(&mul_node);
    if (result != 0) {
        sp_log(LOG_ERROR_83Y, "exec_cpu_float_mul_node 执行失败，返回码: %d\n", result);
    }

    // --- 6. 保存输出结果 ---
    FILE *fp_out = fopen(OUTPUT_BIN_FILE, "wb");
    if (!fp_out) {
        sp_log(LOG_ERROR_83Y, "无法创建输出文件: %s\n", OUTPUT_BIN_FILE);
        result = 1; 
    } else {
        fwrite(output_buffer, 1, output_bytes, fp_out);
        fclose(fp_out);
        if (result == 0) {
            sp_log(LOG_INFO_83Y, "测试成功，输出已保存到: %s\n", OUTPUT_BIN_FILE);
        }
    }
    
    // --- 7. 清理内存 ---
    free(input_a_buffer);
    free(output_buffer);
    free(param_b_buffer);
    
    return result;
}


int main() {
    // --- 在此处选择要运行的测试 ---

    int status = 0;
    status = run_reducemean_test();

    if (status == 0) {
        sp_log(LOG_INFO_83Y, "所有测试完成，状态: 成功.\n");
    } else {
        sp_log(LOG_ERROR_83Y, "测试执行中出现错误，状态码: %d\n", status);
    }

    return status;
}
