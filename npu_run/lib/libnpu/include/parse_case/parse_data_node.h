#ifndef PARSE_DATA_NODE_H
#define PARSE_DATA_NODE_H

#include "parse_case/node_definition.h"
#include "parse_case/parse_case.h"

typedef struct DN_TENSOR_DEF {
    void ***tensor;  // CHW
    short *radix;
} DN_TENSOR_DEF;

DATA_NODE_DEF *get_case_p_data_node(NPU_CASE_DEF *case_p, unsigned int data_node_index);
DATA_NODE_DEF *get_data_node(unsigned int data_node_index);

unsigned int get_data_node_ch_group_num(DATA_NODE_DEF *data_node);
unsigned int get_data_node_real_channel(DATA_NODE_DEF *data_node);
unsigned int get_data_node_width_group_num(DATA_NODE_DEF *data_node);
unsigned int get_data_node_real_width(DATA_NODE_DEF *data_node);

#endif
