#ifndef ADC_H
#define ADC_H

// #define BOARD_SMALL_V4
// #define BOARD_NPU_V1
#define BOARD_NPU_V2

/**
 * @brief Init ADC with SPI.
 *
 * @param spi_num (unsigned int)
 *
 * @return None
 */
void adc_init(unsigned int spi_num);

/**
 * @brief Show current and power by SPI-ADC.
 *
 * @param None
 *
 * @return None
 */
void adc_show_curret_and_power();

#endif