#ifndef NPU_CURR_DN_CHW_VAL_PROC_H
#define NPU_CURR_DN_CHW_VAL_PROC_H

#include "parse_case/node_definition.h"
#include "parse_case/parse_data_node.h"

void set_curr_dn(unsigned int data_node_idx);

unsigned int get_curr_dn_channel();
unsigned int get_curr_dn_height();
unsigned int get_curr_dn_width();

short get_curr_dn_chw_val_short(unsigned int c, unsigned int h, unsigned int w);
char get_curr_dn_chw_val_char(unsigned int c, unsigned int h, unsigned int w);
float get_curr_dn_chw_val_float(unsigned int c, unsigned int h, unsigned int w, short radix);
float get_curr_dn_chw_val_cpu_float(unsigned int c, unsigned int h, unsigned int w);

#if 0
void set_curr_dn_chw_val_short(unsigned int c, unsigned int h, unsigned int w, short val);
void set_curr_dn_chw_val_char(unsigned int c, unsigned int h, unsigned int w, char val);
void set_curr_dn_chw_val_float(unsigned int c, unsigned int h, unsigned int w, short radix, float val);
void set_curr_dn_chw_val_cpu_float(unsigned int c, unsigned int h, unsigned int w, float val);
#endif

#endif
