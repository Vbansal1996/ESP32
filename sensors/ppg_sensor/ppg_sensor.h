/**
 * @file ppg_sensor.h
 * @author Vaibhav Bansal
 * @brief This file contails the PPG sensor class definition.
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __PPG_SENSOR_H__
#define __PPG_SENSOR_H__

#include "esp_err.h"
#include <stdint.h>

/**
 * @brief API to initialize the PPG sensor configuration
 * 
 * @return esp_err_t ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_PPGSensor_ConfigInit(void);

/**
 * @brief API to deinitialize the PPG sensor
 * 
 * @return esp_err_t ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_PPGSensor_Deinit(void);

/**
 * @brief API to get the heart rate data from the PPG sensor
 * 
 * @param hr_data Pointer to store the heart rate data
 * @return esp_err_t ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_GetHR_Data(uint16_t *hr_data);

/**
 * @brief API to get the SPO2 data from the PPG sensor
 * 
 * @param spo2_data Pointer to store the SPO2 data
 * @return esp_err_t ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_GetSPO2_Data(uint16_t *spo2_data);

#endif