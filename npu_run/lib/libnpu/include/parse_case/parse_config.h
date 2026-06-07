#ifndef PARSE_CONFIG_H
#define PARSE_CONFIG_H

#include "parse_case/parse_case.h"

CONFIG_DEF* alloc_config(NPU_CASE_DEF* case_p);
void free_config(CONFIG_DEF* config);
void print_config(CONFIG_DEF* config);

#endif
