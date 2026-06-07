#ifndef CORE_H
#define CORE_H

/**
 * @brief Returns the number of core where the program is running.
 *
 * @param None
 *
 * @return (unsigned int)
 *  Core num.
 */
unsigned int get_current_core_num();

/**
 * @brief Get core status. Only available for core 1 - 7.
 *  0: Stopped.
 *  1: Running.
 *  2: Sleeping.
 */
unsigned int get_core_status(unsigned int core_num);

#define SHOW_CORE_FREQ_USE_TIMER_NUM 2
#define SHOW_CORE_FREQ_USE_TIMER_INTR_NUM 2

/**
 * @brief Show current core running frequency.
 *
 * @param None
 *
 * @return None
 */
void show_core_frequency();

/**
 * @brief Start core with core number and program start address.
 *
 * @param core_num (unsigned int)
 *  Core number.
 *
 * @param addr (unsigned int)
 *  Program start address.
 *
 * @return None
 */
void start_core(unsigned int core_num, unsigned int addr);

/**
 * @brief Wake a sleep status core.
 *
 * @param core_num (unsigned int)
 *  Core number.
 *
 * @return None
 */
void wake_core(unsigned int core_num);

/**
 * @brief Stop a core.
 *
 * @param core_num (unsigned int)
 *  Core number.
 *
 * @return None
 */
void stop_core(unsigned int core_num);

/**
 * @brief Sleep current core.
 *
 * @param None
 *
 * @return None
 */
void sleep_current_core();

/**
 * @brief Reboot a core (also can start a core) with a program start address.
 *
 * @param core_num (unsigned int)
 *  Core number.
 *
 * @param addr (unsigned int)
 *  Program start address.
 *
 * @return None
 */
void reboot_core(unsigned int core_num, unsigned int addr);

#endif