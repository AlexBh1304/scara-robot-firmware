#include "piece-movement.h"
#include "stm32f411.h"
#include "as5600.h"
#define TOLERANCE   10 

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
    //MapValues(&angle, ARM);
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
    Gpio_Pin_Reset(GPIOB, GPIO_PIN13);
}

void ArmAntiClockwise()
{
    Gpio_Pin_Set(GPIOB, GPIO_PIN13);
}

void BaseClockwise()
{
    Gpio_Pin_Reset(GPIOB, GPIO_PIN12);
}

void BaseAntiClockwise()
{
    Gpio_Pin_Set(GPIOB, GPIO_PIN12);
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
        if(*Value >= 2790)
        {
            *Value = *Value - 2790;
        }
        else
        {
            *Value = *Value + 1305;
        }
    }
}

void MovementControl(void(*pEnableMovement)(void), void(*pDisableMovement)(void), uint8_t(*pCondition)(uint8_t* params), JointState_t* _jointState, uint8_t* params)
{   
    //Move this, in this way until its condition has been met
    if(*_jointState == READY)
    {
        pEnableMovement();
        *_jointState = MOVING;
    }
    if(*_jointState == MOVING)
    {
        if(pCondition(params) == CONDITION_COMPLETED)
        {
            pDisableMovement();
            *_jointState = WAITING;
        }
    }
    
}

uint8_t IsArmAtTargetAngle(uint8_t* params)
{
    uint16_t TargetAngle = ((params[1] << 8)|(params[0]));
    uint16_t CurrentAngle =  GetArmCurrentAngle();
    if((CurrentAngle > (TargetAngle - TOLERANCE)) && (CurrentAngle < (TargetAngle + TOLERANCE)))
    {
       return CONDITION_COMPLETED;
    }
    else
    {
       return CONDITION_PENDING;
    }
}

uint8_t IsBaseAtTargetAngle(uint8_t* params)
{
    uint16_t TargetAngle = ((params[1] << 8)|(params[0]));
    uint16_t CurrentAngle =  GetBaseCurrentAngle();
    if((CurrentAngle > (TargetAngle - TOLERANCE)) && (CurrentAngle < (TargetAngle + TOLERANCE)))
    {
       return CONDITION_COMPLETED;
    }
    else
    {
       return CONDITION_PENDING;
    }
}

void EnableArmMovement()
{
    TIMxEnableCounter(TIM2);
}
void DisableArmMovement()
{
    TIMxDisableCounter(TIM2);
}

void EnableBaseMovement()
{
    TIMxEnableCounter(TIM4);
}

void DisableBaseMovement()
{
    TIMxDisableCounter(TIM4);
}
