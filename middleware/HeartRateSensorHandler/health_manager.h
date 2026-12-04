/**
 * @file health_manager.c
 * @author Vaibhav Bansal
 * @brief This file contains the logic for PPG Sensor data analysis
 * @version 0.1
 * @date 2026-12-04
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __HEALTH_MANAGER_H__
#define __HEALTH_MANAGER_H__

#include <stdio.h>
#include <esp_err.h>

/**
 * @brief API used to start health monitoring services
 * 
 * @param pvParameters : 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StartHealthMonitoringServices(void* pvParameters);

/**
 * @brief API used to stop health monitoring services
 * 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StopHealthMonitoringServices(void);

/**
 * @brief API used to get the current status from Health Moni
 * 
 * @param HeartRate 
 * @param SpO2 
 * @param healthStatus 
 */
void Middleware_GetHealthStatus(uint32_t *HeartRate, uint32_t *SpO2, uint8_t *healthStatus);

#endif