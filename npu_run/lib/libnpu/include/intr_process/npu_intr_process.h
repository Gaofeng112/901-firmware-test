#ifndef NPU_INTR_PROCESS_H
#define NPU_INTR_PROCESS_H
#include "npu_compile_flag.h"

// NPU INTR NUM
#define NPU_INTR_USE_CH 1
#define NPU_INTR_NUM_BASE 94
#define NPU_INTR1_NUM (NPU_INTR_NUM_BASE + NPU_INTR_USE_CH)

#if NPU_USE_CORE_INTERRUPT == 1
#define WAIT_NPU_INTR_FLAG_TIMES 80000000
#define WAIT_NPU_INTR_FLAG_TIMES_ABORT (WAIT_NPU_INTR_FLAG_TIMES * 10)
#elif NPU_USE_CORE_INTERRUPT == 0
#define WAIT_NPU_INTR_FLAG_TIMES 8000000
#define WAIT_NPU_INTR_FLAG_TIMES_ABORT (WAIT_NPU_INTR_FLAG_TIMES * 10)
#endif

// EXTERN GLOBAL VARS
#ifndef EXTERN_NPU_INTR
#define EXTERN_NPU_INTR extern
#endif

EXTERN_NPU_INTR volatile unsigned int NPU_INTR_FLAG;

void npu_intr1_handler();
void clear_npu_intr_flag();
int wait_npu_intr_flag();
#if AXI_DMAC_TO_IMPL_WDMA == 1
void axi_dmac_wdma_ch_intr_handler();
#endif

#endif
