#include <stdint.h>

#include "stm32f411.h"

#include "conveyor-control.h"
#include "classify-color.h"
#include "piece-movement.h"




#include "app.h"

void EnableConveyor(void);
void DisableConveyor(void);
void AtColorSensorPosition(void);
void AtScaraPickUpPosition(void);
void PeripheralsSetup(void);

void delay(uint32_t milis);

RobotMode_t RobotMode = AUTO;

Colors color;
ColorSensorData_t ColorSensor;

extern ChannelData_t TargetColorData[5];

int main()
{
    
    PeripheralsSetup();
    SensorInit();
    uint16_t distancesbuffer[5];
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
                GetRGBCValue(ColorSensor.RxBytes);

                distancesbuffer[0] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[0]);
                distancesbuffer[1] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[1]);
                distancesbuffer[2] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[2]);
                distancesbuffer[3] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[3]);
                distancesbuffer[4] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[4]);

                ClassifyColor(&ColorSensor.ChannelData, &color, TargetColorData);

                //Conveyor control phase 2
                ConveyorControl(EnableConveyor, AtScaraPickUpPosition, DisableConveyor);
                //Start travel
                typedef struct
                {
                    uint16_t TargetAngle;
                    uint8_t Joint;
                }ByAngleMembers_t;

                typedef union
                {
                    ByAngleMembers_t ByAngleMembers;
                    uint8_t Args[3];
                }ByAngleArgs_t;

                ByAngleArgs_t AngleArgs;

                AngleArgs.ByAngleMembers.Joint = ARM;
                AngleArgs.ByAngleMembers.TargetAngle = 1200;


                SetDirection(ByAngle, ARM, AngleArgs.Args);

                while(1);
                break;

            case MANUAL:
                break;
        }
        while(1);
    }
    
    return 0;
}


void delay(uint32_t milis)
{
    *((volatile uint32_t*)(0xE000E014)) = ((milis * 3000000) / 1000);
    *((volatile uint32_t*)(0xE000E010)) |= (1U << 0U);
    while(!(*((volatile uint32_t*)(0xE000E010)) & (1U << 16U)));
    *((volatile uint32_t*)(0xE000E010)) &= ~(1U << 0U);
}
