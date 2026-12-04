#include "stm32f411.h"
#include "conveyor-control.h"

void ConveyorControl(void (*pFirstOperation)(void), void (*pCondition)(void), void (*pSecondOperation)(void))
{
    pFirstOperation(); 
    pCondition();
    pSecondOperation();
}

void EnableConveyor(void)
{
    Gpio_Pin_Set(GPIOA, GPIO_PIN7);
}

void DisableConveyor(void)
{
    Gpio_Pin_Reset(GPIOA, GPIO_PIN7);
}

void AtColorSensorPosition(void)
{
    while(!(GPIOA->IDR & (1U << 6U)));
}

void AtScaraPickUpPosition(void)
{
    while(!(GPIOA->IDR & (1U << 5U)));
}
