#ifndef PARSE_CASE_H
#define PARSE_CASE_H

#include <stdbool.h>

#include "npu_compile_flag.h"
#include "parse_case/node_definition.h"

#define COMPILER_CMD_START_ADDR 0x40000000
#define COMPILER_DRAM_WEIGHT_START_ADDR 0x50000000
#define COMPILER_SWAP_SPACE_START_ADDR 0x70000000
#define COMPILER_SWAP_SPACE_START_ADDR_OLD 0x60000000

typedef struct CONFIG_DEF {
    unsigned int single_layer;

    // for single layer case
    unsigned int in_ch, in_row, in_col;
    unsigned int in_bank;
    unsigned int in_format;
    int in_offset1_x, in_offset1_y;
    int in_offset2_x, in_offset2_y;

    unsigned int out_ch, out_row, out_col;
    unsigned int out_bank;
    unsigned int out_format;
    int out_offset_x, out_offset_y;
    int out_channel_offset;

    // for multilayer case
    unsigned int weight_node_addr, cmd_node_addr;
    unsigned int idata_nodes_num, odata_nodes_num;
    unsigned int *idata_nodes_idx;
    unsigned int *odata_nodes_idx;
} CONFIG_DEF;

typedef struct WEIGHT_TSFR_INFO_DEF {
    unsigned int sar;
    // unsigned int dar;
    unsigned int len;
} WEIGHT_TSFR_INFO_DEF;

typedef struct CMD_TSFR_INFO_DEF {
    unsigned int sar;
    // unsigned int dar;
    unsigned int len;
    // unsigned int cfg;
} CMD_TSFR_INFO_DEF;

typedef struct DATA_TSFR_INFO_DEF {
    unsigned int dram_ar;
    unsigned int sram_ar;
    unsigned int offset;
    unsigned int sram_offset;
    unsigned int ch_pitch_num;
    unsigned int ch_pitch_len;
    unsigned int row_len;
    unsigned int row_pitch_num;
    unsigned int row_pitch_len;
    // unsigned int cfg;
} DATA_TSFR_INFO_DEF;

// NPU CAES STRUCT
typedef struct NPU_CASE_DEF {
    unsigned int net_bin_addr;
    unsigned int swap_space_addr;
    unsigned int golden_bin_addr;

    unsigned int config_size;
    unsigned int opflow_size;
    unsigned int cmd_size;
    unsigned int dram_weight_size;

    unsigned int config_data_addr;
    unsigned int opflow_data_addr;
    unsigned int cmd_data_addr;
    unsigned int dram_weight_data_addr;

    unsigned int swap_space_size;

    CONFIG_DEF *config;
    unsigned int opflow_addr;

    unsigned int cmd_offset;
    unsigned int dram_weight_offset;
    unsigned int swap_space_offset;

    unsigned int cdma_node_num;
    unsigned int wdma_tsfr_num;
    unsigned int didma_node_num;
    unsigned int dodma_node_num;
    unsigned int pdma_node_num;
    unsigned int lutdma_node_num;

    CMD_TSFR_INFO_DEF *cdma_tsfr_info_list;
    WEIGHT_TSFR_INFO_DEF *wdma_tsfr_info_list;
    DATA_TSFR_INFO_DEF *didma_tsfr_info_list;
    DATA_TSFR_INFO_DEF *dodma_tsfr_info_list;
    CMD_TSFR_INFO_DEF *pdma_tsfr_info_list;
    CMD_TSFR_INFO_DEF *lutdma_tsfr_info_list;
    unsigned int data_node_num;
    DATA_NODE_DEF **data_node_list;
} NPU_CASE_DEF;

// EXTERN PARSE CASE GLOBAL VARS
#ifndef EXTERN_PARSE_CASE
#define EXTERN_PARSE_CASE extern
#endif

EXTERN_PARSE_CASE NPU_CASE_DEF *CURR_CASE_P;

// NN case load addr
EXTERN_PARSE_CASE unsigned int NET_BIN_ADDR;
EXTERN_PARSE_CASE unsigned int SWAP_SPACE_ADDR;
EXTERN_PARSE_CASE unsigned int GOLDEN_BIN_ADDR;  // Optional

// size
EXTERN_PARSE_CASE unsigned int CONFIG_SIZE;
EXTERN_PARSE_CASE unsigned int OPFLOW_SIZE;
EXTERN_PARSE_CASE unsigned int CMD_SIZE;
EXTERN_PARSE_CASE unsigned int DRAM_WEIGHT_SIZE;

// case addrs in DMA space, all starts from its size
EXTERN_PARSE_CASE unsigned int CONFIG_DATA_ADDR;
EXTERN_PARSE_CASE unsigned int OPFLOW_DATA_ADDR;
EXTERN_PARSE_CASE unsigned int CMD_DATA_ADDR;
EXTERN_PARSE_CASE unsigned int DRAM_WEIGHT_DATA_ADDR;

// Sum of data node size
EXTERN_PARSE_CASE unsigned int SWAP_SPACE_SIZE;

// Config and Opflow are cached.
EXTERN_PARSE_CASE CONFIG_DEF *CONFIG;
EXTERN_PARSE_CASE unsigned int OPFLOW_ADDR;  // In OS, opflow need to copy from uncached to cached RAM. This is a placeholder in bare environment.

// CMD, WEIGHT, INPUT are operated by offsets in DMA space.
EXTERN_PARSE_CASE unsigned int CMD_OFFSET;
EXTERN_PARSE_CASE unsigned int DRAM_WEIGHT_OFFSET;
EXTERN_PARSE_CASE unsigned int SWAP_SPACE_OFFSET;

// DMA-related node num
EXTERN_PARSE_CASE unsigned int CDMA_NODE_NUM;
EXTERN_PARSE_CASE unsigned int WDMA_TSFR_NUM;
EXTERN_PARSE_CASE unsigned int DIDMA_NODE_NUM;
EXTERN_PARSE_CASE unsigned int DODMA_NODE_NUM;
EXTERN_PARSE_CASE unsigned int PDMA_NODE_NUM;
EXTERN_PARSE_CASE unsigned int LUTDMA_NODE_NUM;

// Nodes
EXTERN_PARSE_CASE CMD_TSFR_INFO_DEF *CDMA_TSFR_INFO_LIST;
EXTERN_PARSE_CASE WEIGHT_TSFR_INFO_DEF *WDMA_TSFR_INFO_LIST;
EXTERN_PARSE_CASE DATA_TSFR_INFO_DEF *DIDMA_TSFR_INFO_LIST;
EXTERN_PARSE_CASE DATA_TSFR_INFO_DEF *DODMA_TSFR_INFO_LIST;
EXTERN_PARSE_CASE CMD_TSFR_INFO_DEF *PDMA_TSFR_INFO_LIST;
EXTERN_PARSE_CASE CMD_TSFR_INFO_DEF *LUTDMA_TSFR_INFO_LIST;
EXTERN_PARSE_CASE unsigned int DATA_NODE_NUM;
EXTERN_PARSE_CASE DATA_NODE_DEF **DATA_NODE_LIST;

NPU_CASE_DEF *load_case(unsigned int net_bin_addr, unsigned int swap_space_addr, unsigned int golden_bin_addr);
void set_curr_case(NPU_CASE_DEF *case_p);
void free_case(NPU_CASE_DEF *case_p);

#endif
