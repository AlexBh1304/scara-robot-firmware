#include "stm32f411.h"

void AS5600_GetRawAngle(uint16_t* angle);
int main()
{
    //change clock to hse   
    RCC->CR |= (1 << 16);
    while(!(RCC->CR &(1 << 17)));
    RCC->CFGR |= (0b01);

    uint16_t Angle;
    AS5600_GetRawAngle(&Angle);
    while(1);
    return 0;
}

void AS5600_GetRawAngle(uint16_t* angle)
{
    uint8_t deviceAddress = 0x36;
    uint8_t WriteData = 0x0C;
    uint8_t RxData[2];
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, deviceAddress, I2C_MASTER_WRITE);
    MasterSendData(I2C1, WriteData);
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, deviceAddress, I2C_MASTER_READ);
    MasterReadData(I2C1, RxData, 2);
    *angle = ((RxData[0] << 8) | (RxData[1]));
}

