/**
 * @file adc.c
 * @author Vaibhav Bansal
 * @brief LL Drivers for ADC Peripherals
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "adc.h"

/**
 * @brief API to init ADC Peripheral
 * 
 * @return esp_err_t : ESP_OK if success, else error code
 */
esp_err_t Peripherals_ADC_Init(void)
{
    esp_err_t ret = ESP_OK;
    return ret;
}

/**
 * @brief API to deinit ADC Peripheral
 * 
 * @return esp_err_t : ESP_OK if success, else error code
 */
esp_err_t Peripherals_ADC_DeInit(void)
{
    esp_err_t ret = ESP_OK;
    return ret;
}

/**
 * @brief API to Get RAW DATA from ADC Peripheral
 * 
 * @param adcraw : Pointer to adcraw storage
 * @return esp_err_t : ESP_OK if success, else error code
 */
esp_err_t Peripherals_ADC_GetRaw(uint32_t* adcraw)
{
    esp_err_t ret = ESP_OK;
    *adcraw = 65535;
    return ret;
}