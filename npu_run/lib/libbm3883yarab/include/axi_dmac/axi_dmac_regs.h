#ifndef AXI_DMAC_REGS_H
#define AXI_DMAC_REGS_H

#include "core/addrs.h"

// AXI DMAC Common Regs
typedef struct AXI_DMAC_COMMON_REGS_DEF {
    volatile unsigned int dmac_idreg_l;  // 0x0
    volatile unsigned int dmac_idreg_h;
    volatile unsigned int dmac_compverreg_l;  // 0x8
    volatile unsigned int dmac_compverreg_h;

    volatile unsigned int dmac_cfgreg_l;  // 0x10
    volatile unsigned int dmac_cfgreg_h;
    volatile unsigned int dmac_chenreg_l;  // 0x18
    volatile unsigned int dmac_chenreg_h;

    volatile unsigned int dmac_chsuspreg_l;  // 0x20
    volatile unsigned int dmac_chsuspreg_h;
    volatile unsigned int dmac_chabortreg_l;  // 0x28
    volatile unsigned int dmac_chabortreg_h;

    volatile unsigned int dmac_intstatusreg_l;  // 0x30
    volatile unsigned int dmac_intstatusreg_h;
    volatile unsigned int dmac_cmmn_intclearreg_l;  // 0x38
    volatile unsigned int dmac_cmmn_intclearreg_h;

    volatile unsigned int dmac_cmmn_intstatus_enablereg_l;  // 0x40
    volatile unsigned int dmac_cmmn_intstatus_enablereg_h;
    volatile unsigned int dmac_cmmn_intsignal_enablereg_l;  // 0x48
    volatile unsigned int dmac_cmmn_intsignal_enablereg_h;

    volatile unsigned int dmac_cmmn_intstatusreg_l;  // 0x50
    volatile unsigned int dmac_cmmn_intstatusreg_h;
    volatile unsigned int dmac_resetreg_l;  // 0x58
    volatile unsigned int dmac_resetreg_h;

    volatile unsigned int dmac_lowpower_cfgreg_l;  // 0x60
    volatile unsigned int dmac_lowpower_cfgreg_h;
} AXI_DMAC_COMMON_REGS_DEF;
#define AXI_DMAC_COMMON_REGS ((AXI_DMAC_COMMON_REGS_DEF *)AXI_DMAC_REGS_ADDR)

// AXI DMAC Channel Regs
typedef struct AXI_DMAC_CHANNEL_REGS_DEF {
    volatile unsigned int dmac_chx_sar_l;  // 0x0
    volatile unsigned int dmac_chx_sar_h;
    volatile unsigned int dmac_chx_dar_l;  // 0x8
    volatile unsigned int dmac_chx_dar_h;

    volatile unsigned int dmac_chx_block_ts_l;  // 0x10
    volatile unsigned int dmac_chx_block_ts_h;
    volatile unsigned int dmac_chx_ctl_l;  // 0x18
    volatile unsigned int dmac_chx_ctl_h;

    volatile unsigned int dmac_chx_cfg_l;  // 0x20
    volatile unsigned int dmac_chx_cfg_h;
    volatile unsigned int dmac_chx_llp_l;  // 0x28
    volatile unsigned int dmac_chx_llp_h;

    volatile unsigned int dmac_chx_statusreg_l;  // 0x30
    volatile unsigned int dmac_chx_statusreg_h;
    volatile unsigned int dmac_chx_swhssrcreg_l;  // 0x38
    volatile unsigned int dmac_chx_swhssrcreg_h;

    volatile unsigned int dmac_chx_swhsdstreg_l;  // 0x40
    volatile unsigned int dmac_chx_swhsdstreg_h;
    volatile unsigned int dmac_chx_blk_tfr_resumereqreg_l;  // 0x48
    volatile unsigned int dmac_chx_blk_tfr_resumereqreg_h;

    volatile unsigned int dmac_chx_axi_idreg_l;  // 0x50
    volatile unsigned int dmac_chx_axi_idreg_h;
    volatile unsigned int dmac_chx_axi_qosreg_l;  // 0x58
    volatile unsigned int dmac_chx_axi_qosreg_h;

    volatile unsigned int dmac_chx_sstat_l;  // 0x60
    volatile unsigned int dmac_chx_sstat_h;
    volatile unsigned int dmac_chx_dstat_l;  // 0x68
    volatile unsigned int dmac_chx_dstat_h;

    volatile unsigned int dmac_chx_sstatar_l;  // 0x70
    volatile unsigned int dmac_chx_sstatar_h;
    volatile unsigned int dmac_chx_dstatar_l;  // 0x78
    volatile unsigned int dmac_chx_dstatar_h;

    volatile unsigned int dmac_chx_intstatus_enablereg_l;  // 0x80
    volatile unsigned int dmac_chx_intstatus_enablereg_h;
    volatile unsigned int dmac_chx_intstatus_l;  // 0x88
    volatile unsigned int dmac_chx_intstatus_h;

    volatile unsigned int dmac_chx_intsignal_enablereg_l;  // 0x90
    volatile unsigned int dmac_chx_intsignal_enablereg_h;
    volatile unsigned int dmac_chx_intclearreg_l;  // 0x98
    volatile unsigned int dmac_chx_intclearreg_h;
} AXI_DMAC_CHANNEL_REGS_DEF;
#define AXI_DMAC_CHANNEL_REGS(y) ((AXI_DMAC_CHANNEL_REGS_DEF *)(AXI_DMAC_REGS_ADDR + y * 0x100))  // `y`, channel, must be 1 - 8.

#endif
