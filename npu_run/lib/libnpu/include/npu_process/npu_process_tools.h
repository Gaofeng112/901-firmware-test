#ifndef NPU_PROCESS_TOOLS_H
#define NPU_PROCESS_TOOLS_H

short float2short_round(float val);
char float2char_round(float val);
short double2short_round(double val);
char double2char_round(double val);

float get_radix_float(short radix);

unsigned int get_dram_data_offset_format_0(unsigned int real_width, unsigned int c, unsigned int h, unsigned int w);
unsigned int get_dram_data_offset_format_1(unsigned int height, unsigned int width, unsigned int c, unsigned int h, unsigned int w);
unsigned int get_dram_data_offset_format_3(unsigned int real_width, unsigned int c, unsigned int h, unsigned int w);
unsigned int get_dram_data_offset_format_4(unsigned int height, unsigned int width, unsigned int c, unsigned int h, unsigned int w);
unsigned int get_dram_data_offset_format_5(unsigned int height, unsigned int width, unsigned int c, unsigned int h, unsigned int w);
unsigned int get_real_aram_data_offset(unsigned int data_offset, unsigned int format);
unsigned int get_golden_data_offset(unsigned int height, unsigned int width, unsigned int c, unsigned int h, unsigned int w);
short endian_convert_short(short data);  // Reading short data in DRAM needs endian convert(LE to BE).

#endif
