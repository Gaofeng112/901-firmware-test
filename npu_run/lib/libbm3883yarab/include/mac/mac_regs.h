#ifndef MAC_REGS_H
#define MAC_REGS_H

#include "core/addrs.h"

typedef struct MAC_REGS_DEF {
    volatile unsigned int config;        // 0x0
    volatile unsigned int frame_filter;  // 0x4
    volatile unsigned int rsvd0[2];
    volatile unsigned int gmii_addr;  // 0x10
    volatile unsigned int gmii_data;  // 0x14
    volatile unsigned int flow_ctrl;  // 0x18
    volatile unsigned int rsvd1[2];
    volatile unsigned int debug;  // 0x24
    volatile unsigned int rsvd2[2];
    volatile unsigned int lpi_control_and_status;
    volatile unsigned int lpi_timers_control;
    volatile unsigned int intr_status;
    volatile unsigned int intr_mask;
    volatile unsigned int mac_addr0_h;  // 0x40
    volatile unsigned int mac_addr0_l;  // 0x44
    volatile unsigned int mac_addr1_h;  // 0x48
    volatile unsigned int mac_addr1_l;  // 0x4c
    volatile unsigned int rsvd3[28];
    volatile unsigned int an_ctrl;    // 0xc0
    volatile unsigned int an_status;  // 0xc4
    volatile unsigned int rsvd4[5];
    volatile unsigned int watchdog;  // 0xdc
} MAC_REGS_DEF;
#define MAC0_REGS ((MAC_REGS_DEF *)MAC0_REGS_ADDR)
#define MAC1_REGS ((MAC_REGS_DEF *)MAC1_REGS_ADDR)

typedef struct MAC_MMC_REGS_DEF {
    volatile unsigned int mmc_cntrl;         // 0x0
    volatile unsigned int mmc_intr_rx;       // 0x4
    volatile unsigned int mmc_intr_tx;       // 0x8
    volatile unsigned int mmc_intr_mask_rx;  // 0xc
    volatile unsigned int mmc_intr_mask_tx;  // 0x10
    volatile unsigned int rsvd0[59];
    volatile unsigned int mmc_ipc_intr_mask_rx;  // 0x100
    volatile unsigned int rsvd1[1];
    volatile unsigned int mmc_ipc_intr_rx;  // 0x108
    volatile unsigned int rsvd2[61];
} MAC_MMC_REGS_DEF;
#define MAC0_MMC_REGS ((MAC_MMC_REGS_DEF *)MAC0_MMC_REGS_ADDR)
#define MAC1_MMC_REGS ((MAC_MMC_REGS_DEF *)MAC1_MMC_REGS_ADDR)

typedef struct MAC_DMA_REGS_DEF {
    volatile unsigned int bus_mode;                // 0x0
    volatile unsigned int tx_poll_demand;          // 0x4
    volatile unsigned int rx_poll_demand;          // 0x8
    volatile unsigned int rx_desc_list_addr;       // 0xc
    volatile unsigned int tx_desc_list_addr;       // 0x10
    volatile unsigned int status;                  // 0x14
    volatile unsigned int op_mode;                 // 0x18
    volatile unsigned int intr_enable;             // 0x1c
    volatile unsigned int missfrm_ovffrm_cnt;      // 0x20
    volatile unsigned int rx_intr_watchdog_timer;  // 0x24
    volatile unsigned int axi_bus_mode;            // 0x28
    volatile unsigned int axi_status;              // 0x2c
    volatile unsigned int rsvd[6];
    volatile unsigned int curr_host_tx_desc;         // 0x48
    volatile unsigned int curr_host_rx_desc;         // 0x4c
    volatile unsigned int curr_host_tx_buffer_addr;  // 0x50
    volatile unsigned int curr_host_rx_buffer_addr;  // 0x54
} MAC_DMA_REGS_DEF;
#define MAC0_DMA_REGS ((MAC_DMA_REGS_DEF *)MAC0_DMA_REGS_ADDR)
#define MAC1_DMA_REGS ((MAC_DMA_REGS_DEF *)MAC1_DMA_REGS_ADDR)

typedef struct MAC_TX_DESC_DEF {
    volatile unsigned int TDES0;
    volatile unsigned int TDES1;
    volatile unsigned int TDES2;
    volatile unsigned int TDES3;
    volatile unsigned int TDES4;
    volatile unsigned int TDES5;
    volatile unsigned int TDES6;
    volatile unsigned int TDES7;
} MAC_TX_DESC_DEF;

typedef struct MAC_RX_DESC_DEF {
    volatile unsigned int RDES0;
    volatile unsigned int RDES1;
    volatile unsigned int RDES2;
    volatile unsigned int RDES3;
    volatile unsigned int RDES4;
    volatile unsigned int RDES5;
    volatile unsigned int RDES6;
    volatile unsigned int RDES7;
} MAC_RX_DESC_DEF;

#endif