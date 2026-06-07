#ifndef SYSTEM_CLOCK_H
#define SYSTEM_CLOCK_H

void system_clock_init();
void system_clock_free();

/**
 * @brief Get system current seconds from system power up.
 *
 * @param None
 *
 * @return (unsigned int)
 */
unsigned int get_system_seconds();

/**
 * @brief Get system current milliseconds from system power up.
 *
 * @warning Only available in about 49 days.
 *
 * @param None
 *
 * @return (unsigned int)
 */
unsigned int get_system_ms();

/**
 * @brief Get system current microseconds from system power up.
 *
 * @warning Only available in about 1 hour.
 *
 * @param None
 *
 * @return (unsigned int)
 */
unsigned int get_system_us();

#endif
