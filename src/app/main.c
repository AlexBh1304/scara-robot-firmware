#include "conveyor-control.h"
#include "stm32f411.h"
#include <stdint.h>
#include "app.h"

void EnableConveyor(void);
void DisableConveyor(void);
void AtColorSensorPosition(void);
void AtScaraPickUpPosition(void);

void PeripheralsSetup(void);

void delay(uint32_t milis);

RobotMode_t RobotMode = AUTO;

int main()
{
    PeripheralsSetup();
    
    GPIO_t *pgpio = GPIOA;
    while(1)
    {
        switch(RobotMode)
        {
            case AUTO:
                //Conveyor control phase 1
                /*Replace the blocking wait for a check to a global flag, this flag will be set via an interrupt in order 
                 to avoid blocking the following phases*/
                ConveyorControl(EnableConveyor, AtColorSensorPosition, DisableConveyor);
                delay(1000U);
                //Classify Color
        
                //Conveyor control phase 2
                ConveyorControl(EnableConveyor, AtScaraPickUpPosition, DisableConveyor);
                //Start travel
                break;

            case MANUAL:
                break;
        }
        while(1);
    }
    
    return 0;
}

void PeripheralsSetup()
{
    ClockConfig_t clockconfig;
    clockconfig.TargetClockSource = HSE;
    ChangeClockSource(&clockconfig);
    
    GPIOx_Config_t ConveyorEnablePin = {0};  
    ConveyorEnablePin.Pin = GPIO_PIN7;
    ConveyorEnablePin.Mode = GENERAL_PURPOSE_OUTPUT_PP_MODE;
    ConveyorEnablePin.OutputSpeed = HIGH_OUTPUT_SPEED;
    Gpio_Init(&ConveyorEnablePin, GPIOA);
}


void delay(uint32_t milis)
{
    *((volatile uint32_t*)(0xE000E014)) = ((milis * 3000000) / 1000);
    *((volatile uint32_t*)(0xE000E010)) |= (1U << 0U);
    while(!(*((volatile uint32_t*)(0xE000E010)) & (1U << 16U)));
    *((volatile uint32_t*)(0xE000E010)) &= ~(1U << 0U);
}
