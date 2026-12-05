#include "tcs34725.h"

void GetRGBCValue(uint8_t* buffer)
{
    uint8_t data;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
    data = 0b10110100;
    MasterSendData(I2C1, &data);
    while(!(I2C1->SR1 & (1 << 2)));
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_READ);
    MasterReadData(I2C1, buffer, 8);
    GenerateStopCondition(I2C1);
}

void SensorInit()
{
    uint8_t data;
    /*Enable setup*/
    data = 0b10000000;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
    MasterSendData(I2C1, &data);
    data = 0b00010011;
    MasterSendData(I2C1, &data);
    while(!(I2C1->SR1 & (1 << 2)));

    /*Upper byte interrupt register*/
    data = 0b10000111;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
    MasterSendData(I2C1, &data);
    while(!(I2C1->SR1 & (1 << 2)));

    data = 0x03;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
    MasterSendData(I2C1, &data);
    while(!(I2C1->SR1 & (1 << 2)));

    /*Upper byte interrupt register*/
    data = 0b10001100;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
    MasterSendData(I2C1, &data);
    while(!(I2C1->SR1 & (1 << 2)));

    data = 0b00000011;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
    MasterSendData(I2C1, &data);
    while(!(I2C1->SR1 & (1 << 2)));


    //Clear interrupts pending
    data = 0b11100110;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
    MasterSendData(I2C1, &data);
    while(!(I2C1->SR1 & (1 << 2)));


    data = 0b10010011;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
    MasterSendData(I2C1, &data);
    while(!(I2C1->SR1 & (1 << 2)));

    data = 0b00000001;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_READ);
    uint8_t status;
    MasterReadData(I2C1, &status, 1);
    GenerateStopCondition(I2C1);
    /*Upper byte interrupt register*/
    /*Enable setup*/
}
