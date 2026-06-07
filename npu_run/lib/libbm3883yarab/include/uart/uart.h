#ifndef UART_H
#define UART_H

/**
 * @brief Set current UART device.
 *  MUST be used after an initialization of a UART device by `serial_init()`.
 *  `serial_init()` will automatically call this function to set the current UART device,
 *      thus the ONLY using situation is when it is necessary to change the current
 *      UART device to another initialized one.
 *
 * @param uart_num (unsigned int)
 *  Available: 0 - 7. Recommend 0.
 *
 * @return None
 */
void set_curr_uart(unsigned int uart_num);

/**
 * @brief Initialize for UART.
 *  All functions using UART will use this `uart_num`.
 *  This function will automatically call `set_curr_uart()`
 *      to set the current UART by the given `uart_num`.
 *
 * @param uart_num (unsigned int)
 *  Available: 0 - 7. Recommend 0.
 *
 * @param baud_rate (unsigned int)
 *  Available: 115200, 460800, 921600. 460800 is recommended.
 *
 * @return None
 */
void serial_init(unsigned int uart_num, int baud_rate);

/**
 * @brief Put a character with uart.
 *
 * @param c (char)
 *  Character to put.
 *
 * @return None
 */
void serial_putc(char c);

/**
 * @brief Put a string with uart.
 *
 * @param s (const char *)
 *  String to put.
 *
 * @return None
 */
void serial_puts(const char* s);

/**
 * @brief Get a character with uart.
 *
 * @param None
 *
 * @return (char)
 *  The character got.
 */
char serial_getc();

/**
 * @brief Get a string with uart.
 *
 * @param s (char *)
 *  The pointer of string to store.
 *
 * @param size (unsigned int)
 *  The size of string to get.
 *
 * @return (unsigned int)
 *  The size of string actually got.
 */
unsigned int serial_gets(char* s, unsigned int size);

#endif
