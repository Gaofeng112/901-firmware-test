#ifndef NODE_DEFINITION_H
#define NODE_DEFINITION_H

typedef struct CDMA_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int start_addr;
    unsigned int len;
} CDMA_NODE_DEF;

typedef struct WDMA_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int start_addr;
    unsigned int len;
} WDMA_NODE_DEF;

typedef struct DIDMA_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int input_node_idx;
    unsigned int offset;
    unsigned int row_pitch_len;
    unsigned int row_pitch_num;
    unsigned int row_len;
    unsigned int ch_pitch_len;
    unsigned int ch_pitch_num;
    unsigned int sram_offset;
    unsigned int dmem;
    unsigned int preproc_type;
} DIDMA_NODE_DEF;

typedef struct DODMA_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int output_node_idx;
    unsigned int offset;
    unsigned int row_pitch_len;
    unsigned int row_pitch_num;
    unsigned int row_len;
    unsigned int ch_pitch_len;
    unsigned int ch_pitch_num;
    unsigned int sram_offset;
    unsigned int smem;
} DODMA_NODE_DEF;

typedef struct CONCAT_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int axis;  // 0: channel, 1: row, 2: col
    unsigned int num_of_input_nodes;
    unsigned int *input_nodes_idx;
    unsigned int output_node_idx;
} CONCAT_NODE_DEF;

typedef struct PDMA_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int bitwidth;
    unsigned int start_addr;
    unsigned int len;
} PDMA_NODE_DEF;

typedef struct SHIFT_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int input_nodes_idx;
    unsigned int output_node_idx;
    unsigned int shift_en;
    unsigned int start_addr;
    unsigned int len;
} SHIFT_NODE_DEF;

typedef struct LUTDMA_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int start_addr;
    unsigned int len;
} LUTDMA_NODE_DEF;

typedef struct L2NORM_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int input_node_idx;
    unsigned int output_node_idx;
    unsigned int start_addr;
} L2NORM_NODE_DEF;

typedef struct UPSAMPLE_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int input_node_idx;
    unsigned int output_node_idx;
    unsigned int start_addr;
} UPSAMPLE_NODE_DEF;

typedef struct CUSTOMIZED_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int num_of_input_nodes;
    unsigned int *input_nodes_idx;
    unsigned int output_node_idx;
    unsigned int start_addr;
} CUSTOMIZED_NODE_DEF;

typedef struct NPU_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
} NPU_NODE_DEF;

typedef struct CPU_FLOAT_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int next_node_idx;
    unsigned int opcode_id;
    unsigned int num_of_input_nodes;
    unsigned int *input_nodes_idx;
    unsigned int output_node_idx;
    unsigned int start_addr;
} CPU_FLOAT_NODE_DEF;

typedef struct DATA_NODE_DEF {
    unsigned int index;
    unsigned int node_type;
    unsigned int addr;
    // 0: 16bit, 8col x 4ch
    // 1: 16bit, 1col x 32ch
    // 3: 8bit, 16col x 4ch
    // 4: 8bit, 1col x 64ch
    unsigned int format;
    unsigned int height;  // row
    unsigned int width;   // col
    unsigned int channel;
} DATA_NODE_DEF;

#endif
