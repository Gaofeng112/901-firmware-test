#ifndef PRINT_DWORDS_H
#define PRINT_DWORDS_H

/**
 * @brief Print memory like GRMON and hex-editor.
 *
 * @param addr (unsigned int)
 *  The start address.
 *
 * @param print_dword_num (unsigned int)
 *  The number of DWORDs to print.
 *
 * @return None
 */
void print_dwords(unsigned int addr, unsigned int print_dword_num);

#endif
