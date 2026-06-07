#ifndef PARSE_CONCAT_NODE_H
#define PARSE_CONCAT_NODE_H

#include "parse_case/node_definition.h"

CONCAT_NODE_DEF *alloc_concat_node(volatile unsigned int addr);
void free_concat_node(CONCAT_NODE_DEF *concat_node);

#endif
