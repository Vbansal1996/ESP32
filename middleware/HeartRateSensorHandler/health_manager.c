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

#include "health_manager.h"
#include <esp_err.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "config_handler.h"
#include "ppg_sensor.h"
typedef enum
{
    HR_LOW,
    HR_HIGH,
    SPO2_LOW,
    SPO2_HIGH,
    SENSOR_FAILURE,
}health_config_t;

health_config_t health_config;
uint16_t UserHeartRate = 0, UserSpo2Value = 0;

static void CheckHeartRate(uint16_t heartRate)
{
    if(heartRate <= g_system_config.Min_HR_Threshold)
    {
        health_config |= HR_LOW;
    }
    else
    {
        health_config &= ~HR_LOW;
    }

    if(heartRate >= g_system_config.Max_HR_Threshold)
    {
        health_config |= HR_HIGH;
    }
    else
    {
        health_config &= ~HR_HIGH;
    }
}

static void CheckSpO2Level(uint16_t spo2)
{
    if(spo2 <= g_system_config.Min_SpO2_Threshold)
    {
        health_config |= SPO2_LOW;
    }
    else
    {
        health_config &= ~SPO2_LOW;
    }

    if(spo2 >= g_system_config.Max_SpO2_Threshold)
    {
        health_config |= SPO2_HIGH;
    }
    else
    {
        health_config &= ~SPO2_HIGH;
    }
}

/**
 * @brief API used to start health monitoring services
 * 
 * @param pvParameters : 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StartHealthMonitoringServices(void* pvParameters)
{
    esp_err_t ret = ESP_OK;
    while(true)
    {
        if((Sensor_GetHR_Data(&UserHeartRate) != ESP_OK) || (Sensor_GetSPO2_Data(&UserSpo2Value) != ESP_OK))
        {
            health_config |= SENSOR_FAILURE;
        }
        else
        {
            health_config &= ~SENSOR_FAILURE;
        }

        CheckHeartRate(UserHeartRate);
        CheckSpO2Level(UserSpo2Value);

        vTaskDelay(g_system_config.PPG_Sensor_DataCaptureInterval_MSec/portTICK_PERIOD_MS);
    }
    return ret;
}

/**
 * @brief API used to stop health monitoring services
 * 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StopHealthMonitoringServices(void)
{
    esp_err_t ret = ESP_OK;
    return ret;
}

/**
 * @brief API used to get the current status from Health Moni
 * 
 * @param HeartRate 
 * @param SpO2 
 * @param healthStatus 
 */
void Middleware_GetHealthStatus(uint32_t *HeartRate, uint32_t *SpO2, uint8_t *healthStatus)
{
    *healthStatus = health_config;
    *HeartRate = UserHeartRate;
    *SpO2 = UserSpo2Value;
}
