#ifndef MMU_H
#define MMU_H

/**
 * @brief Init MMU tables. In bare situation, only context 0 is used.
 *
 * @return None
 */
void mmu_init();

/**
 * @brief Enable MMU.
 *  Must be called after `mmu_init();`.
 *
 * @return None
 */
void mmu_enable();

/**
 * @brief Disable MMU.
 */
void mmu_disable();

#endif
