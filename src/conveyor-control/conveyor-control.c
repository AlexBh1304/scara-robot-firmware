#include "stm32f411.h"
#include "conveyor-control.h"

void ConveyorControl(void (*pFirstOperation)(void), uint8_t (*pCondition)(void), void (*pSecondOperation)(void), ConditionState_t* pConditionState)
{
    if(*pConditionState == FIRST_OPERATION)
    {
        pFirstOperation(); 
        *pConditionState = ASSERT_CONDITION;
    }
    if(*pConditionState == ASSERT_CONDITION)
    {
        uint8_t temp;
        temp = pCondition();
        if(temp == 1)
        {
            *pConditionState = SECOND_OPERATION;
        }
    }
    if(*pConditionState == SECOND_OPERATION)
    {
        pSecondOperation();
        *pConditionState = FINISHED;
    }
}

//void ConveyorControl(void (*pFirstOperation)(void), void (*pCondition)(void), void (*pSecondOperation)(void))
//{
//    pFirstOperation(); 
//    pCondition();
//    pSecondOperation();
//}

void EnableConveyor(void)
{
    Gpio_Pin_Set(GPIOA, GPIO_PIN7);
}

void DisableConveyor(void)
{
    Gpio_Pin_Reset(GPIOA, GPIO_PIN7);
}

//void AtColorSensorPosition(void)
//{
//    while((GPIOA->IDR & (1U << 5U)));
//}

uint8_t AtColorSensorPosition(void)
{
    return ((!(GPIOA->IDR & (1U << 5U))) ? 1 : 0);
}

uint8_t AtScaraPickUpPosition(void)
{
    return ((!(GPIOA->IDR & (1U << 6U))) ? 1 : 0);
}
