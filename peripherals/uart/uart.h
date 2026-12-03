/**
 * @file uart.h
 * @author Vaibhav Bansal
 * @brief LL driver for UART peripheral
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __UART_H__
#define __UART_H__

#include <esp_err.h>

/**
 * @brief API declaration for initializing the UART peripheral
 * 
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_uart_init(void);

/**
 * @brief API declaration for deinitializing the UART peripheral
 * 
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_uart_deinit(void);


#endif