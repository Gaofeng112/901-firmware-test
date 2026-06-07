#ifndef NPU_COMPARE_GOLDEN_H
#define NPU_COMPARE_GOLDEN_H

#include "parse_case/node_definition.h"

#define ERR_MSG_PRINT_NUM 8

void print_golden_info();
int compare_didma_golden(DIDMA_NODE_DEF *node);
int compare_dodma_golden(DODMA_NODE_DEF *node);

#endif
