#ifndef NPU_DMAC_REGS_H
#define NPU_DMAC_REGS_H

#include "core/addrs.h"

typedef struct NPU_DMAC_CTRL_REG_DEF {
    volatile unsigned int DMAC_ENREG;
    volatile unsigned int DMAC_GOREG;
    volatile unsigned int DMAC_ABORTREG;
    volatile unsigned int DMAC_PAUSEREG;
} NPU_DMAC_CTRL_REG_DEF;
#define NPU_DMAC_CTRL_REGS ((NPU_DMAC_CTRL_REG_DEF *)NPU_DMAC_CTRL_REGS_ADDR)

typedef struct NPU_DMAC_WEIGHT_CH_REG_DEF {
    volatile unsigned int SAR;
    volatile unsigned int DAR;
    volatile unsigned int LEN;
    volatile unsigned int RSVD_CH0_CFG;
} NPU_DMAC_WEIGHT_CH_REG_DEF;
#define NPU_DMAC_WEIGHT_CH_REGS ((NPU_DMAC_WEIGHT_CH_REG_DEF *)NPU_DMAC_WEIGHT_CH_REGS_ADDR)

typedef struct NPU_DMAC_CMD_CH_REG_DEF {
    volatile unsigned int SAR;
    volatile unsigned int DAR;
    volatile unsigned int LEN;
    volatile unsigned int CFG;
} NPU_DMAC_CMD_CH_REG_DEF;
#define NPU_DMAC_CMD_CH_REGS ((NPU_DMAC_CMD_CH_REG_DEF *)NPU_DMAC_CMD_CH_REGS_ADDR)

typedef struct NPU_DMAC_DATA_CH_REG_DEF {
    volatile unsigned int DRAM_AR;
    volatile unsigned int SRAM_AR;
    volatile unsigned int OFFSET;
    volatile unsigned int SRAM_OFFSET;
    volatile unsigned int CH_PITCH_NUM;
    volatile unsigned int CH_PITCH_LEN;
    volatile unsigned int ROW_LEN;
    volatile unsigned int ROW_PITCH_NUM;
    volatile unsigned int ROW_PITCH_LEN;
    volatile unsigned int CFG;
} NPU_DMAC_DATA_CH_REG_DEF;
#define NPU_DMAC_DATA_CH_REGS ((NPU_DMAC_DATA_CH_REG_DEF *)NPU_DMAC_DATA_CH_REGS_ADDR)

typedef struct NPU_DMAC_INTR_REG_DEF {
    volatile unsigned int MASK;
    volatile unsigned int STATUS;
} NPU_DMAC_INTR_REG_DEF;
#define NPU_DMAC_INTR_REGS ((NPU_DMAC_INTR_REG_DEF *)NPU_DMAC_INTR_REGS_ADDR)

typedef struct NPU_DMAC_STATUS_REG_DEF {
    volatile unsigned int WEIGHT_DRAM_AR;
    volatile unsigned int WEIGHT_FSM;
    volatile unsigned int CMD_DRAM_AR;
    volatile unsigned int CMD_SRAM_AR;
    volatile unsigned int CMD_FSM;
    volatile unsigned int DATA_DRAM_AR;
    volatile unsigned int DATA_SRAM_AR;
    volatile unsigned int DATA_FSM;
} NPU_DMAC_STATUS_REG_DEF;
#define NPU_DMAC_STATUS_REGS ((NPU_DMAC_STATUS_REG_DEF *)NPU_DMAC_STATUS_REGS_ADDR)

#endif
