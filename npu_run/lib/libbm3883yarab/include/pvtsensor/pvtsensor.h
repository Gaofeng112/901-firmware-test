#ifndef PVTSENSOR_H
#define PVTSENSOR_H

/**
 * @brief Set PVTSENSOR into normal mode.
 *
 * @return None
 */
void pvtsensor_normal_mode_init();

/**
 * @brief Show core temperature by PVTSENSOR.
 *
 * @attention Must be called after `pvtsensor_normal_mode_init()`.
 *
 * @return None
 */
void pvtsensor_show_temperature();

/**
 * @brief Temperature calibration process for temperature sensor in PVTSENSOR.
 *
 * @param env_temperature (double)
 *  Environment temperature.
 *
 * @return None
 */
void pvtsensor_temperature_calibration(double env_temperature);

#endif
