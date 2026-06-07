#ifndef NPU_EXEC_SINGLE_H
#define NPU_EXEC_SINGLE_H

#define NPU_COMPARE_GOLDEN_MODE_NO_TITLE_PRINT_SINGLE 0
#define NPU_COMPARE_GOLDEN_MODE_EXIT_WHEN_ERR_OCCURS_SINGLE 0

#define ERR_MSG_PRINT_NUM_SINGLE 8

void npu_load_single_case(unsigned int input_num_addr,
                          unsigned int is_lut_exist_addr,
                          unsigned int is_pdma_test_addr,
                          unsigned int compare_didma_res_addr,
                          unsigned int compare_dodma_res_addr,
                          unsigned int npu_single_config_bin_size_addr,
                          unsigned int npu_single_config_bin_addr,
                          unsigned int npu_single_cmd_bin_size_addr,
                          unsigned int npu_single_cmd_bin_addr,
                          unsigned int npu_single_dram_weight_bin_size_addr,
                          unsigned int npu_single_dram_weight_bin_addr,
                          unsigned int npu_single_lut_bin_addr,
                          unsigned int npu_single_dram_data1_bin_addr,
                          unsigned int npu_single_dram_data2_bin_addr,
                          unsigned int npu_single_output_addr,
                          unsigned int npu_single_data1_bin_addr,
                          unsigned int npu_single_data2_bin_addr,
                          unsigned int npu_single_golden_bin_addr);
int exec_single_compare_golden();
void exec_single_tops(unsigned int test_seconds);
void exec_single_power();

void exec_single_chip_check_init();
int exec_single_chip_check();

#endif