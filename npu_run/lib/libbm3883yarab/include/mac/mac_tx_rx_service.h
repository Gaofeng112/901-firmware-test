#ifndef MAC_TX_RX_SERVICE_H
#define MAC_TX_RX_SERVICE_H

#include "lwip/arch.h"

unsigned int mac0_get_curr_host_tx_buffer_addr();

/**
 * @brief MAC0 enable sending data.
 *
 * @param tx_data_len(u16_t)
 *  Transmit data length in bytes.
 *
 * @return None
 */
void mac0_send(u16_t tx_data_len);

#define MAC0_INTR_NUM 30
void mac0_isr();

#endif