#ifndef IRQ_H
#define IRQ_H

#define IRQ_PRINT_VERBOSE 0

/**
 * BMIC interrupt trigger config definition.
 */
#define BMIC_INTR_TRIGGER_LEVEL 0
#define BMIC_INTR_TRIGGER_EDGE 1

/**
 * @brief Init and enable BMIC.
 *
 * @param None
 *
 * @return None
 */
void bmic_enable();

/**
 * @brief Disable BMIC.
 *
 * @param None
 *
 * @return None
 */
void bmic_disable();

/**
 * @brief Enable interrupt by given CPU num and interrupt num.
 *
 * @param cpu_num (unsigned int)
 *  CPU num. Only accept 0 - 7.
 *
 * @param intr_num (unsigned int)
 *  Interrupt num. Only accept 1 - 265.
 *
 * @param func (void *)
 * The function will be registered. The functions shouldn't have any arguments.
 *
 * @return None
 */
void enable_intr(unsigned int cpu_num, unsigned int intr_num, void* func);

/**
 * @brief Disable interrupt by given CPU num and interrupt num.
 *
 * @param cpu_num (unsigned int)
 *  CPU num. Only accept 0 - 7.
 *
 * @param intr_num (unsigned int)
 *  Interrupt num. Only accept 1 - 265.
 *
 * @return None
 */
void disable_intr(unsigned int cpu_num, unsigned int intr_num);

/**
 * @brief Set level 1 interrupt level (priority).
 *  `level 1` has more priority than `level 0`.
 *  This is effective for all CPUs.
 *
 * @param intr_num (unsigned int)
 *  Only accept 1 - 15.
 *
 * @param level (unsigned int)
 *  Only accept 0 or 1.
 *
 * @return None
 */
void set_level1_intr_level(unsigned int intr_num, unsigned int level);

/**
 * @brief Config BMIC interrupt trigger method by given interrupt num and trigger method.
 *
 * @param intr_num (unsigned int)
 *  Interrupt num. Only accept 32 - 265.
 *
 * @param bmic_intr_trigger_method (unsigned int)
 *  BMIC trigger method, level or edge. Only accepts BMIC_INTR_TRIGGER_LEVEL or BMIC_INTR_TRIGGER_EDGE.
 *
 * @return None
 */
void set_bmic_intr_trigger_method(unsigned int intr_num, unsigned int bmic_intr_trigger_method);

#endif
