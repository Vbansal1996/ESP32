/**
 * @file config_handler.c
 * @author Vaibhav Bansal
 * @brief This file contains the implementation of configuration handler functions
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "config_handler.h"
#include "esp_log.h"
#include "esp_err.h"
#include "storage/storage.h"
#include "system_common.h"
#include "cJSON.h"

const char *TAG = "CONFIG_HANDLER";
System_Config_t g_system_config;

/**
 * @brief API to read the system configuration from the config file
 * 
 * @return esp_err_t ESP_OK on success, ESP_FAIL on failure
 */
esp_err_t ConfigHandler_ReadSystemConfig(void)
{
    esp_err_t ret = ESP_OK;
    char *config_data = malloc(sizeof(char) * CONFIG_FILE_SIZE);


    ESP_LOGI(TAG, "Reading system configuration from file: %s", CONFIG_FILE_NAME);

    if(Middleware_Storage_ReadFile(CONFIG_FILE_NAME, NULL) != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to read system configuration from file %s, initializing with default values", CONFIG_FILE_NAME);
        g_system_config.PPG_Sensor_DataCaptureInterval_MSec = DEFAULT_PPG_SENSOR_DATA_CAPTURE_INTERVAL_MSEC;
        g_system_config.Motion_Sensor_DataCaptureInterval_Msec = DEFAULT_MOTION_SENSOR_DATA_CAPTURE_INTERVAL_MSEC;
        g_system_config.Max_HR_Threshold = DEFAULT_MAX_HR_THRESHOLD;
        g_system_config.Min_HR_Threshold = DEFAULT_MIN_HR_THRESHOLD;
        g_system_config.Max_SpO2_Threshold = DEFAULT_MAX_SPO2_THRESHOLD;
        g_system_config.Min_SpO2_Threshold = DEFAULT_MIN_SPO2_THRESHOLD;
        g_system_config.Max_Temperature_Threshold_DegreeC = DEFAULT_MAX_TEMPERATURE_THRESHOLD_DEGREE_C;
        g_system_config.Min_Temperature_Threshold_DegreeC = DEFAULT_MIN_TEMPERATURE_THRESHOLD_DEGREE_C;
        g_system_config.Batery_Low_Threshold = DEFAULT_BATTERY_LOW_THRESHOLD;
        g_system_config.Battery_Critical_Threshold = DEFAULT_BATTERY_CRITICAL_THRESHOLD;
        g_system_config.Battery_Full_Threshold = DEFAULT_BATTERY_FULL_THRESHOLD;
        g_system_config.Connected_BatterymAh = DEFAULT_CONNECTED_BATTERY_MAH;
    }
    else
    {
        ESP_LOGI(TAG, "System configuration read successfully from file: %s", CONFIG_FILE_NAME);
        cJSON *config_json = cJSON_Parse(config_data);
        g_system_config.PPG_Sensor_DataCaptureInterval_MSec = cJSON_GetObjectItem(config_json, "PPG_Sensor_DataCaptureInterval_MSec")->valueint;
        g_system_config.Motion_Sensor_DataCaptureInterval_Msec = cJSON_GetObjectItem(config_json, "Motion_Sensor_DataCaptureInterval_Msec")->valueint;
        g_system_config.Max_HR_Threshold = cJSON_GetObjectItem(config_json, "Max_HR_Threshold")->valueint;
        g_system_config.Min_HR_Threshold = cJSON_GetObjectItem(config_json, "Min_HR_Threshold")->valueint;
        g_system_config.Max_SpO2_Threshold = cJSON_GetObjectItem(config_json, "Max_SpO2_Threshold")->valueint;
        g_system_config.Min_SpO2_Threshold = cJSON_GetObjectItem(config_json, "Min_SpO2_Threshold")->valueint;
        g_system_config.Max_Temperature_Threshold_DegreeC = cJSON_GetObjectItem(config_json, "Max_Temperature_Threshold_DegreeC")->valueint;
        g_system_config.Min_Temperature_Threshold_DegreeC = cJSON_GetObjectItem(config_json, "Min_Temperature_Threshold_DegreeC")->valueint;
        g_system_config.Batery_Low_Threshold = cJSON_GetObjectItem(config_json, "Batery_Low_Threshold")->valueint;
        g_system_config.Battery_Critical_Threshold = cJSON_GetObjectItem(config_json, "Battery_Critical_Threshold")->valueint;
        g_system_config.Battery_Full_Threshold = cJSON_GetObjectItem(config_json, "Battery_Full_Threshold")->valueint;
        g_system_config.Connected_BatterymAh = cJSON_GetObjectItem(config_json, "Connected_BatterymAh")->valueint;
        cJSON_Delete(config_json);
    }

    return ret;
}
/**
 * @brief API to write the system configuration to the config file
 * 
 * @return esp_err_t ESP_OK on success, ESP_FAIL on failure
 */
esp_err_t ConfigHandler_WriteSystemConfig(void)
{
    esp_err_t ret = ESP_OK;
    cJSON *config_json = cJSON_CreateObject();
    cJSON_AddNumberToObject(config_json, "PPG_Sensor_DataCaptureInterval_MSec", g_system_config.PPG_Sensor_DataCaptureInterval_MSec);
    cJSON_AddNumberToObject(config_json, "Motion_Sensor_DataCaptureInterval_Msec", g_system_config.Motion_Sensor_DataCaptureInterval_Msec);
    cJSON_AddNumberToObject(config_json, "Max_HR_Threshold", g_system_config.Max_HR_Threshold);
    cJSON_AddNumberToObject(config_json, "Min_HR_Threshold", g_system_config.Min_HR_Threshold);
    cJSON_AddNumberToObject(config_json, "Max_SpO2_Threshold", g_system_config.Max_SpO2_Threshold);
    cJSON_AddNumberToObject(config_json, "Min_SpO2_Threshold", g_system_config.Min_SpO2_Threshold);
    cJSON_AddNumberToObject(config_json, "Max_Temperature_Threshold_DegreeC", g_system_config.Max_Temperature_Threshold_DegreeC);
    cJSON_AddNumberToObject(config_json, "Min_Temperature_Threshold_DegreeC", g_system_config.Min_Temperature_Threshold_DegreeC);
    cJSON_AddNumberToObject(config_json, "Batery_Low_Threshold", g_system_config.Batery_Low_Threshold);
    cJSON_AddNumberToObject(config_json, "Battery_Critical_Threshold", g_system_config.Battery_Critical_Threshold);
    cJSON_AddNumberToObject(config_json, "Battery_Full_Threshold", g_system_config.Battery_Full_Threshold);
    cJSON_AddNumberToObject(config_json, "Connected_BatterymAh", g_system_config.Connected_BatterymAh);
    char *systemConfig = cJSON_PrintUnformatted(config_json);

    ret = Middleware_Storage_WriteFile(CONFIG_FILE_NAME, systemConfig);
    cJSON_Delete(config_json);
    free(systemConfig);

    return ret;
}