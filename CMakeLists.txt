
cmake_minimum_required(VERSION 3.16)

set(EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/peripherals/i2c1"
                         "${CMAKE_CURRENT_LIST_DIR}/peripherals/i2c2"
                         "${CMAKE_CURRENT_LIST_DIR}/peripherals/uart"
                         "${CMAKE_CURRENT_LIST_DIR}/peripherals/adc"
                         "${CMAKE_CURRENT_LIST_DIR}/sensors/motion_sensor"
                         "${CMAKE_CURRENT_LIST_DIR}/sensors/ppg_sensor"
                         "${CMAKE_CURRENT_LIST_DIR}/middleware/storage"
                         "${CMAKE_CURRENT_LIST_DIR}/middleware/Battery_Management"
                         "${CMAKE_CURRENT_LIST_DIR}/middleware/HeartRateSensorHandler"
                         "${CMAKE_CURRENT_LIST_DIR}/middleware/motionSensor_Handler"
                         "${CMAKE_CURRENT_LIST_DIR}/middleware/bleData_Transfer"
                         )

                        
set(IDF_PATH "${CMAKE_CURRENT_LIST_DIR}/esp-idf")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

project(smartwatch)
