#ifndef SPIN_LOCK_H
#define SPIN_LOCK_H

/**
 * @brief Get a lock.
 *
 * @attention The value that the pointer `lock_p` points to should be 1. If the lock got, the value would be changed to 0. This is a atomic operation.
 *
 * @param lock_p (unsigned int*)
 *  The pointer of the lock value. The value should be 1.
 *
 * @return None
 */
void spin_lock(unsigned int* lock_p);

/**
 * @brief Release a lock.
 *
 * @attention The value that the pointer `lock_p` points to should be 0. If the lock released, the value would be changed to 1. This is a atomic operation.
 *
 * @param lock_p (unsigned int*)
 *  The pointer of the lock value. The value should be 0.
 *
 * @return None
 */
void spin_unlock(unsigned int* lock_p);

#endif
