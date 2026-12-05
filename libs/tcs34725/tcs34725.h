#ifndef TCS34725_H
#define TCS34725_H 

#include "stm32f411.h"
#define SENSOR_ADDRESS  0x29

typedef struct
{
    uint16_t ClearData;
    uint16_t RedData;
    uint16_t GreenData;
    uint16_t BlueData;
}ChannelData_t;

typedef union
{
    ChannelData_t ChannelData;
    uint8_t RxBytes[8];
}ColorSensorData_t;


void SensorInit(void);
void GetRGBCValue(uint8_t* buffer);



#endif /*TCS34725_H*/
