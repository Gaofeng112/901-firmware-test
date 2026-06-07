#ifndef NPU_REGS_H
#define NPU_REGS_H

#include "core/addrs.h"

typedef struct NPU_REG_DEF {
    volatile unsigned int conv_mode;
    volatile unsigned int input_row_num;
    volatile unsigned int input_col_num;
    volatile unsigned int input_ch;
    volatile unsigned int output_ch_start;
    volatile unsigned int output_ch_end;
    volatile unsigned int unliner_mode;
    volatile unsigned int pooling_pad;
    volatile unsigned int input_aram_addr_1;
    volatile unsigned int input_aram_addr_2;
    volatile unsigned int output_aram_addr;
    volatile unsigned int input_cut_start;
    volatile unsigned int input_cut_row_num;
    volatile unsigned int input_cut_col_num;
    volatile unsigned int input_pad_1;
    volatile unsigned int input_pad_2;
    volatile unsigned int feature_map_cache_addr;
} NPU_REG_DEF;
#define NPU_REGS ((NPU_REG_DEF *)NPU_REGS_ADDR)

#endif
