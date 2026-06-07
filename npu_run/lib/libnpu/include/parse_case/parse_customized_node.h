#ifndef PARSE_CUSTOMIZED_NODE_H
#define PARSE_CUSTOMIZED_NODE_H

#include "bm3883yarab.h"
#include "parse_case/node_definition.h"

CUSTOMIZED_NODE_DEF *alloc_customized_node(unsigned int addr);
CPU_FLOAT_NODE_DEF *alloc_cpu_float_node(unsigned int addr);
void free_customized_node(CUSTOMIZED_NODE_DEF *customizednode);
void free_cpu_float_node(CPU_FLOAT_NODE_DEF *cpufloatnode);

#ifndef EXTERN_PARSE_CUSTOMIZED_NODE
#define EXTERN_PARSE_CUSTOMIZED_NODE extern
#endif

#define CUSTOMIZED_NODE_OPCODE_ID_MIN 10000
#define CUSTOMIZED_NODE_OPCODE_ID_MAX 10099
#define CUSTOMIZED_NODE_OPCODE_NUM (CUSTOMIZED_NODE_OPCODE_ID_MAX - CUSTOMIZED_NODE_OPCODE_ID_MIN + 1)

EXTERN_PARSE_CUSTOMIZED_NODE void *CUSTOMIZED_NODE_PROC_FUNC[CUSTOMIZED_NODE_OPCODE_NUM];
void init_customized_node_proc_func_list();

void customized_node_process_register(unsigned int opcode_id, void *func);
void customized_node_proc_func_unregister(unsigned int opcode_id);

#endif
