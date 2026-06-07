#ifndef LWIP_83Y_INIT_H
#define LWIP_83Y_INIT_H

#include "lwip/netif.h"

#ifndef EXTERN_LWIP_INIT_83Y
#define EXTERN_LWIP_INIT_83Y extern
#endif

EXTERN_LWIP_INIT_83Y struct netif netif_mac0_83y;

#define MAC0_DEFAULT_IP_ADDR ("192.168.1.110")
#define MAC0_DEFAULT_NETMASK_ADDR ("255.255.255.0")
#define MAC0_DEFAULT_GATEWAY_ADDR ("192.168.1.1")

#define NETIF_MAC0_83Y_LINK_STATUS_USE_TIMER_NUM 1
#define NETIF_MAC0_83Y_LINK_STATUS_USE_TIMER_INTR_NUM 1
#define NETIF_MAC0_83Y_LINK_STATUS_UPDATE_FREQUENCY 1.0  // 1 second

void lwip_83y_init();
void lwip_83y_free();

/**
 * @brief Set current lwip default netif ip addr.
 *
 * @param ip_addr (const char*)
 *  e.g. "192.168.1.110"
 *
 * @return None
 */
void netif_set_ip_addr(const char *ip_addr);

/**
 * @brief Set current lwip default netif netmask addr.
 *
 * @param netmask_addr (const char*)
 *  e.g. "255.255.255.0"
 *
 * @return None
 */
void netif_set_netmask_addr(const char *netmask_addr);

/**
 * @brief Set current lwip default netif gateway addr.
 *
 * @param gateway_addr (const char*)
 *  e.g. "192.168.1.1"
 *
 * @return None
 */
void netif_set_gateway_addr(const char *gateway_addr);

/**
 * @brief Wait for current lwip default netif is up.
 *
 * @param None
 *
 * @return None
 */
void netif_wait_is_up();

#endif