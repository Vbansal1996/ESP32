#include <stdint.h>
/*
    here we define the settings for motion sensor
    that means at what i2c address we need to set what value

    based on these values, imu will be configured.
*/
const uint8_t sensor_config [2][2] = 
{
    {0x00, 0x01},
    {0x01, 0x02}
};