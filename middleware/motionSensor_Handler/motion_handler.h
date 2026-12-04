/**
 * @file motion_handler.h
 * @author Vaibhav Bansal
 * @brief This file contains the logic for motion sensor related activities
 * @version 0.1
 * @date 2026-12-04
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef __MOTION_HANDLER_H__
#define __MOTION_HANDLER_H__

#include <stdio.h>
#include <esp_err.h>

/**
 * @brief API to Start Motion Sensor Related activity management task
 * 
 * @param pvParameters 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StartMotionSensorTask(void *pvParameters);

/**
 * @brief API to stop Motion Sensor Related Activity Management Task
 * 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StopMotionSensorTask(void);

/**
 * @brief API to get the Activity Status
 * 
 * @param : Pointer to Data
 */
void Middleware_GetActivityStatus(uint8_t *activity);

#endif