/**
 * @file motion_sensor.h
 * @author Vaibhav Bansal
 * @brief API to manage the motion sensor data capture
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __MOTION_SENSOR_H__
#define __MOTION_SENSOR_H__

#include <esp_err.h>
#include <stdint.h>

/** @brief Initialize the motion sensor configuration
 *  @return ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_MotionSenor_ConfigInit(void);

/** @brief Deinitialize the motion sensor
 *  @return ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_MotionSenor_Deinit(void);

/** @brief Calibrate the motion sensor
 *  @return ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_CalibrationMotionSensor(void);

/** @brief Set the accelerometer offset
 *  @param x_offset X-axis offset
 *  @param y_offset Y-axis offset
 *  @param z_offset Z-axis offset
 *  @return ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_setAccelerometerOffset(int16_t x_offset, int16_t y_offset, int16_t z_offset);

/** @brief Set the gyroscope offset
 *  @param x_offset X-axis offset
 *  @param y_offset Y-axis offset
 *  @param z_offset Z-axis offset
 *  @return ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_setGyroscopeOffset(int16_t x_offset, int16_t y_offset, int16_t z_offset);

/** @brief Get the accelerometer data
 *  @param x_accel Pointer to store X-axis acceleration data
 *  @param y_accel Pointer to store Y-axis acceleration data
 *  @param z_accel Pointer to store Z-axis acceleration data
 *  @return ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_GetAccelerometerData(int16_t *x_accel, int16_t *y_accel, int16_t *z_accel);

/** @brief Get the gyroscope data
 *  @param x_gyro Pointer to store X-axis gyroscope data
 *  @param y_gyro Pointer to store Y-axis gyroscope data
 *  @param z_gyro Pointer to store Z-axis gyroscope data
 *  @return ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_GetGyroscopeData(int16_t *x_gyro, int16_t *y_gyro, int16_t *z_gyro);

#endif