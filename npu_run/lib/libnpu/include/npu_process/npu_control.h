#ifndef NPU_CONTROL_H
#define NPU_CONTROL_H

#ifndef EXTERN_NPU_CONTROL
#define EXTERN_NPU_CONTROL extern
#endif

EXTERN_NPU_CONTROL unsigned int CURR_NPU_FREQ;

void npu_power_on_(unsigned int npu_freq);
void npu_power_off_();

void npu_enable();
void npu_disable();
void npu_ctrl_aram();
void npu_unctrl_aram();
void npu_go();

void npu_softreset_all();
void npu_softreset_only_npu();
void npu_softreset_only_npu_dmac();

void npu_hardreset_all(unsigned int freq);

#endif
