#ifndef TIMER_H
#define TIMER_H

#define TIMER_FREQ 16000000

/**
 * @brief Config a timer with no trigger.
 *
 * @param timer_num (unsigned int). Only accepts 1 - 8.
 *
 * @return None
 */
void timer_no_trigger_config(unsigned int timer_num);

/**
 * @brief Config a timer with trigger.
 *  This will enable timer interrupt and will generate a interrupt when the trigger seconds reached.
 *
 * @param timer_num (unsigned int). Only accepts 1 - 8.
 *
 * @param trigger_seconds (double)
 *
 * @return None
 */
void timer_trigger_config(unsigned int timer_num, double trigger_seconds);

/**
 * @brief Enable timer.
 *
 * @param timer_num (unsigned int). Only accepts 1 - 8.
 *
 * @return None
 */
void enable_timer(unsigned int timer_num);

/**
 * @brief Disable timer.
 *
 * @param timer_num (unsigned int). Only accepts 1 - 8.
 *
 * @return None
 */
void disable_timer(unsigned int timer_num);

/**
 * @brief Get timer current value
 *
 * @param timer_num (unsigned int). Only accepts 1 - 8.
 *
 * @return (unsigned int)
 *  Timer value
 */
unsigned int get_timer_currentvalue(unsigned int timer_num);

/**
 * @brief Clear timer interrupt status.
 *  When the trigger reached and get into timer isr, should call this function to start a new timer counting.
 *
 * @param timer_num (unsigned int). Only accepts 1 - 8.
 *
 * @return None
 */
void clear_timer_intr_status(unsigned int timer_num);

#endif
