#ifndef NPU_H
#define NPU_H

#include "npu_compile_flag.h"

/* ******************** NPU POWER CONTROL ******************** */

#include "npu_process/npu_control.h"

/**
 * @brief NPU power on with `npu_freq` frequency.
 *
 * @param npu_freq (unsigned int)
 *  NPU frequency to be set. Max 600MHz, Min 20MHz.
 *
 * @return None
 */
#define npu_power_on npu_power_on_

/**
 * @brief NPU power off.
 *
 * @param None
 *
 * @return None
 */
#define npu_power_off npu_power_off_

/* ******************** NPU DEVICE INITIALIZE ******************** */

#include "npu_process/npu_init.h"

/**
 * @brief Initialize for NPU. Must execute first.
 *
 * @param None
 *
 * @return None
 */
#define npu_init npu_init_

/**
 * @brief Free resources handled by NPU. Must execute finally.
 *
 * @param None
 *
 * @return None
 */
#define npu_free npu_free_

/* ******************** NPU CASE LOAD, SET, AND FREE ******************** */

#include "parse_case/parse_case.h"

/**
 * @brief Load a case with RAM address of net.bin, swap_space, and golden_xxx.bin.
 *
 * @param net_bin_addr (unsigned int)
 *  Address where net.bin is loaded in RAM.
 *
 * @param swap_space_addr (unsigned int)
 *  The start address of the space in DRAM for data swapping between NPU and DRAM.
 *      The input.bin (or the data after preprocessing) should be loaded at here.
 *      A mount of space will be used while NPU processing.
 *      Please be aware of the space assignment.
 *
 * @param golden_bin_addr (unsigned int)
 *  The address where golden_xxx.bin of the case is loaded in RAM.
 *  This is optional. Only set when do compare golden.
 *
 * @return (NPU_CASE_DEF *)
 *  If load case OK, return a pointer of NPU_CASE_DEF.
 *  Else, return NULL.
 */
#define npu_load_case load_case

/**
 * @brief Set the case to be executed (current case) with given case pointer.
 * @attention This function is essential for running a case.
 *
 * @param case_p (NPU_CASE_DEF *)
 *  The pointer of the case.
 *
 * @return None
 */
#define npu_set_curr_case set_curr_case

/**
 * @brief Free a case with given case pointer.
 *
 * @param case_p (NPU_CASE_DEF *)
 *  The pointer of the case.
 *
 * @return None
 */
#define npu_free_case free_case

/* ******************** NPU CASE PROCESSING ******************** */

#if NPU_COMPARE_GOLDEN_MODE == 0 && NPU_FPS_TEST_MODE == 0 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 0
/**
 * @brief Execute current case one time.
 *
 * @param None
 *
 * @return (int)
 *  If execute OK, return 0; FAIL, return 1.
 */
int npu_execute_case_one_time();
#endif

/* ******************** NPU RESULT RETRIEVING ******************** */

#include "npu_process/npu_get_curr_output_chw_val.h"

/**
 * @brief Set current output node which to be processed.
 *  MUST CALL THIS FUNCTION before accessing the value of the output node.
 *
 * @param output_node_idx (unsigned int)
 *  [0, n - 1], which n is the number of the output nodes of the case.
 *
 * @return None
 */
#define npu_set_curr_output_node set_curr_output_node

/**
 * @brief Get current output data node channel num.
 *
 * @param None
 *
 * @return (unsigned int)
 *  Current output data node channel num.
 */
#define npu_get_curr_output_node_channel get_curr_output_node_channel

/**
 * @brief Get current output data node height num.
 *
 * @param None
 *
 * @return (unsigned int)
 *  Current output data node height num.
 */
#define npu_get_curr_output_node_height get_curr_output_node_height

/**
 * @brief Get current output data node width num.
 *
 * @param None
 *
 * @return (unsigned int)
 *  Current output data node width num.
 */
#define npu_get_curr_output_node_width get_curr_output_node_width

/**
 * @brief Get a short type value from the output data node with given channel, height, width.
 *  The value is not applied with radix.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @return (short)
 *  A short type value at output_node[c][h][w].
 */
#define npu_get_curr_output_node_chw_val_short get_curr_output_node_chw_val_short

/**
 * @brief Get a char type value from the output node by given channel, height, width.
 *  The value is not applied with radix.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @return (char)
 *  A char type value.
 */
#define npu_get_curr_output_node_chw_val_char get_curr_output_node_chw_val_char

/**
 * @brief Get a float type value from the output node by given channel, height, width, and radix.
 *  The radix value can be confirmed in `io_node_info.json`.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @param radix (short)
 *  The radix of the channel of output node.
 *
 * @return (float)
 *  A float type value at output_node[c][h][w].
 */
#define npu_get_curr_output_node_chw_val_float get_curr_output_node_chw_val_float

/**
 * @brief Get a float type value from the output node by given channel, height, width.
 *  The value is fp32 from a CPU FLOAT node.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @return (float)
 *  A float type value.
 */
#define npu_get_curr_output_node_chw_val_cpu_float get_curr_output_node_chw_val_cpu_float

/* ******************** CUSTOMIZED NODE PROGRAMING ******************** */

#include "parse_case/parse_customized_node.h"

/**
 * @brief Register a function for a costomized NPU node with given opcode_id.
 *
 * @param opcode_id (unsigned int)
 *  The opcode_id in the opflow. Should be in [10000, 10099].
 *
 * @param func (void *)
 *  The pointer to the customized function.
 *
 * @return None
 */
#define npu_customized_node_process_register customized_node_process_register

/**
 * @brief Unregister the customized function with given opcode_id.
 *
 * @param opcode_id (unsigned int)
 *  The opcode_id in the opflow. Should be in [10000, 10099].
 *
 * @return None
 */
#define npu_customized_node_proc_func_unregister customized_node_proc_func_unregister

#include "npu_process/npu_exec_customized_node.h"

/**
 * @brief Get parameters in a customized node (if there exists).
 *  e.g. For cumsum(), there may have parameters like `exclusive`, `reverse`, `axis`.
 *
 * @param offset (unsigned int)
 *  Confirmed by the type of the parameters.
 *      e.g. If the first parameter is a `unsigned long long` type, when get the next parameter, the offset should be `sizeof(unsigned long long)`.
 *
 * @return (void *)
 *  A void pointer to the parameter. Please check ONNX file to confirm which type you should convert.
 */
#define npu_get_customized_node_param get_customized_node_param

/**
 * @brief Get input data node channel num.
 *
 * @param input_node_idx (unsigned int)
 *  The input_node_idx is confirmed by compiler, and only [0, (num_of_input_data_nodes - 1)] is acceptable.
 *
 * @return (unsigned int)
 *  Input data node channel num.
 */
#define npu_get_customized_node_idn_channel get_customized_node_idn_channel

/**
 * @brief Get input data node height num.
 *
 * @param input_node_idx (unsigned int)
 *  The input_node_idx is confirmed by compiler, and only [0, (num_of_input_data_nodes - 1)] is acceptable.
 *
 * @return (unsigned int)
 *  Input data node height num.
 */
#define npu_get_customized_node_idn_height get_customized_node_idn_height

/**
 * @brief Get input data node width num.
 *
 * @param input_node_idx (unsigned int)
 *  The input_node_idx is confirmed by compiler, and only [0, (num_of_input_data_nodes - 1)] is acceptable.
 *
 * @return (unsigned int)
 *  Input data node width num.
 */
#define npu_get_customized_node_idn_width get_customized_node_idn_width

/**
 * @brief Get input data node radix by channel.
 *
 * @param input_node_idx (unsigned int)
 *  The input_node_idx is confirmed by compiler, and only [0, (num_of_input_data_nodes - 1)] is acceptable.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @return (short)
 *  A short type radix value.
 */
#define npu_get_customized_node_idn_radix get_customized_node_idn_radix

/**
 * @brief Get a short type value from a input data node with given channel, height, width.
 *  The value is not applied with radix.
 *
 * @param input_node_idx (unsigned int)
 *  The input_node_idx is confirmed by compiler, and only [0, (num_of_input_data_nodes - 1)] is acceptable.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @return (short)
 *  A short type value.
 */
#define npu_get_customized_node_idn_chw_val_short get_customized_node_idn_chw_val_short

/**
 * @brief Get a char type value from a input data node with given channel, height, width.
 *  The value is not applied with radix.
 *
 * @param input_node_idx (unsigned int)
 *  The input_node_idx is confirmed by compiler, and only [0, (num_of_input_data_nodes - 1)] is acceptable.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @return (char)
 *  A char type value.
 */
#define npu_get_customized_node_idn_chw_val_char get_customized_node_idn_chw_val_char

/**
 * @brief Get a float type value from a input data node with given channel, height, width.
 *  The value is applied with radix.
 *
 * @param input_node_idx (unsigned int)
 *  The input_node_idx is confirmed by compiler, and only [0, (num_of_input_data_nodes - 1)] is acceptable.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @return (float)
 *  A float type value.
 */
#define npu_get_customized_node_idn_chw_val_float get_customized_node_idn_chw_val_float

/**
 * @brief Get output data node channel num.
 *
 * @param None
 *
 * @return (unsigned int)
 *  Output data node channel num.
 */
#define npu_get_customized_node_odn_channel get_customized_node_odn_channel

/**
 * @brief Get output data node height num.
 *
 * @param None
 *
 * @return (unsigned int)
 *  Output data node height num.
 */
#define npu_get_customized_node_odn_height get_customized_node_odn_height

/**
 * @brief Get output data node width num.
 *
 * @param None
 *
 * @return (unsigned int)
 *  Output data node width num.
 */
#define npu_get_customized_node_odn_width get_customized_node_odn_width

/**
 * @brief Set a short type value to the output data node with given channel, height, width.
 *  If the customized operation doesn't deal with radix(e.g. traspose operation),
 *      the value got from npu_get_odn_chw_val_short() can be written with npu_set_odn_chw_val_short() directly.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @param val (short)
 *  The value will be set.
 *
 * @return None
 */
#define npu_set_customized_node_odn_chw_val_short set_customized_node_odn_chw_val_short

/**
 * @brief Set a char type value to the output data node with given channel, height, width.
 *  If the customized operation doesn't deal with radix(e.g. traspose operation),
 *      the value got from npu_get_odn_chw_val_char() can be written with npu_set_odn_chw_val_char() directly.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @param val (char)
 *  The value will be set.
 *
 * @return None
 */
#define npu_set_customized_node_odn_chw_val_char set_customized_node_odn_chw_val_char

/**
 * @brief Set a float type value to the output data node with given channel, height, width.
 *  This operation will automatically apply with output data node radix to set the short type value to the output data node.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @param val (short)
 *  The value will be set.
 *
 * @return None
 */
#define npu_set_customized_node_odn_chw_val_float set_customized_node_odn_chw_val_float

/**
 * @brief Get output data node radix by channel.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @return (short)
 *  A short type radix value.
 */
#define npu_get_customized_node_odn_radix get_customized_node_odn_radix

/**
 * @brief Get a short type value from a output data node with given channel, height, width.
 *  The value is not applied with radix.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @return (short)
 *  A short type value.
 */
#define npu_get_customized_node_odn_chw_val_short get_customized_node_odn_chw_val_short

/**
 * @brief Get a char type value from a output data node with given channel, height, width.
 *  The value is not applied with radix.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @return (char)
 *  A char type value.
 */
#define npu_get_customized_node_odn_chw_val_char get_customized_node_odn_chw_val_char

/**
 * @brief Get a float type value from the output data node with given channel, height, width.
 *  The value is applied with radix.
 *
 * @param c (unsigned int)
 *  Channel.
 *
 * @param h (unsigned int)
 *  Height.
 *
 * @param w (unsigned int)
 *  Width.
 *
 * @return (float)
 *  A float type value.
 */
#define npu_get_customized_node_odn_chw_val_float get_customized_node_odn_chw_val_float

/* ******************** NPU EVALUATION AND DEBUG ******************** */

#if NPU_COMPARE_GOLDEN_MODE == 1 && NPU_FPS_TEST_MODE == 0 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 0
/**
 * @brief Start comparing data with golden_xxx.bin.
 *
 * @param None
 *
 * @return None
 *  If execute OK, return 0; FAIL, return 1.
 */
int npu_execute_case_compare_golden();
#endif

#if NPU_PRINT_VERBOSE == 0 && NPU_COMPARE_GOLDEN_MODE == 0 && NPU_FPS_TEST_MODE == 1 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 0
/**
 * @brief Start case FPS testing.
 *
 * @param test_seconds (unsigned int)
 *  Duration of the FPS testing.
 *
 * @return (double)
 *  Average FPS.
 */
double npu_execute_case_fps_test(unsigned int test_seconds);
#endif

#if NPU_COMPARE_GOLDEN_MODE == 0 && NPU_FPS_TEST_MODE == 0 && NPU_NODE_EXEC_TIME_ANALYZE_MODE == 1
/**
 * @brief Start node execute time analyze.
 *
 * @param None
 *
 * @return None
 *  If execute OK, return 0; FAIL, return 1.
 */
int npu_execute_case_node_exec_time_analyze();
#endif

#include "parse_case/print_case_params.h"

/**
 * @brief Print case parameters by given case pointer.
 *
 * @param case_p (NPU_CASE_DEF *)
 *  The pointer of the case.
 *
 * @return None
 */
#define npu_print_case_params print_case_params

#include "parse_case/print_output_data_node_info.h"

/**
 * @brief Print output data node info in raw by given case pointer.
 *
 * @param case_p (NPU_CASE_DEF *)
 *  The pointer of the case.
 *
 * @return None
 */
#define npu_print_output_data_node_info print_output_data_node_info

/* ******************** NPU PROPERTIES ******************** */

#include "npu_process/print_npu_hardware_properties.h"

/**
 * @brief Print NPU hardware properties.
 *
 * @attention Please call this function after `npu_power_on(npu_freq)`.
 *
 * @param None
 *
 * @return None
 */
#define npu_print_npu_hardware_properties print_npu_hardware_properties

#endif
