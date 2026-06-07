#ifndef SP_PRINTF_H
#define SP_PRINTF_H

#include "sp_printf/printf.h"

/**
 * @brief Easy implementation of standard `printf`.
 *  The usage is the same as `printf`.
 *  This function has already applied a global spin lock for printing `SP_PRINTF_LOCK`,
 *      so the printing processes between multi-cores will work properly.
 */
#define sp_printf printf_

/**
 * @brief Easy implementation of standard `printf`.
 *  The usage is the same as `printf`.
 *  Different from `sp_printf`, this function ignores `SP_PRINTF_LOCK`,
 *      to print properly in interrupt process.
 */
#define sp_printf_force printf_force_

/**
 * @brief Set log printing level. Default is `LOG_WARN_83Y`.
 *
 * @param log_level (unsigned int)
 *  Available:
 *      `LOG_PRINT_83Y`, (Print anyway)
 *      `LOG_FATAL_83Y`,
 *      `LOG_ERROR_83Y`,
 *      `LOG_WARN_83Y`,
 *      `LOG_INFO_83Y`,
 *      `LOG_DEBUG_83Y`,
 *      `LOG_TRACE_83Y`.
 *
 * @return None
 */
#define sp_set_log_level set_log_level_

/**
 * @brief Print the logging message priorer than the set log printing level in `sp_set_print_log_level` with `sp_printf`.
 *
 * @param log_level (unsigned int)
 *
 * @param ...
 *  The same arguments as `sp_printf`.
 *
 * @return None
 */
#define sp_log log_

/**
 * @brief Print the logging message priorer than the set log printing level in `sp_set_print_log_level` with `sp_printf_force`.
 *
 * @param log_level (unsigned int)
 *
 * @param ...
 *  The same arguments as `sp_printf_force`.
 *
 * @return None
 */
#define sp_log_force log_force_

#endif
