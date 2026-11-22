#include "stm32f411.h"
#include "as5600.h"
#define ARM_FRECUENCY 4300

#define TOLERANCE 10
#define ARM 0
#define BASE 1


void MapValues(uint16_t* Value, uint8_t joint);
void GPIO_INIT();
void USART_INIT();
int main()
{
   
    ClockConfig_t clockconfig;
    clockconfig.TargetClockSource = HSE;
    ChangeClockSource(&clockconfig);

    USART_INIT();
    GPIO_INIT();
    I2C_Config_t I2C_Config = {0};
    
    I2C_Config.SCL_AFNumber = AF04;
    I2C_Config.SCL_PinNumber = GPIO_PIN10;
    I2C_Config.SCL_PinPort = GPIOB;
    I2C_Config.SDA_AFNumber = AF09;
    I2C_Config.SDA_PinNumber = GPIO_PIN3;
    I2C_Config.SDA_PinPort = GPIOB;
    I2C_Config.PullUp = DISABLE;
    I2C_Config.I2C_Mode = I2C_STANDARD_MODE;
    
    I2Cx_Init(I2C2, &I2C_Config);

    I2C_Config_t I2C_Config1 = {0};
    
    I2C_Config1.SCL_AFNumber = AF04;
    I2C_Config1.SCL_PinNumber = GPIO_PIN6;
    I2C_Config1.SCL_PinPort = GPIOB;
    I2C_Config1.SDA_AFNumber = AF04;
    I2C_Config1.SDA_PinNumber = GPIO_PIN7;
    I2C_Config1.SDA_PinPort = GPIOB;
    I2C_Config1.PullUp = DISABLE;
    I2C_Config1.I2C_Mode = I2C_STANDARD_MODE;
    
    I2Cx_Init(I2C1, &I2C_Config1);

    Timer_Config pTimConfig1;

    pTimConfig1.ARR = 9999;
    pTimConfig1.PSC = 1;
    pTimConfig1.TimerMode = PWM;
    pTimConfig1.CCRx = 5000;
    pTimConfig1.TimerxChannelx = TimerxChannel1 ;
    pTimConfig1.TimerOutput = ENABLE;
    pTimConfig1.OutputPinNumber = GPIO_PIN6;
    pTimConfig1.AFNumber = AF02;
    pTimConfig1.OutputPinPort = GPIOA;

    TimInit(TIM3, &pTimConfig1);
   


    Timer_Config pTimConfig;

    pTimConfig.ARR = 3999;
    pTimConfig.PSC = 1;
    pTimConfig.TimerMode = PWM;
    pTimConfig.CCRx = (ARM_FRECUENCY / 2);
    pTimConfig.TimerxChannelx = TimerxChannel4;
    pTimConfig.TimerOutput = ENABLE;
    pTimConfig.OutputPinNumber = GPIO_PIN3;
    pTimConfig.AFNumber = AF01;
    pTimConfig.OutputPinPort = GPIOA;
    TimInit(TIM2, &pTimConfig);
    typedef union
    {
        uint8_t RxBytes[4];
        uint16_t TargetAngles[2];
    }RxUsart_t;

    typedef union
    {
        uint8_t TxBytes[4];
        uint16_t CurrentAngles[2];
    }TxUsart_t;

    TxUsart_t TxUsart;
    RxUsart_t RxUsart;
    float d1;
    float d2;
    typedef enum
    {
        MOVING,
        FINISHED
    }States_t;

    typedef struct
    {
        uint16_t ArmAngle;
        uint16_t BaseAngle;
    }Positions_t;

    Positions_t positions[6];
    positions[0].ArmAngle = 982;
    positions[0].BaseAngle = 687; 

    positions[1].ArmAngle = 799;
    positions[1].BaseAngle = 124; 

    positions[2].ArmAngle = 687;
    positions[2].BaseAngle = 924; 

    positions[3].ArmAngle = 814;
    positions[3].BaseAngle = 1430; 

    positions[4].ArmAngle = 1020;
    positions[4].BaseAngle = 1535; 

    positions[5].ArmAngle = 1876;
    positions[5].BaseAngle = 1417; 

    uint8_t option = 0;
    while(1)
    {
        UsartRxByte(USART1, &option, 1);
        States_t arm_current_state;
        States_t base_current_state;

        //Init travel

        AS5600_GetRawAngle(I2C1, &TxUsart.CurrentAngles[0]);
        AS5600_GetRawAngle(I2C2, &TxUsart.CurrentAngles[1]);
        
        MapValues(&TxUsart.CurrentAngles[0], BASE);       
        MapValues(&TxUsart.CurrentAngles[1], ARM);       

        if(positions[option].BaseAngle <= TxUsart.CurrentAngles[0])
        {
            Gpio_Pin_Set(GPIOB, GPIO_PIN12);
        }
        else
        {
            Gpio_Pin_Reset(GPIOB, GPIO_PIN12);
        }

        if(positions[option].ArmAngle <= TxUsart.CurrentAngles[1])
        {
            Gpio_Pin_Set(GPIOB, GPIO_PIN13);
        }
        else
        {
            Gpio_Pin_Reset(GPIOB, GPIO_PIN13);
        }


        if(TxUsart.CurrentAngles[0] > positions[option].BaseAngle)
        {
            d1 = TxUsart.CurrentAngles[0] - positions[option].BaseAngle;
        }
        else
        {
            d1 = positions[option].BaseAngle - TxUsart.CurrentAngles[0];
        }

        if(TxUsart.CurrentAngles[1] > positions[option].ArmAngle)
        {
            d2 = TxUsart.CurrentAngles[1] - positions[option].ArmAngle;
        }
        else
        {
            d2 = positions[option].ArmAngle - TxUsart.CurrentAngles[1];
        }

        TIMxSetARR(TIM2, ARM_FRECUENCY);
        TIMxSetARR(TIM3, 9999);
        float Factor; 
                
        TIMxEnableCounter(TIM3);
        TIMxEnableCounter(TIM2);
        base_current_state = MOVING;
        arm_current_state = MOVING;
        do
        {
            //Base
            AS5600_GetRawAngle(I2C1, &TxUsart.CurrentAngles[0]);
            MapValues(&TxUsart.CurrentAngles[0], BASE);       

            AS5600_GetRawAngle(I2C2, &TxUsart.CurrentAngles[1]);
            MapValues(&TxUsart.CurrentAngles[1], ARM);       

            UsartSendByte(USART1, &TxUsart.TxBytes[0], 4);
            if((TxUsart.CurrentAngles[0] >= positions[option].BaseAngle - 5) && (TxUsart.CurrentAngles[0] <= positions[option].BaseAngle + 5))
            {
                base_current_state = FINISHED;
                TIMxDisableCounter(TIM3);
            }
            if((TxUsart.CurrentAngles[1] >= positions[option].ArmAngle- 5) && (TxUsart.CurrentAngles[1] <=positions[option].ArmAngle + 5))
            {
                arm_current_state = FINISHED;
                TIMxDisableCounter(TIM2);
            }
        }while(((base_current_state != FINISHED) || (arm_current_state != FINISHED)));


        AS5600_GetRawAngle(I2C1, &TxUsart.CurrentAngles[0]);
        AS5600_GetRawAngle(I2C2, &TxUsart.CurrentAngles[1]);
        
        MapValues(&TxUsart.CurrentAngles[0], BASE);       
        MapValues(&TxUsart.CurrentAngles[1], ARM);       

        if(positions[0].BaseAngle <= TxUsart.CurrentAngles[0])
        {
            Gpio_Pin_Set(GPIOB, GPIO_PIN12);
        }
        else
        {
            Gpio_Pin_Reset(GPIOB, GPIO_PIN12);
        }

        if(positions[0].ArmAngle <= TxUsart.CurrentAngles[1])
        {
            Gpio_Pin_Set(GPIOB, GPIO_PIN13);
        }
        else
        {
            Gpio_Pin_Reset(GPIOB, GPIO_PIN13);
        }


        if(TxUsart.CurrentAngles[0] > positions[0].BaseAngle)
        {
            d1 = TxUsart.CurrentAngles[0] - positions[0].BaseAngle;
        }
        else
        {
            d1 = positions[0].BaseAngle - TxUsart.CurrentAngles[0];
        }

        if(TxUsart.CurrentAngles[1] > positions[0].ArmAngle)
        {
            d2 = TxUsart.CurrentAngles[1] - positions[0].ArmAngle;
        }
        else
        {
            d2 = positions[0].ArmAngle - TxUsart.CurrentAngles[1];
        }

        TIMxSetARR(TIM2, ARM_FRECUENCY);
        TIMxSetARR(TIM3, 9999);
                
        TIMxEnableCounter(TIM3);
        TIMxEnableCounter(TIM2);
        base_current_state = MOVING;
        arm_current_state = MOVING;
        do
        {
            //Base
            AS5600_GetRawAngle(I2C1, &TxUsart.CurrentAngles[0]);
            MapValues(&TxUsart.CurrentAngles[0], BASE);       

            AS5600_GetRawAngle(I2C2, &TxUsart.CurrentAngles[1]);
            MapValues(&TxUsart.CurrentAngles[1], ARM);       

            UsartSendByte(USART1, &TxUsart.TxBytes[0], 4);
            if((TxUsart.CurrentAngles[0] >= positions[0].BaseAngle - 5) && (TxUsart.CurrentAngles[0] <= positions[0].BaseAngle + 5))
            {
                base_current_state = FINISHED;
                TIMxDisableCounter(TIM3);
            }
            if((TxUsart.CurrentAngles[1] >= positions[0].ArmAngle- 5) && (TxUsart.CurrentAngles[1] <=positions[0].ArmAngle + 5))
            {
                arm_current_state = FINISHED;
                TIMxDisableCounter(TIM2);
            }
        }while(((base_current_state != FINISHED) || (arm_current_state != FINISHED)));

    }
    while(1);
    return 0;
}


void USART_INIT()
{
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

void GPIO_INIT()
{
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
}

void MapValues(uint16_t* Value, uint8_t joint)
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
