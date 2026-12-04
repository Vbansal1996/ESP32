/**
 * @file motion_handler.c
 * @author Vaibhav Bansal
 * @brief This file contains the logic for motion sensor related activities
 * @version 0.1
 * @date 2026-12-04
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "motion_handler.h"
#include <stdlib.h>
#include "config_handler.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "motion_sensor.h"

#define IDLE_STATE_OFFSET 100

typedef enum
{
    USER_RUNNING,
    USER_WALKING,
    USER_SLEEPING,
    USER_FREEFALL,
    USER_IDLE,
}user_mode_t;

user_mode_t activityState = USER_IDLE;

/**
 * @brief API to Start Motion Sensor Related activity management task
 * 
 * @param pvParameters 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StartMotionSensorTask(void *pvParameters)
{
    esp_err_t ret = ESP_OK;
    int16_t prev_acc_x = 0, prev_acc_y = 0, prev_acc_z = 0, prev_diff_x = 0, prev_diff_y = 0, prev_diff_z = 0;

    
    while(true)
    {
        int16_t acc_x, acc_y, acc_z, gyro_x, gyro_y, gyro_z = 0;

        Sensor_GetAccelerometerData(&acc_x, &acc_y, &acc_z);
        Sensor_GetGyroscopeData(&gyro_x, &gyro_y, &gyro_z);

        //IF ANY AXIS OF GYRO GOES TO 0 tha means device is on FREEFALL
        if((gyro_x == 0) | (gyro_y == 0) | (gyro_z == 0))
        {
            activityState = USER_FREEFALL; 
        }

        // BASIC PREDICTION LOGIC FOR IDLE STATE DETECTION
        int16_t diffx = abs(acc_x - prev_acc_x);
        int16_t diffy = abs(acc_y - prev_acc_y);
        int16_t diffz = abs(acc_z - prev_acc_z);
        bool a_x_idle, a_y_idle, a_z_idle = false;


        if((prev_diff_x == diffx) | ((prev_diff_x < IDLE_STATE_OFFSET) && (diffx <= IDLE_STATE_OFFSET)))
        {
            a_x_idle = true;
        }

        if((prev_diff_y == diffy) | ((prev_diff_y < IDLE_STATE_OFFSET) && (diffy <= IDLE_STATE_OFFSET)))
        {
            a_y_idle = true;
        }

        if((prev_diff_z == diffz) | ((prev_diff_z < IDLE_STATE_OFFSET) && (diffz <= IDLE_STATE_OFFSET)))
        {
            a_z_idle = true;
        }

        if(a_x_idle && a_y_idle && a_z_idle)
        {
            activityState = USER_IDLE;
        }

        //LOGIC FOR RUNNING, WALKING CAN BE ADDED HERE

        prev_acc_x = acc_x;
        prev_acc_y = acc_y;
        prev_acc_z = acc_z;
        prev_diff_x = diffx;
        prev_diff_y = diffy;
        prev_diff_z = diffz;
        vTaskDelay(50/portTICK_PERIOD_MS);
    }
    return ret;
}

/**
 * @brief API to stop Motion Sensor Related Activity Management Task
 * 
 * @return esp_err_t : ESP_OK is success, else error code
 */
esp_err_t Middleware_StopMotionSensorTask(void)
{
    return ESP_OK;
}

/**
 * @brief API to get the Activity Status
 * 
 * @param : Pointer to Data
 */
void Middleware_GetActivityStatus(uint8_t *activity)
{
    *activity = activityState;
}