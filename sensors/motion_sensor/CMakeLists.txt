idf_component_register(
                        SRCS            "motion_sensor.c"
                        INCLUDE_DIRS    "."
                        REQUIRES        i2c1
)