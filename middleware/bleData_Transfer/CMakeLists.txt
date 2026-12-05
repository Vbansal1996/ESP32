idf_component_register(
                        SRCS            "ble_peripheral.c"
                        INCLUDE_DIRS    "."
                        REQUIRES        main
                                        bt
                                        Battery_Management
                                        HeartRateSensorHandler
                                        motionSensor_Handler
                                        storage
)