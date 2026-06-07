#ifndef DMA_FUNC_H
#define DMA_FUNC_H

#include "npu_compile_flag.h"

void npu_dmac_enable();
void npu_dmac_disable();

#define WAIT_NPU_DMAC_CH_TSFR_DONE_TIME_OUT 80000000
int wait_npu_dmac_ch_tsfr_done(unsigned int ch_type);

int cdma_process(unsigned int cdma_node_idx);
int wdma_process();
#if AXI_DMAC_TO_IMPL_WDMA == 1
#ifndef EXTERN_DMA_FUNC
#define EXTERN_DMA_FUNC extern
#endif
EXTERN_DMA_FUNC unsigned int wdma_tsfr_num_counter;
void wdma_process_final();
#endif
int didma_process(unsigned int didma_node_idx);
int dodma_process(unsigned int dodma_node_idx);
int pdma_process(unsigned int pdma_node_idx, unsigned int bitwidth);
int lutdma_process(unsigned int lutdma_node_idx);

#endif
