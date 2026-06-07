#ifndef ALIGNED_MALLOC_H
#define ALIGNED_MALLOC_H

#include <stdlib.h>

/**
 * @brief Malloc with alignment. The usage is nearly the same with stdlib malloc.
 *
 * @param required_bytes (size_t)
 *  The bytes to allocate.
 *
 * @param alignment (int)
 *  The alignment. e.g. 0x10, 0x100.
 *
 * @return (void *)
 *  A (void *) pointer.
 */
void *aligned_malloc(size_t required_bytes, int alignment);

/**
 * @brief Free the space returned by aligned_malloc().
 *
 * @param p2 (void *)
 *  The pointer returned by aligned_malloc().
 *
 * @return None
 */
void aligned_free(void *p2);

#endif
