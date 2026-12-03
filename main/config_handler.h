/**
 * @file config_handler.h
 * @author Vaibhav Bansal
 * @brief This file contains the declaration of configuration handler functions
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __CONFIG_HANDLER_H__
#define __CONFIG_HANDLER_H__

#include "esp_err.h"

typedef struct SYSTEM_CONFIG
{
    uint32_t PPG_Sensor_DataCaptureInterval_MSec;
    uint32_t Motion_Sensor_DataCaptureInterval_Msec;
    uint8_t Max_HR_Threshold;
    uint8_t Min_HR_Threshold;
    uint8_t Max_SpO2_Threshold;
    uint8_t Min_SpO2_Threshold;
    uint8_t Max_Temperature_Threshold_DegreeC;
    uint8_t Min_Temperature_Threshold_DegreeC;
    uint8_t Batery_Low_Threshold;
    uint8_t Battery_Critical_Threshold;
    uint8_t Battery_Full_Threshold;
    uint16_t Connected_BatterymAh;
}System_Config_t;

/**
 * @brief API to read the system configuration from the config file
 * 
 * @return esp_err_t ESP_OK on success, ESP_FAIL on failure
 */
esp_err_t ConfigHandler_ReadSystemConfig(void);

/**
 * @brief API to write the system configuration to the config file
 * 
 * @return esp_err_t ESP_OK on success, ESP_FAIL on failure
 */
esp_err_t ConfigHandler_WriteSystemConfig(void);

extern System_Config_t g_system_config;

#endif