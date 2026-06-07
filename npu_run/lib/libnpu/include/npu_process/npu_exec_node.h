#ifndef NPU_EXEC_NODE_H
#define NPU_EXEC_NODE_H

#include "parse_case/node_definition.h"

int exec_cdma_node(CDMA_NODE_DEF *node, unsigned int cdma_node_idx);
int exec_wdma_node(WDMA_NODE_DEF *node);
int exec_didma_node(DIDMA_NODE_DEF *node, unsigned int didma_node_idx);
int exec_dodma_node(DODMA_NODE_DEF *node, unsigned int dodma_node_idx);
int exec_pdma_node(PDMA_NODE_DEF *node, unsigned int pdma_node_idx);
int exec_lutdma_node(LUTDMA_NODE_DEF *node, unsigned int lutdma_node_idx);
int exec_l2norm_node(L2NORM_NODE_DEF *node);
int exec_upsample_node(UPSAMPLE_NODE_DEF *node);
int exec_customized_node(CUSTOMIZED_NODE_DEF *node);
int exec_npu_node(NPU_NODE_DEF *node);
int exec_cpu_float_reshape_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_softmax_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_transpose_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_conv_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_mul_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_div_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_add_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_concat_node(CPU_FLOAT_NODE_DEF * node);
int exec_cpu_float_erf_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_matmul_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_pow_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_reducemean_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_sqrt_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_sub_node(CPU_FLOAT_NODE_DEF *node);
int exec_cpu_float_gather_node(CPU_FLOAT_NODE_DEF *node);
#endif
