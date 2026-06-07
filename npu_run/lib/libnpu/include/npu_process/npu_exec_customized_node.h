#ifndef NPU_EXEC_CUSTOMIZED_NODE_H
#define NPU_EXEC_CUSTOMIZED_NODE_H

#include "parse_case/node_definition.h"

void exec_customized_node_proc_func(CUSTOMIZED_NODE_DEF *node);

void *get_customized_node_param(unsigned int offset);

unsigned int get_customized_node_idn_channel(unsigned int input_node_idx);
unsigned int get_customized_node_idn_height(unsigned int input_node_idx);
unsigned int get_customized_node_idn_width(unsigned int input_node_idx);
short get_customized_node_idn_radix(unsigned int input_node_idx, unsigned int c);
short get_customized_node_idn_chw_val_short(unsigned int input_node_idx, unsigned int c, unsigned int h, unsigned int w);
char get_customized_node_idn_chw_val_char(unsigned int input_node_idx, unsigned int c, unsigned int h, unsigned int w);
float get_customized_node_idn_chw_val_float(unsigned int input_node_idx, unsigned int c, unsigned int h, unsigned int w);

unsigned int get_customized_node_odn_channel();
unsigned int get_customized_node_odn_height();
unsigned int get_customized_node_odn_width();
void set_customized_node_odn_chw_val_short(unsigned int c, unsigned int h, unsigned int w, short val);
void set_customized_node_odn_chw_val_char(unsigned int c, unsigned int h, unsigned int w, char val);
void set_customized_node_odn_chw_val_float(unsigned int c, unsigned int h, unsigned int w, float val);
short get_customized_node_odn_radix(unsigned int c);
short get_customized_node_odn_chw_val_short(unsigned int c, unsigned int h, unsigned int w);
char get_customized_node_odn_chw_val_char(unsigned int c, unsigned int h, unsigned int w);
float get_customized_node_odn_chw_val_float(unsigned int c, unsigned int h, unsigned int w);

#endif
