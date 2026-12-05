#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "system_common.h"
#include "config_handler.h"
#include "nvs_flash.h"

#include "adc/adc.h"
#include "i2c1/i2c1.h"
#include "i2c2/i2c2.h"
#include "uart/uart.h"

#include "motion_sensor/motion_sensor.h"
#include "ppg_sensor/ppg_sensor.h"

#include "bleData_Transfer/ble_peripheral.h"
#include "Battery_Management/battery_manager.h"
#include "HeartRateSensorHandler/health_manager.h"
#include "motionSensor_Handler/motion_handler.h"
#include "storage/storage.h"

static const char *TAG = "SMART WATCH INTERFACE";
system_status_t curr_system_state = SYSTEM_OK;

void app_main(void)
{
    ESP_LOGI(TAG, "SMART WATCH INTERFACE %s", VERSION);

    esp_err_t ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    ESP_ERROR_CHECK(ret);

    /* Init Storage Module */
    if(Middleware_storage_init() != ESP_OK)
    {
        curr_system_state |= SYSTEM_STORAGE_ERROR;
    }

    /* Init System Config */
    ConfigHandler_ReadSystemConfig();

    /* Init all Peripherals */
    if(Peripherals_ADC_Init() != ESP_OK)
    {
        curr_system_state |= SYSTEM_ADC_ERROR;
    }

    if(Peripherals_i2c1_init() != ESP_OK)
    {
        curr_system_state |= SYSTEM_I2C1_ERROR;
    }

    if(Peripherals_i2c2_init() != ESP_OK)
    {
        curr_system_state |= SYSTEM_I2C2_ERROR;
    }

    if(Peripherals_uart_init() != ESP_OK)
    {
        curr_system_state |= SYSTEM_UART_ERROR;
    }

    /* Sensor Init */
    if(Sensor_MotionSenor_ConfigInit() != ESP_OK)
    {
        curr_system_state |= SYSTEM_MOTION_SENSOR_ERROR;
    }

    if(Sensor_PPGSensor_ConfigInit() != ESP_OK)
    {
        curr_system_state |= SYSTEM_PPG_SENSOR_ERROR;
    }

    /* Init Middleware Services */
    Middleware_BLEPeripheral_Init();
    
    xTaskCreate(Middleware_StartBatteryManagementService, "Battery Management Init", 4096, NULL,2, NULL);
    xTaskCreate(Middleware_StartHealthMonitoringServices, "Health Monitoring Init", 4096, NULL, 1, NULL);
    xTaskCreate(Middleware_StartMotionSensorTask, "Motion Sensor Init", 4096, NULL, 3, NULL);
    xTaskCreate(Middleware_BLEPeripheral_SmartwatchSensor_Task, "BLE Peripheral Init", 4096, NULL, 1, NULL);
   
    while (1) 
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}