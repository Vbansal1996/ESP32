/**
 * @file main.c
 * @author Vaibhav Bansal
 * @brief This is a simple IDF setup that will be used to create a submodule project for ESP-IDF.
 * @version 0.1
 * @date 2026-12-02
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "MAIN";

void app_main(void)
{
    ESP_LOGI(TAG, "ESP-IDF submodule project started");

    while (1) 
    {
    }
}