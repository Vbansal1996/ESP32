idf_component_register(
                        SRCS            "battery_manager.c"
                        INCLUDE_DIRS    "."
                        REQUIRES        main
                                        adc

)