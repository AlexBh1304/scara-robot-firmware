#ifndef AS5600_H
#define AS5600_H

#include <stdint.h>

#include "stm32f411.h" 

void AS5600_GetRawAngle(I2C_t* I2Cx, uint16_t* angle);

#endif /*AS5600_H*/
