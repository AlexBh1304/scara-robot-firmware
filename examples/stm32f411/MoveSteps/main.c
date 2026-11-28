#include "stm32f411.h"
void setup();

//#define MAX_STEPS   20000
#define MAX_STEPS   2000
#define ARM_ARR     (20)
#define ARM_CCR     (ARM_ARR / 2)
#define BASE_ARR     (20)
#define BASE_CCR     (BASE_ARR / 2)
#define ZAXIS_ARR     (10)
#define ZAXIS_CCR     (ZAXIS_ARR / 2)


#define BASE_TIMER  TIM4
#define ARM_TIMER   TIM2
#define Z_AXIS_TIMER   TIM5
//this is not the max frecuency, if you want to get a higher frecuency, lower this number, if you want a lower one do otherwise
#define MAX_FRECUENCY   350


typedef enum
{
    BASE = 1,
    ARM, 
    Z_AXIS
}Joints;

#define CLOCKWISE  1
void SetBaseDirection(uint8_t Direction);
void SetArmDirection(uint8_t Direction);
void SetZAxisDirection(uint8_t Direction);

void GenerateNSteps(TIM_t* pTimer);
int main()
{
    Joints TargetJoint;
    setup();
    uint8_t byte;
    uint8_t direction;
    while(1)
    {
        UsartRxByte(USART1, &byte, 1);

        TargetJoint = ((byte >> 1 ) & 0b11);
        direction = (byte & 0b1);
        switch(TargetJoint)
        {
            case BASE:
                //Set direction
                SetBaseDirection(direction);
                //Generate N amount of pulses in that timer?
                GenerateNSteps(BASE_TIMER);
                break;
            case ARM:
                //Set direction
                SetArmDirection(direction);
                //Generate N amount of pulses in that timer?
                GenerateNSteps(ARM_TIMER);
                
                break;
            case Z_AXIS:
                //Set direction
                SetZAxisDirection(direction);
                //Generate N amount of pulses in that timer?
                GenerateNSteps(Z_AXIS_TIMER);
                break;
        }
    }
    TIM_t* pTimer2 = TIM2;
    TIM9_t* pTimer9 = TIM9;
    TIM_t* pTimer4 = TIM4;
    TIM_t* pTimer5 = TIM5;
    TIM_t* pTimer3 = TIM3;

    while(1);
    return 0;
}

void setup()
{
    //Change clock to hse 25mhz
    ClockConfig_t clockconfig;
    clockconfig.TargetClockSource = HSE;
    ChangeClockSource(&clockconfig);
    
    //TIM3 Base 
    //TIM2 Arm
    //TIM5 Z axis
    //TIM4 master timer
    //TIM9  Counter for master timer
    Timer_Config MasterTimer = {0};
    MasterTimer.ARR = 1;
    MasterTimer.PSC = 100;
    MasterTimer.TimerMode = PWM;
    MasterTimer.CCRx = 1;
    MasterTimer.TimerxChannelx = TimerxChannel1;
    MasterTimer.TimerOutput = ENABLE;
    MasterTimer.OutputPinNumber = GPIO_PIN6;
    MasterTimer.AFNumber = AF02;
    MasterTimer.OutputPinPort = GPIOA;
    MasterTimer.MMS = MMS_UPDATE; 
    TimInit(TIM3, &MasterTimer);

    Timer_Config BaseTimer = {0};
    BaseTimer.ARR = BASE_ARR;
    BaseTimer.PSC = 1;
    BaseTimer.TimerMode = PWM;
    BaseTimer.CCRx = BASE_CCR;
    BaseTimer.TimerxChannelx = TimerxChannel3;
    BaseTimer.TimerOutput = ENABLE;
    BaseTimer.OutputPinNumber = GPIO_PIN8;
    BaseTimer.AFNumber = AF02;
    BaseTimer.OutputPinPort = GPIOB;
    BaseTimer.Trigger = ITR2;
    BaseTimer.SMS = SMS_EXTERNAL_CLK;
    TimInit(TIM4, &BaseTimer);


    Timer_Config ArmTimer = {0};
    ArmTimer.ARR = ARM_ARR;
    ArmTimer.PSC = 1;
    ArmTimer.TimerMode = PWM;
    ArmTimer.CCRx = ARM_CCR;
    ArmTimer.TimerxChannelx = TimerxChannel4;
    ArmTimer.TimerOutput = ENABLE;
    ArmTimer.OutputPinNumber = GPIO_PIN3;
    ArmTimer.AFNumber = AF01;
    ArmTimer.OutputPinPort = GPIOA;
    ArmTimer.Trigger = ITR2;
    ArmTimer.SMS = SMS_EXTERNAL_CLK;
    TimInit(TIM2, &ArmTimer);

    Timer_Config ZTimer = {0};
    ZTimer.ARR = ZAXIS_ARR;
    ZTimer.PSC = 1;
    ZTimer.TimerMode = PWM;
    ZTimer.CCRx = ZAXIS_CCR;
    ZTimer.TimerxChannelx = TimerxChannel2;
    ZTimer.TimerOutput = ENABLE;
    ZTimer.OutputPinNumber = GPIO_PIN1;
    ZTimer.AFNumber = AF02;
    ZTimer.OutputPinPort = GPIOA;
    ZTimer.Trigger = ITR1;
    ZTimer.SMS = SMS_EXTERNAL_CLK;
    TimInit(TIM5, &ZTimer);

    RCC->APB2ENR |= (1 << 16);
    TIM9->ARR = MAX_STEPS;
    TIM9->PSC = 1;
    TIM9->SMCR |= ((ITR1 << 4) | (SMS_EXTERNAL_CLK) );
    //ARPE CR1 Auto reload preload enable
    TIM9->CR1 |= (0b1 << 7);
    //EGR UG bit Update generation
    TIM9->EGR |= (0b1);
    TIM9->SR &= ~(0b1UL);

    GPIOx_Config_t dir_pin_base = {0};  
    dir_pin_base.Pin = GPIO_PIN12;
    dir_pin_base.Mode = GENERAL_PURPOSE_OUTPUT_PP_MODE;
    dir_pin_base.OutputSpeed = HIGH_OUTPUT_SPEED;
    Gpio_Init(&dir_pin_base,GPIOB);

    GPIOx_Config_t dir_pin_arm = {0};  
    dir_pin_arm.Pin = GPIO_PIN13;
    dir_pin_arm.Mode = GENERAL_PURPOSE_OUTPUT_PP_MODE;
    dir_pin_arm.OutputSpeed = HIGH_OUTPUT_SPEED;
    Gpio_Init(&dir_pin_arm,GPIOB);

    GPIOx_Config_t dir_pin_zaxis = {0};  
    dir_pin_zaxis.Pin = GPIO_PIN14;
    dir_pin_zaxis.Mode = GENERAL_PURPOSE_OUTPUT_PP_MODE;
    dir_pin_zaxis.OutputSpeed = HIGH_OUTPUT_SPEED;
    Gpio_Init(&dir_pin_zaxis,GPIOB);

    USART_Config usartconfig;

    USARTxClockControl(USART1, ENABLE);

    GPIOx_Config_t txconfig;
    txconfig.AFNumber = AF07;
    txconfig.Pin = GPIO_PIN9;
    txconfig.Mode = ALTERNATE_FUNCTION_MODE;             

    Gpio_Init(&txconfig,GPIOA);

    GPIOx_Config_t rxconfig;
    rxconfig.AFNumber = AF07;
    rxconfig.Pin = GPIO_PIN10;
    rxconfig.Mode = ALTERNATE_FUNCTION_MODE;             
 
    Gpio_Init(&rxconfig,GPIOA);

    USARTInit(USART1, &usartconfig);


}





void SetBaseDirection(uint8_t Direction)
{
    if(Direction == CLOCKWISE)
    {
        Gpio_Pin_Reset(GPIOB, GPIO_PIN12);
    }
    else
    {
        Gpio_Pin_Set(GPIOB, GPIO_PIN12);
    }
}

void SetArmDirection(uint8_t Direction)
{
    if(Direction == CLOCKWISE)
    {
        Gpio_Pin_Reset(GPIOB, GPIO_PIN13);
    }
    else
    {
        Gpio_Pin_Set(GPIOB, GPIO_PIN13);
    }
}

void SetZAxisDirection(uint8_t Direction)
{
    if(Direction == CLOCKWISE)
    {
        Gpio_Pin_Set(GPIOB, GPIO_PIN14);
    }
    else
    {
        Gpio_Pin_Reset(GPIOB, GPIO_PIN14);
    }
}

void GenerateNSteps(TIM_t* pTimer)
{
    TIMxEnableCounter(pTimer);

    TIM9->ARR = MAX_STEPS;
    TIM9->EGR |= (0b1);
    TIM9->SR &= ~(0b1UL);
    TIM9->CR1 |= (0b1UL);
    TIM9->CNT = 0;
    TIMxEnableCounter(TIM3);
    while(!(TIM9->SR & (0b1UL)));
    TIMxDisableCounter(pTimer);
    TIMxDisableCounter(TIM3);
}

