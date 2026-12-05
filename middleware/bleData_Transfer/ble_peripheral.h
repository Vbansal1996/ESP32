/**
 * @file ble_peripheral.h
 * @author Vaibhav Bansal
 * @brief This file contains the header for BLE peripheral implementation for smartwatch data transfer
 * @version 0.1
 * @date 2026-12-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __BLE_PERIPHERAL_H__
#define __BLE_PERIPHERAL_H__

#include <stdint.h>

/**
 * @brief API used to initialize the BLE peripheral for smartwatch data transfer
 * 
 */
void Middleware_BLEPeripheral_Init(void);

/**
 * @brief API used to start the smartwatch sensor task for data transfer over BLE
 * 
 */
void Middleware_BLEPeripheral_SmartwatchSensor_Task(void *arg);


#endif