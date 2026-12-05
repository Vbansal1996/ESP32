/**
 * @file uart.c
 * @author Vaibhav Bansal
 * @brief LL driver for UART peripheral
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "uart.h"
#include "esp_log.h"
#include "driver/uart.h"

static const int RX_BUF_SIZE = 1024;

#define TXD_PIN 14
#define RXD_PIN 16

/**
 * @brief API declaration for initializing the UART peripheral
 * 
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_uart_init(void)
{
    esp_err_t ret = ESP_OK;
        const uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    // We won't use a buffer for sending data.
    ret = uart_driver_install(UART_NUM_1, RX_BUF_SIZE * 2, 0, 0, NULL, 0);
    uart_param_config(UART_NUM_1, &uart_config);
    uart_set_pin(UART_NUM_1, TXD_PIN, RXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    return ret;
}

/**
 * @brief API declaration for deinitializing the UART peripheral
 * 
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_uart_deinit(void)
{
    esp_err_t ret = ESP_OK;
    ret = uart_driver_delete(UART_NUM_1);
    return ret;
}