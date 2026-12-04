/**
 * @file battery_manager.h
 * @author Vaibhav Bansal
 * @brief This file contains the logic for Battery Management System
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __BATTERY_MANAGER_H__
#define __BATTERY_MANAGER_H__

#include <esp_err.h>

/**
 * @brief API to start BMS Service
 * 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StartBatteryManagementService(void *pvParameters);

/**
 * @brief API to stop BMS Service
 * 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StopBatteryManagementService(void);

/**
 * @brief API to get the battery status from Battery Manager
 * 
 * @param BatteryVolt_mv : Calculated Battery Voltage in Milli Volt
 * @param BatteryPer : Calculated Battery Percentage
 * @param BatteryStatus : Current Battery Status
 */
void Middleware_GetBatteryStatus(float *BatteryVolt_mv, float *BatteryPer, uint8_t *BatteryStatus);

#endif
