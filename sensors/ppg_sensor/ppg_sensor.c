/**
 * @file ppg_sensor.c
 * @author Vaibhav Bansal
 * @brief This file contains the implementation of the PPG sensor data capture API
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "ppg_sensor.h"
#include "ppg_sensor_config.h"

/**
 * @brief API to initialize the PPG sensor configuration
 * 
 * @return esp_err_t ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_PPGSensor_ConfigInit(void)
{
    esp_err_t ret = ESP_OK;
    return ret;
}

/**
 * @brief API to deinitialize the PPG sensor
 * 
 * @return esp_err_t ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_PPGSensor_Deinit(void)
{
    esp_err_t ret = ESP_OK;
    return ret;
}

/**
 * @brief API to get the heart rate data from the PPG sensor
 * 
 * @param hr_data Pointer to store the heart rate data
 * @return esp_err_t ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_GetHR_Data(uint16_t *hr_data)
{
    esp_err_t ret = ESP_OK;
    *hr_data = 75; // Example heart rate data
    return ret;
}

/**
 * @brief API to get the SPO2 data from the PPG sensor
 * 
 * @param spo2_data Pointer to store the SPO2 data
 * @return esp_err_t ESP_OK if successful, otherwise an error code
 */
esp_err_t Sensor_GetSPO2_Data(uint16_t *spo2_data)
{
    esp_err_t ret = ESP_OK;
    *spo2_data = 98; // Example SPO2 data
    return ret;
}