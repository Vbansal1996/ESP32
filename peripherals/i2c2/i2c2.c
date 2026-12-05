/**
 * @file i2c2.c
 * @author Vaibhav Bansal
 * @brief LL driver for I2C2 peripheral
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "i2c2.h"
#include "driver/i2c_master.h"
#include "esp_log.h"

#define I2C_MASTER_SCL_IO           3       /*!< GPIO number used for I2C master clock */
#define I2C_MASTER_SDA_IO           4       /*!< GPIO number used for I2C master data  */
#define I2C_MASTER_NUM              I2C_NUM_1                   /*!< I2C port number for master dev */
#define I2C_MASTER_FREQ_HZ          400000 /*!< I2C master clock frequency */
#define I2C_MASTER_TIMEOUT_MS       1000

#define PPG_SENSOR_ADDR             0x68        /*!< Address of the PPG sensor */

i2c_master_bus_handle_t bus_handle_2;
i2c_master_dev_handle_t dev_handle_2;

/**
 * @brief API declaration for initializing the I2C2 peripheral
 * 
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_i2c2_init(void)
{
    esp_err_t ret = ESP_OK;
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_MASTER_NUM,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .trans_queue_depth = 50,
        .flags.enable_internal_pullup = true,
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus_handle_2));

    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = PPG_SENSOR_ADDR,
        .scl_speed_hz = I2C_MASTER_FREQ_HZ,
    };
    ret = i2c_master_bus_add_device(bus_handle_2, &dev_config, &dev_handle_2);

    return ret;
}

/**
 * @brief API declaration for writing data to a slave device over I2C2
 * 
 * @param address: address at which data need to be sent
 * @param data : Pointer to the data buffer to be sent
 * @param data_len : Length of the data to be sent
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_i2c2_write(uint8_t address, uint8_t *data, size_t data_len)
{
    esp_err_t ret = ESP_OK;
    uint8_t write_buf[data_len + 1];
    write_buf[0] = address;
    memcpy(&write_buf[1], data, data_len);
    ret = i2c_master_transmit(dev_handle_2, write_buf, sizeof(write_buf), I2C_MASTER_TIMEOUT_MS);
    return ret;
}

/**
 * @brief API declaration for reading data from a slave device over I2C2
 * 
 * @param address: address from which data needs to be received
 * @param data : Pointer to the buffer where the received data will be stored
 * @param data_len : Length of the data to be read
 * @return esp_err_t : ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_i2c2_read(uint8_t address, uint8_t *data, size_t data_len)
{
    esp_err_t ret = ESP_OK;
    ret = i2c_master_transmit_receive(dev_handle_2, &address, 1, data, data_len, I2C_MASTER_TIMEOUT_MS);
    return ret;
}

/**
 * @brief API declaration for deinitializing the I2C2 peripheral
 * 
 * @return esp_err_t ESP_OK on success, error code otherwise
 */
esp_err_t Peripherals_i2c2_deinit(void)
{
    esp_err_t ret = ESP_OK;
    ESP_ERROR_CHECK(i2c_master_bus_rm_device(dev_handle_2));
    ESP_ERROR_CHECK(i2c_del_master_bus(bus_handle_2));
    return ret;
}

