#ifndef BM3883YARAB_H
#define BM3883YARAB_H

#include "adc/adc.h"
#include "aligned_malloc/aligned_malloc.h"
#include "axi_dmac/axi_dmac_func.h"
#include "axi_dmac/axi_dmac_regs.h"
#include "cache/cache.h"
#include "core/addrs.h"
#include "core/core.h"
#include "core/spin_lock.h"
#include "dbg_tools/print_dwords.h"
#include "dbg_tools/print_regs.h"
#include "gpio/gpio.h"
#include "irq/intr_regs.h"
#include "irq/irq.h"
#include "lwip/bmti_lwip_apps/lwiperf_app.h"
#include "lwip/bmti_lwip_apps/tftp_app.h"
#include "lwip/lwip_83y_init.h"
#include "mac/mac_regs.h"
#include "mmu/mmu.h"
#include "npu/npu_dmac_regs.h"
#include "npu/npu_regs.h"
#include "pvtsensor/pvtsensor.h"
#include "sp_printf/sp_printf.h"
#include "spi/spi.h"
#include "thread/thread.h"
#include "timer/delay.h"
#include "timer/system_clock.h"
#include "timer/timer.h"
#include "uart/uart.h"

#define DEFAULT_UART_DEVICE UART0
#define DEFAULT_UART_BAUD 460800
#define DEFAULT_PRINT_LOG_LEVEL LOG_WARN_83Y

#define START_N_CORE 8

#define ENABLE_SYSTEM_CLOCK 1
#define ENABLE_MMU 1
#define ENABLE_MAC0 1
#define ENABLE_LWIP 1

#endif
