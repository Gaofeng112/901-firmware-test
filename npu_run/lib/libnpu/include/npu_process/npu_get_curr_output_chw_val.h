#ifndef NPU_GET_CURR_OUTPUT_CHW_VAL_H
#define NPU_GET_CURR_OUTPUT_CHW_VAL_H

void set_curr_output_node(unsigned int output_node_idx);

unsigned int get_curr_output_node_channel();
unsigned int get_curr_output_node_height();
unsigned int get_curr_output_node_width();

short get_curr_output_node_chw_val_short(unsigned int c, unsigned int h, unsigned int w);
char get_curr_output_node_chw_val_char(unsigned int c, unsigned int h, unsigned int w);
float get_curr_output_node_chw_val_float(unsigned int c, unsigned int h, unsigned int w, short radix);
float get_curr_output_node_chw_val_cpu_float(unsigned int c, unsigned int h, unsigned int w);

#endif
