/**
 * @file i2c2.h
 * @author Vaibhav Bansal
 * @brief LL driver for I2C2 peripheral
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __I2C2_H__
#define __I2C2_H__

#include <stdio.h>
#include <stdint.h>
#include <esp_err.h>

/**
 * @brief API declaration for initializing the I2C2 peripheral
 * 
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_i2c2_init(void);

/**
 * @brief API declaration for writing data to a slave device over I2C2
 * 
 * @param slave_addr : The 7-bit address of the slave device
 * @param data : Pointer to the data buffer to be sent
 * @param data_len : Length of the data to be sent
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_i2c2_write(uint8_t slave_addr, uint8_t *data, size_t data_len);

/**
 * @brief API declaration for reading data from a slave device over I2C2
 * 
 * @param slave_addr : The 7-bit address of the slave device
 * @param data : Pointer to the buffer where the received data will be stored
 * @param data_len : Length of the data to be read
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_i2c2_read(uint8_t slave_addr, uint8_t *data, size_t data_len);

/**
 * @brief API declaration for deinitializing the I2C2 peripheral
 * 
 * @return esp_err_t ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_i2c2_deinit(void);

#endif