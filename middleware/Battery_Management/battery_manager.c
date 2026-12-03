/**
 * @file battery_manager.c
 * @author Vaibhav Bansal
 * @brief This file contains the logic for Battery Management
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "battery_manager.h"
#include "config_handler.h"
#include "adc.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "system_common.h"
#include "driver/gpio.h"
#include "freertos/queue.h"

#define CHARGING_INDICATION_PIN     GPIO_NUM_4
#define GPIO_PIN_SELECT             (1ULL << CHARGING_INDICATION_PIN)

typedef enum 
{
    BATTERY_FULL,
    BATTERY_LOW,
    BATTERY_CRITICAL,
    BATTERY_CHARGING,
    BATTERY_DISCHARGING
} Battery_mode_t;

Battery_mode_t battery_mode;
float batteryLevel_mv = 0;
float batteryPercentage = 0;


static void Battery_Manager_UpdateBatteryStatus(float percentage)
{
    if(percentage <= g_system_config.Batery_Low_Threshold && percentage > g_system_config.Battery_Critical_Threshold)
    {
        battery_mode |= BATTERY_LOW;
    }
    else
    {
        battery_mode &= ~BATTERY_LOW;
    }

    if(percentage <= g_system_config.Battery_Critical_Threshold)
    {
        battery_mode |= BATTERY_CRITICAL;
    }
    else
    {
        battery_mode &= ~BATTERY_CRITICAL;
    }

    if(percentage >= g_system_config.Battery_Full_Threshold)
    {
        battery_mode |= BATTERY_FULL;
    }
    else
    {
        battery_mode &= ~BATTERY_FULL;
    }
}

/**
 * @brief API to start BMS Service
 * 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StartBatteryManagementService(void *pvParameters)
{
    esp_err_t ret = ESP_OK;

    gpio_config_t io_conf = {};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.pin_bit_mask = GPIO_PIN_SELECT;
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pull_up_en = 1;

    ret = gpio_config(&io_conf);

    while(true)
    {
        uint32_t getAdcRaw = 0;
        Peripherals_ADC_GetRaw(&getAdcRaw);

        batteryLevel_mv = (getAdcRaw/4096) * BATTERY_LEVEL_MVOLT;
        batteryPercentage = (batteryLevel_mv/BATTERY_LEVEL_MVOLT) * 100;

        Battery_Manager_UpdateBatteryStatus(batteryPercentage);

        uint8_t charging = gpio_get_level(CHARGING_INDICATION_PIN);
        if(charging)
        {
            battery_mode &= ~BATTERY_DISCHARGING;
            battery_mode |= BATTERY_CHARGING;
        }
        else
        {
            battery_mode |= BATTERY_DISCHARGING;
            battery_mode &= ~BATTERY_CHARGING; 
        }
        
        /* BATTER CHARGING LOGIC CAN BE MANAGED IN THIS TASK AS WELL */

        vTaskDelay(50/portTICK_PERIOD_MS);
    }

    return ret;
}

/**
 * @brief API to stop BMS Service
 * 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StopBatteryManagementService(void)
{
    esp_err_t ret = ESP_OK;
    return ret;
}

/**
 * @brief API to get the battery status from Battery Manager
 * 
 * @param BatteryVolt_mv : Calculated Battery Voltage in Milli Volt
 * @param BatteryPer : Calculated Battery Percentage
 * @param BatteryStatus : Current Battery Status
 */
void Middleware_GetBatteryStatus(float *BatteryVolt_mv, float *BatteryPer, uint8_t *BatteryStatus)
{
    *BatteryVolt_mv = batteryLevel_mv;
    *BatteryPer = batteryPercentage;
    *BatteryStatus = (uint8_t)battery_mode;
}