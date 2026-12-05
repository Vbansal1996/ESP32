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
#include "esp_log.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

const char *ADC_TAG = "ADC_PERIPHERAL";

#define ADC1_CHAN0          ADC_CHANNEL_4
#define ADC_ATTEN           ADC_ATTEN_DB_12

bool do_calibration1_chan0 = false;
adc_cali_handle_t adc1_cali_chan0_handle = NULL;
adc_oneshot_unit_handle_t adc1_handle;

static bool adc_calibration_init(adc_unit_t unit, adc_channel_t channel, adc_atten_t atten, adc_cali_handle_t *out_handle);
static void adc_calibration_deinit(adc_cali_handle_t handle);

/**
 * @brief API to init ADC Peripheral
 * 
 * @return esp_err_t : ESP_OK if success, else error code
 */
esp_err_t Peripherals_ADC_Init(void)
{
    esp_err_t ret = ESP_OK;
    adc_oneshot_unit_init_cfg_t init_config1 = {
        .unit_id = ADC_UNIT_1,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config1, &adc1_handle));

    adc_oneshot_chan_cfg_t config = {
        .atten = ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC1_CHAN0, &config));
    do_calibration1_chan0 = adc_calibration_init(ADC_UNIT_1, ADC1_CHAN0, ADC_ATTEN, &adc1_cali_chan0_handle);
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
    adc_calibration_deinit(adc1_cali_chan0_handle);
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
    int raw = 0;
    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC1_CHAN0, &raw));
    *adcraw = (uint32_t)raw;
    return ret;
}

/**
 * @brief API to init ADC Calibration
 * 
 * @param unit : ADC Unit
 * @param channel : ADC Channel
 * @param atten : ADC Attenuation
 * @param out_handle : Pointer to calibration handle
 * @return true 
 * @return false 
 */
static bool adc_calibration_init(adc_unit_t unit, adc_channel_t channel, adc_atten_t atten, adc_cali_handle_t *out_handle)
{
    adc_cali_handle_t handle = NULL;
    esp_err_t ret = ESP_FAIL;
    bool calibrated = false;

    if (!calibrated) {
        ESP_LOGI(ADC_TAG, "calibration scheme version is %s", "Line Fitting");
        adc_cali_line_fitting_config_t cali_config = {
            .unit_id = unit,
            .atten = atten,
            .bitwidth = ADC_BITWIDTH_DEFAULT,
        };
        ret = adc_cali_create_scheme_line_fitting(&cali_config, &handle);
        if (ret == ESP_OK) {
            calibrated = true;
        }
    }

    *out_handle = handle;
    if (ret == ESP_OK) {
        ESP_LOGI(ADC_TAG, "Calibration Success");
    } else if (ret == ESP_ERR_NOT_SUPPORTED || !calibrated) {
        ESP_LOGW(ADC_TAG, "eFuse not burnt, skip ADC calibration");
    } else {
        ESP_LOGE(ADC_TAG, "Invalid arg or no memory");
    }

    return calibrated;
}

static void adc_calibration_deinit(adc_cali_handle_t handle)
{
    ESP_LOGI(ADC_TAG, "deregister %s calibration scheme", "Line Fitting");
    ESP_ERROR_CHECK(adc_cali_delete_scheme_line_fitting(handle));
}
