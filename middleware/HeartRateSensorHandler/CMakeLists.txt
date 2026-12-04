idf_component_register(
                        SRCS            "health_manager.c"
                        INCLUDE_DIRS    "."
                        REQUIRES        main
                                        ppg_sensor
)