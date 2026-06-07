#ifndef DELAY_H
#define DELAY_H

/**
 * @brief Delay with while(n--);
 *
 * @param n (unsigned int)
 *
 * @return None
 */
void delay(unsigned int n);

/**
 * @brief Delay for (n * nop;);
 *
 * @param n (unsigned int)
 *
 * @return None
 */
void delay_nop(unsigned int n);

/**
 * @brief Delay about n milliseconds.
 *
 * @param n (unsigned int)
 *
 * @return None
 */
void delay_ms(unsigned int n);

#endif
