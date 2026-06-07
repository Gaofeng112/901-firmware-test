#ifndef SPI_H
#define SPI_H

typedef struct {
    volatile unsigned int ctrl;  // 0x00
    volatile unsigned int status;
    volatile unsigned int data;
    volatile unsigned int clk;
    volatile unsigned int length;  // 0x10
    volatile unsigned int cs;
} SPI_REGS_DEF;

/**
 * @brief Get SPI regs pointer by SPI num.
 *
 * @param spi_num (unsigned int)
 *
 * @return (SPI_REGS_DEF *)
 */
SPI_REGS_DEF *spi_select(unsigned int spi_num);

/**
 * @brief Read data from SPI.
 *
 * @param spi_num (unsigned int)
 *
 * @param length (unsigned int)
 *  Data length to be read.
 *
 * @return (unsigned int)
 */
unsigned int spi_read(unsigned int spi_num, unsigned int length);

/**
 * @brief Write data with SPI.
 *
 * @param spi_num (unsigned int)
 *
 * @param length (unsigned int)
 *  Data length to be written.
 *
 * @param data (unsigned int)
 *  Data to be written.
 *
 * @return None
 */
void spi_write(unsigned int spi_num, unsigned int length, unsigned int data);

#endif