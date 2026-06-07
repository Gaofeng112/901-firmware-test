#ifndef MAC_PHY_H
#define MAC_PHY_H

#ifndef MAC_PHY_INIT_EXTERN
#define MAC_PHY_INIT_EXTERN extern
#endif

// #define MAC0_PHY_88e1111
#define MAC0_PHY_83867

#ifdef MAC0_PHY_88e1111
#define MAC0_PHY_ADDR 0b10010
#endif
#ifdef MAC0_PHY_83867
#define MAC0_PHY_ADDR 0b0
#endif

#define MII_1000Mbps 1000000000
#define MII_100Mbps 100000000
#define MII_10Mbps 10000000

MAC_PHY_INIT_EXTERN unsigned int MAC0_PHY_IS_LINK_UP;
MAC_PHY_INIT_EXTERN unsigned int MAC0_PHY_IS_FULL_DUPLEX;
MAC_PHY_INIT_EXTERN unsigned int MAC0_PHY_SPEED;

/**
 * @brief Init MAC0 PHY global variables.
 *  No hardware initialization.
 *
 * @param None
 *
 * @return None
 */
void mac0_phy_reset();

/**
 * @brief Get MAC0 PHY current link status.
 *
 * @param None
 *
 * @return (unsigned int)
 *  0 or 1. 0 -> link down, 1 -> link up.
 */
unsigned int mac0_phy_get_current_link_status();

/**
 * @brief Update current PHY link status and speed, duplex info.
 *
 * @param link_status (unsigned int)
 *  Current link status got from `mac0_phy_get_current_link_status()`.
 *
 * @return None
 */
void mac0_phy_update_status(unsigned int link_status);

#endif