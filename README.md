# ESP32
Contains codes for ESP32 projects

# BUILDING THIS PROJECT

For building

1. Clone this REPO
2. Use the following command
3. git submodule update --init --recursive
4. cd esp-idf
5. git checkout release/v6.2
6. ./install.sh
7. . ./export.sh
8. cd ..
9. idf.py fullclean
10. idf.py build

# Initial Project create for SMART WATCH Application using Esp32

This project only contains a very basic implementation for smart watch application. There are lots of othere components which needs to be handled are not written. Please read the complete notes to understand what is implemented and what is missed.

## IMPLEMENTED FEATURES

1. Drivers implmentation for I2C, UART, ADC
2. Sensor Config implemenation for PPG and MOTION Sensor
3. Middleware implementation for HEART RATE, SPO2, MOTION TRACKING, BATTERY HEALTH.
4. BLE logic implementation for tranferreing that data to over bluetooth using BLE SIG defined UUIDs for all the services and custom services as well.
5. Storage logic to save all the data that needs to be send over BLE to internal storage
6. Config Handler for managing the thresholds and data capture interval.


## MISSED FEATURES

1. Secure OTA implementation over BLE
2. Secure BLE Connected.
3. TIMING Constrats while monitoring HR and SPO2 sensor and data exchange interval using peripherals
4. STEP Count Related implementation
5. Power Saving Mode implementation
6. Task Stack size evaluation
7. Heap memory leakage evaluation
8. Proper Alerts Management for FREE FALL, HIGH HR, Low HR and user heath related management.


This features can be implemented but it will longer time to implement all the test after complete integration

## The above implementation is done with best of my understanding with smart watch application ##
