#ifndef THREAD_H
#define THREAD_H

/**
 * For multi-thread program, core 0 is the master core and thread,
 *  and the other cores are the slave threads by default.
 * When chip starts, except core 0, all cores will run `idle_thread()`
 *  and get into sleep status.
 * Then, core 0 starts a thread to a core and wakes this core.
 * The waked core will read boot address, start this thread, and run one time,
 *  then get into sleep again.
 */

/**
 * @brief Idle thread. Core 1 to 7 will get into idle (sleep) status after core started/rebooted.
 *
 * @param None
 *
 * @return None
 */
void idle_thread();

/**
 * @brief Core 0 has privilege to allocate thread to other cores.
 *
 * @param core_num (unsigned int)
 *  Core num.
 *
 * @param thread (void*)
 *  Pointer to function.
 *
 * @return None
 */
void core0_allocate_thread(unsigned int core_num, void* thread);

#endif
