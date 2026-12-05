#include "piece-movement.h"
#include "stm32f411.h"
#include "as5600.h"

uint16_t(*CurrentAngle[2])(void) = {
                    [ARM]   = GetArmCurrentAngle,   
                    [BASE]  = GetBaseCurrentAngle};

void(*JointDirectionHandler[2][2])(void) = {
                                [ARM][CLOCKWISE]      = ArmClockwise,
                                [ARM][ANTICLOCKWISE]  = ArmAntiClockwise,
                                [BASE][CLOCKWISE]     = BaseClockwise,
                                [BASE][ANTICLOCKWISE] = BaseAntiClockwise
                                        };
void SetDirection(Direction_t(*pCondition)(uint8_t*), Joint_t joint, uint8_t* params)
{
    JointDirectionHandler[joint][pCondition(params)]();
}

uint16_t GetArmCurrentAngle()
{
    uint16_t angle;
    AS5600_GetRawAngle(I2C2, &angle);
    MapValues(&angle, ARM);
    return angle;
}

uint16_t GetBaseCurrentAngle()
{
    uint16_t angle;
    AS5600_GetRawAngle(I2C1, &angle);
    MapValues(&angle, BASE);
    return angle;
}

Direction_t ByAngle(uint8_t* params)
{   
    uint16_t TargetAngle = ((params[1] << 8U) | (params[0]));
    uint16_t Angle = CurrentAngle[params[2]]();
    return (Angle > TargetAngle ? ANTICLOCKWISE : CLOCKWISE);
}

//Direction_t ByCommand()
//{
//    RxCommand & 0b1 ? return CLOCKWISE: ANTICLOCKWISE;
//}

void ArmClockwise()
{
    Gpio_Pin_Set(GPIOB, GPIO_PIN13);
}

void ArmAntiClockwise()
{
    Gpio_Pin_Reset(GPIOB, GPIO_PIN13);
}

void BaseClockwise()
{
    Gpio_Pin_Set(GPIOB, GPIO_PIN12);
}

void BaseAntiClockwise()
{
    Gpio_Pin_Reset(GPIOB, GPIO_PIN12);
}


void MapValues(uint16_t* Value, Joint_t joint)
{
    if(joint == ARM)
    {
        if(*Value >= 3691)
        {
            *Value = *Value - 3691;
        }
        else
        {
            *Value = *Value + 404;
        }

    }
    else if(joint == BASE)
    {
        if(*Value >= 3000)
        {
            *Value = *Value - 3000;
        }
        else
        {
            *Value = *Value + 1095;
        }
    }
}
