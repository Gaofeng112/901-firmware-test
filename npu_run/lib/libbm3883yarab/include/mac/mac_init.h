#ifndef MAC_INIT_H
#define MAC_INIT_H

#include "mac/mac_regs.h"

#ifndef MAC_INIT_EXTERN
#define MAC_INIT_EXTERN extern
#endif

#define MAC0_TX_DESC_SIZE 128
#define MAC0_RX_DESC_SIZE 256
#define MAC0_TX_BUFF_SIZE MAC0_TX_DESC_SIZE
#define MAC0_RX_BUFF_SIZE MAC0_RX_DESC_SIZE
#define MAC0_FRAME_TX_BUFFER_SIZE 2176
#define MAC0_FRAME_RX_BUFFER_SIZE 2176

// MAC0 using Normal descriptor (Disable Advanced TimeStamp & Checksum Offload)
MAC_INIT_EXTERN MAC_TX_DESC_DEF *MAC0_TX_DESC;
MAC_INIT_EXTERN unsigned char **MAC0_TX_BUFF;
MAC_INIT_EXTERN MAC_RX_DESC_DEF *MAC0_RX_DESC;
MAC_INIT_EXTERN unsigned char **MAC0_RX_BUFF;

#define MAC0_ADDR_0 0xd0
#define MAC0_ADDR_1 0xd1
#define MAC0_ADDR_2 0xd2
#define MAC0_ADDR_3 0xd3
#define MAC0_ADDR_4 0xd4
#define MAC0_ADDR_5 0xd5
#define MAC0_ADDR_L ((MAC0_ADDR_0 |         \
                      (MAC0_ADDR_1 << 8) |  \
                      (MAC0_ADDR_2 << 16) | \
                      (MAC0_ADDR_3 << 24)))
#define MAC0_ADDR_H ((MAC0_ADDR_4 | \
                      (MAC0_ADDR_5 << 8)))

/**
 * @brief Init MAC0. Include MAC0 desc, buff, dma, intr init.
 *
 * @param None
 *
 * @return None
 */
void mac0_init();

/**
 * @brief Free MAC0. Disable MAC0 intr.
 *
 * @param None
 *
 * @return None
 */
void mac0_free();

#endif