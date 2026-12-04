#include "conveyor-control.h"
#include <stdint.h>

void delay(void);

void EnableConveyor(void);
void DisableConveyor(void);
void AtColorSensorPosition(void);
void AtScaraPickUpPosition(void);

int main()
{
    while(1)
    {
        //Conveyor control phase 1
        /*Replace the blocking wait for a check to a global flag, this flag will be set via an interrupt in order to avoid blocking the
        following phases*/

        ConveyorControl(EnableConveyor, AtColorSensorPosition, DisableConveyor);
        delay();

        //Classify Color

        //Conveyor control phase 2
        ConveyorControl(EnableConveyor, AtScaraPickUpPosition, DisableConveyor);
        delay();

        //Start travel


    }
    return 0;
}

void delay(void)
{
    for(volatile uint32_t i = 0; i < 500000; i++);
}
