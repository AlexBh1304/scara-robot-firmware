#include <stdint.h>

#include "stm32f411.h"

#include "conveyor-control.h"
#include "classify-color.h"
#include "piece-movement.h"
#include "app.h"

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

void PeripheralsSetup(void);


RobotMode_t RobotMode = AUTO;

Colors color;
ColorSensorData_t ColorSensor;
ByAngleArgs_t AngleArgs;
ByAngleArgs_t AngleArgs2;


typedef enum
{
    FREE,
    BUSY
}TimerStatus_t;

#define HOME (6)
Position_t TargetPositions[7] = {[BLUE].ArmAngle = 431,
                                 [BLUE].BaseAngle = 30,
                                 [YELLOW].ArmAngle = 204,
                                 [YELLOW].BaseAngle = 236,
                                 [RED].ArmAngle = 128,
                                 [RED].BaseAngle = 961,

                                 [GREEN].ArmAngle = 310,
                                 [GREEN].BaseAngle = 1525,

                                 [BLACK].ArmAngle = 623,
                                 [BLACK].BaseAngle = 1537,

                                 [SCRAP].ArmAngle = 431,
                                 [SCRAP].BaseAngle = 30,

                                 [HOME].ArmAngle = 923,
                                 [HOME].BaseAngle = 25
};


extern ChannelData_t TargetColorData[5];

void delay(uint32_t milis, TimerStatus_t* timerstatus);
void BlockingDelay(uint32_t milis);

extern Direction_t ByAngle(uint8_t* params);
extern uint8_t IsArmAtTargetAngle(uint8_t* params);
extern uint8_t IsBaseAtTargetAngle(uint8_t* params);

extern void EnableArmMovement();
extern void DisableArmMovement();
ConditionState_t ConveyorControlState = FIRST_OPERATION;
int main()
{

       
    Gpio_Pin_Set(GPIOA, GPIO_PIN0);
    
    JointState_t ArmState = WAITING;
    JointState_t BaseState = WAITING;
    PeripheralsSetup();
    SensorInit();
    uint16_t distancesbuffer[5];
    SystemStates_t SystemState = MOVING_TO_COLOR_SENSOR;
    RobotSystemStates_t RobotSystemState = WAITING_FOR_PIECE;
    GPIO_t* pGPIO = GPIOA;

    TimerStatus_t timerstatus = FREE;
    while(1)
    {
        switch(RobotMode)
        {
            case AUTO:
                //Conveyor control phase 1
                /*Replace the blocking wait for a check to a global flag, this flag will be set via an interrupt in order 
                 to avoid blocking the following phases*/

                if(SystemState == MOVING_TO_COLOR_SENSOR)
                {
                    ConveyorControl(EnableConveyor, AtColorSensorPosition, DisableConveyor, &ConveyorControlState);
                    if (ConveyorControlState == FINISHED)
                    {
                        ConveyorControlState = FIRST_OPERATION;
                        SystemState = DETECTING_COLOR;
                    }
                }
                if(SystemState == DETECTING_COLOR)
                {

                    delay(1000U, &timerstatus);

                    if(timerstatus == FREE)
                    {
                        I2C1->CR1 |= (1 << 15);
                        I2C1->CR1 &= ~(1 << 15);
                        
                        I2C_Config_t I2C1_Config = {0};
                        I2C1_Config.SCL_AFNumber = AF04;
                        I2C1_Config.SCL_PinNumber = GPIO_PIN6;
                        I2C1_Config.SCL_PinPort = GPIOB;
                        I2C1_Config.SDA_AFNumber = AF04;
                        I2C1_Config.SDA_PinNumber = GPIO_PIN7;
                        I2C1_Config.SDA_PinPort = GPIOB;
                        I2C1_Config.PullUp = DISABLE;
                        I2C1_Config.I2C_Mode = I2C_STANDARD_MODE;
                        I2Cx_Init(I2C1, &I2C1_Config);

                        GetRGBCValue(ColorSensor.RxBytes);
                        //distancesbuffer[0] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[0]);
                        //distancesbuffer[1] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[1]);
                        //distancesbuffer[2] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[2]);
                        //distancesbuffer[3] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[3]);
                        //distancesbuffer[4] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[4]);
                        //Classify Color
                        ClassifyColor(&ColorSensor.ChannelData, &color, TargetColorData);
                        SystemState = MOVING_TO_PICKUP_POSITION;
                    }
                    
                    
                }
                if(SystemState == MOVING_TO_PICKUP_POSITION)
                {
                    //Conveyor control phase 2
                    ConveyorControl(EnableConveyor, AtScaraPickUpPosition, DisableConveyor, &ConveyorControlState);
                    if (ConveyorControlState == FINISHED)
                    {
                        ConveyorControlState = FIRST_OPERATION;
                        SystemState = WAITING_FOR_PICKUP;
                    }
                }
                if(SystemState == WAITING_FOR_PICKUP)
                {
                    if(RobotSystemState == WAITING_FOR_PIECE)
                    {
                        RobotSystemState = PICKING_UP_PIECE;
                    }
                    if((GPIOA->IDR & (1U << 5U)))
                    {
                        SystemState = MOVING_TO_COLOR_SENSOR;
                    }
                }

                if(RobotSystemState == PICKING_UP_PIECE)
                {
                    Gpio_Pin_Reset(GPIOA, GPIO_PIN0);
                    RobotSystemState = MOVING_TO_TARGET_CONTAINER;


                    //Start travel
                    
                    AngleArgs.ByAngleMembers.Joint = ARM;
                    AngleArgs.ByAngleMembers.TargetAngle = TargetPositions[color].ArmAngle;

                    AngleArgs2.ByAngleMembers.Joint = BASE;
                    AngleArgs2.ByAngleMembers.TargetAngle = TargetPositions[color].BaseAngle;
                    

                    if(ArmState == WAITING)
                    {
                        SetDirection(&ByAngle, ARM, AngleArgs.Args);
                        ArmState = READY;
                    }

                    if(BaseState == WAITING)
                    {
                        SetDirection(&ByAngle, BASE, AngleArgs2.Args);
                        BaseState = READY;
                    }
                }

                if(RobotSystemState == MOVING_TO_TARGET_CONTAINER)
                {
                    //Create variable for storing the joint's current state
                    MovementControl(EnableArmMovement, DisableArmMovement, IsArmAtTargetAngle, &ArmState, AngleArgs.Args);
                    MovementControl(EnableBaseMovement, DisableBaseMovement, IsBaseAtTargetAngle, &BaseState, AngleArgs2.Args);
                    if((ArmState == WAITING) && (BaseState == WAITING))
                    {
                        RobotSystemState = DROPING_PIECE;
                    }
                }

                if(RobotSystemState == DROPING_PIECE)
                {
                    Gpio_Pin_Set(GPIOA, GPIO_PIN0);
                    delay(1000U, &timerstatus);

                    if(timerstatus == FREE)
                    {

                        RobotSystemState = RETURNING_HOME;
                        AngleArgs.ByAngleMembers.TargetAngle = TargetPositions[HOME].ArmAngle;
                        AngleArgs2.ByAngleMembers.TargetAngle = TargetPositions[HOME].BaseAngle;
                        if(ArmState == WAITING)
                        {
                            SetDirection(&ByAngle, ARM, AngleArgs.Args);
                            ArmState = READY;
                        }
                        if(BaseState == WAITING)
                        {
                            SetDirection(&ByAngle, BASE, AngleArgs2.Args);
                            BaseState = READY;
                        }
                    }
                }

                if(RobotSystemState == RETURNING_HOME)
                {
                    //Create variable for storing the joint's current state
                    MovementControl(EnableArmMovement, DisableArmMovement, IsArmAtTargetAngle, &ArmState, AngleArgs.Args);
                    MovementControl(EnableBaseMovement, DisableBaseMovement, IsBaseAtTargetAngle, &BaseState, AngleArgs2.Args);
                    if((ArmState == WAITING) && (BaseState == WAITING))
                    {
                        RobotSystemState = WAITING_FOR_PIECE;
                    }
                }
                break;

            case MANUAL:
                
                BaseClockwise();
                EnableBaseMovement();
                BlockingDelay(1000);
                DisableBaseMovement();
                BlockingDelay(1000);
                BaseAntiClockwise();
                EnableBaseMovement();
                BlockingDelay(1000);
                DisableBaseMovement();
                BlockingDelay(1000);


                ArmClockwise();
                EnableArmMovement();
                BlockingDelay(1000);
                DisableArmMovement();
                BlockingDelay(1000);
                ArmAntiClockwise();
                EnableArmMovement();
                BlockingDelay(1000);
                DisableArmMovement();
                BlockingDelay(1000);
                
                break;
                
            case DEBUG:
                TxAngles_t TxData;
                while(1)
                {
                    uint8_t byte;
                    UsartRxByte(USART1, &byte, 1);
                    if(byte == 0b00000001)
                    {
                       TxData.Angles.ArmAngle = GetArmCurrentAngle();
                       TxData.Angles.BaseAngle = GetBaseCurrentAngle();
                       UsartSendByte(USART1,  TxData.TxBytes, 4);
                    }
                }
                break;

        }
        //while(1);
    }
    
    return 0;
}


void delay(uint32_t milis, TimerStatus_t* timerstatus)
{
    if(*timerstatus == FREE)
    {
        *((volatile uint32_t*)(0xE000E014)) = ((milis * 3000000) / 1000);
        *((volatile uint32_t*)(0xE000E010)) |= (1U << 0U);
        *timerstatus = BUSY;
    }
    if(*timerstatus == BUSY)
    {
        if(((*((volatile uint32_t*)(0xE000E010)) & (1U << 16U))) != 0)
        {
            *((volatile uint32_t*)(0xE000E010)) &= ~(1U << 0U);
            *timerstatus = FREE;
        }
    }
    
}


void BlockingDelay(uint32_t milis)
{
        *((volatile uint32_t*)(0xE000E014)) = ((milis * 3000000) / 1000);
        *((volatile uint32_t*)(0xE000E010)) |= (1U << 0U);
        while(!((*((volatile uint32_t*)(0xE000E010)) & (1U << 16U))));
        *((volatile uint32_t*)(0xE000E010)) &= ~(1U << 0U);
}

