#ifndef PRINT_NODE_INFO_H
#define PRINT_NODE_INFO_H

#include "parse_case/node_definition.h"

void print_cdma_node(CDMA_NODE_DEF *node);
void print_wdma_node(WDMA_NODE_DEF *node);
void print_didma_node(DIDMA_NODE_DEF *node);
void print_dodma_node(DODMA_NODE_DEF *node);
void print_concat_node(CONCAT_NODE_DEF *node);
void print_pdma_node(PDMA_NODE_DEF *node);
void print_shift_node(SHIFT_NODE_DEF *node);
void print_lutdma_node(LUTDMA_NODE_DEF *node);
void print_l2norm_node(L2NORM_NODE_DEF *node);
void print_upsample_node(UPSAMPLE_NODE_DEF *node);
void print_customized_node(CUSTOMIZED_NODE_DEF *node);
void print_npu_node(NPU_NODE_DEF *node);
void print_data_node(DATA_NODE_DEF *node);
void print_cpu_float_node(CPU_FLOAT_NODE_DEF *node);

#endif
