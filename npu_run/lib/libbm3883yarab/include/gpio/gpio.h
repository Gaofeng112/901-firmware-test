#ifndef GPIO_H
#define GPIO_H

typedef struct {
    volatile unsigned int piodata;  // 0x00
    volatile unsigned int reserved1;
    volatile unsigned int piodir;
    volatile unsigned int reserved2;

    volatile unsigned int prescale;  // 0x10
    volatile unsigned int pioclken;
    volatile unsigned int pioirq;
    volatile unsigned int reserved3;

    volatile unsigned int way0data0;  // 0x20
    volatile unsigned int way0data1;
    volatile unsigned int way1data0;
    volatile unsigned int way1data1;

    volatile unsigned int way2data0;  // 0x30
    volatile unsigned int way2data1;
    volatile unsigned int way3data0;
    volatile unsigned int way3data1;

    volatile unsigned int pmuxen;  // 0x40
} GPIO_REGS_DEF;

/**
 * @brief Get GPIO regs pointer by gpio group num.
 *
 * @param group_num (unsigned int)
 *
 * @return (GPIO_REGS_DEF *)
 */
GPIO_REGS_DEF *gpio_select(unsigned int group_num);

/**
 * @brief Set GPIO pin multiplexing.
 *
 * @param group_num (unsigned int)
 *  Only available 0, 1, 2.
 *
 * @param num (unsigned int)
 *  Only available 0 ~ 31.
 *
 * @return None
 */
void gpio_pmux(unsigned int group_num, unsigned int num);

/**
 * @brief Set GPIO pin input/output direction.
 *
 * @param group_num (unsigned int)
 *  Only available 0, 1, 2.
 *
 * @param num (unsigned int)
 *  Only available 0 ~ 31.
 *
 * @param direction (unsigned int)
 *  Only available 0 or 1. 0: input, 1: output.
 *
 * @return None
 */
void gpio_direcion_set(unsigned int group_num, unsigned int num, unsigned int direcition);

#endif