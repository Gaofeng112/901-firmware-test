#ifndef SYNC_CACHE_H
#define SYNC_CACHE_H

/**
 * @brief Get current cache status.
 *  Only should be:
 *      0x0: Cache off.
 *      0x3: Only ICACHE.
 *      0xc: Only DCACHE.
 *      0xf: ICACHE + DCACHE.
 *
 * @param None
 *
 * @return (unsigned int)
 */
unsigned int get_cache_status();

/**
 * @brief Set current core cache status.
 *  Only should be:
 *      0x0: Cache off.
 *      0x3: Only ICACHE.
 *      0xc: Only DCACHE.
 *      0xf: ICACHE + DCACHE.
 *
 * @param val (unsigned int)
 *
 * @return None
 */
void set_curr_core_cache_status(unsigned int val);

/**
 * @brief For L1 cache synchronization.
 */
#define IS_ICACHE 0
#define IS_DCACHE 1

/**
 * @brief Flush the whole L1 cache.
 *
 * @param None
 *
 * @return None
 */
void sync_l1_cache();

/**
 * @brief Flush the whole L2 cache.
 *  The value in L2 cache will be sync with RAM, and set the field as `invalid` status.
 *  Thus, the next time CPU access the given field will access RAM.
 *  Only affects the cluster where the core belongs.
 *
 * @param None
 *
 * @return None
 */
void sync_l2_cache();

/**
 * @brief Flush the whole L1 and L2 cache.
 *  The value in L2 cache will be sync with RAM, and set the field as `invalid` status.
 *  Thus, the next time CPU access the given field will access RAM.
 *  Only affects the cluster where the core belongs.
 *
 * @param None
 *
 * @return None
 */
void sync_cache();

/**
 * @brief Flush the L1 cache with the given addr and size.
 *
 * @param addr (unsigned int)
 *  Start addr to flush cache.
 *
 * @param size (unsigned int)
 *  Size to flush.
 *
 * @param sync_segment (unsigned int)
 *  The segment will be flushed. Only value 0(IS_ICACHE) and 1(IS_DCACHE) is available.
 *
 * @return None
 */
void sync_l1_specified_cache(unsigned int addr, unsigned int size, unsigned int sync_segment);

/**
 * @brief Only clean L2 cache with the given addr and size.
 *  The value in L2 cache will be sync with RAM, and keep the field in `valid` status.
 *  Thus, the next time CPU access the given field will still access cache.
 *  Only affects the cluster where the core belongs.
 *
 * @param addr (unsigned int)
 *  Start addr to flush cache.
 *
 * @param size (unsigned int)
 *  Size to flush.
 *
 * @return None
 */
void sync_l2_specified_cache_only_clean(unsigned int addr, unsigned int size);

/**
 * @brief Clean and invalid L2 cache with the given addr and size.
 *  The value in L2 cache will be sync with RAM, and set the field as `invalid` status.
 *  Thus, the next time CPU access the given field will access RAM.
 *  Only affects the cluster where the core belongs.
 *
 * @param addr (unsigned int)
 *  Start addr to flush cache.
 *
 * @param size (unsigned int)
 *  Size to flush.
 *
 * @return None
 */
void sync_l2_specified_cache_clean_and_invalid(unsigned int addr, unsigned int size);

/**
 * @brief Flush L1, only clean L2 cache with the given addr and size.
 *  The value in L1 and L2 cache will be sync with RAM, and keep the field in `valid` status.
 *  Thus, the next time CPU access the given field will still access cache.
 *  Only affects the cluster where the core belongs.
 *
 * @param addr (unsigned int)
 *  Start addr to flush cache.
 *
 * @param size (unsigned int)
 *  Size to flush.
 *
 * @param sync_segment (unsigned int)
 *  The segment will be flushed. Only value 0(IS_ICACHE) and 1(IS_DCACHE) is available.
 *
 * @return None
 */
void sync_l1_l2_specified_only_clean(unsigned int addr, unsigned int size, unsigned int sync_segment);

/**
 * @brief Flush L1, clean and invalid L2 cache with the given addr and size.
 *  The value in L1 and L2 cache will be sync with RAM, and set the field as `invalid` status.
 *  Thus, the next time CPU access the given field will access RAM.
 *  Only affects the cluster where the core belongs.
 *
 * @param addr (unsigned int)
 *  Start addr to flush cache.
 *
 * @param size (unsigned int)
 *  Size to flush.
 *
 * @param sync_segment (unsigned int)
 *  The segment will be flushed. Only value 0(IS_ICACHE) and 1(IS_DCACHE) is available.
 *
 * @return None
 */
void sync_l1_l2_specified_clean_and_invalid(unsigned int addr, unsigned int size, unsigned int sync_segment);

#endif
