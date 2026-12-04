#include "as5600.h"

void AS5600_GetRawAngle(I2C_t* I2Cx, uint16_t* angle)
{
    uint8_t deviceAddress = 0x36;
    uint8_t WriteData = 0x0C;
    uint8_t RxData[2];
    GenerateStartCondition(I2Cx);
    MasterSendAddress(I2Cx, deviceAddress, I2C_MASTER_WRITE);
    MasterSendData(I2Cx, &WriteData);
    GenerateStartCondition(I2Cx);
    MasterSendAddress(I2Cx, deviceAddress, I2C_MASTER_READ);
    MasterReadData(I2Cx, RxData, 2);
    *angle = ((RxData[0] << 8) | (RxData[1]));
}
