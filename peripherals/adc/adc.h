/**
 * @file adc.h
 * @author Vaibhav Bansal
 * @brief LL Drivers for ADC Peripherals
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __ADC_H__
#define __ADC_H__

#include <esp_err.h>

/**
 * @brief API to init ADC Peripheral
 * 
 * @return esp_err_t : ESP_OK if success, else error code
 */
esp_err_t Peripherals_ADC_Init(void);

/**
 * @brief API to deinit ADC Peripheral
 * 
 * @return esp_err_t : ESP_OK if success, else error code
 */
esp_err_t Peripherals_ADC_DeInit(void);

/**
 * @brief API to Get RAW DATA from ADC Peripheral
 * 
 * @param adcraw : Pointer to adcraw storage
 * @return esp_err_t : ESP_OK if success, else error code
 */
esp_err_t Peripherals_ADC_GetRaw(uint32_t* adcraw);

#endif