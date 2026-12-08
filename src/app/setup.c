/**
 * @brief This file includes the initialization of the target's peripherals
 * @author Alexandro Beltrán
 */

#include "stm32f411.h"

static void UsartInit();
static void I2CInit();
static void SystemClockInit();
static void GpioInit();
static void TimerInit();


#define BASE_ARR (2000)
#define BASE_CCR (BASE_ARR / 2)
#define ARM_ARR  (2000)
#define ARM_CCR  (ARM_ARR / 2)
#define ZAXIS_ARR (2000)
#define ZAXIS_CCR (ZAXIS_ARR / 2)

void PeripheralsSetup()
{
    SystemClockInit();
    GpioInit();
    UsartInit();
    I2CInit();
    TimerInit();
}

static void UsartInit()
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

static void I2CInit()
{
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


    I2C_Config_t I2C2_Config = {0};
    I2C2_Config.SCL_AFNumber = AF04;
    I2C2_Config.SCL_PinNumber = GPIO_PIN10;
    I2C2_Config.SCL_PinPort = GPIOB;
    I2C2_Config.SDA_AFNumber = AF09;
    I2C2_Config.SDA_PinNumber = GPIO_PIN3;
    I2C2_Config.SDA_PinPort = GPIOB;
    I2C2_Config.PullUp = DISABLE;
    I2C2_Config.I2C_Mode = I2C_STANDARD_MODE;
    
    I2Cx_Init(I2C2, &I2C2_Config);
}

static void SystemClockInit()
{
    ClockConfig_t clockconfig;
    clockconfig.TargetClockSource = HSE;
    ChangeClockSource(&clockconfig);
}

static void GpioInit()
{
    /**************   Direction Pins    *******************************/
    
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


    /**************   Direction Pins    *******************************/

    /**************    Conveyor Enable Pin    *******************************/

    GPIOx_Config_t ConveyorEnablePin = {0};  
    ConveyorEnablePin.Pin = GPIO_PIN7;
    ConveyorEnablePin.Mode = GENERAL_PURPOSE_OUTPUT_PP_MODE;
    ConveyorEnablePin.OutputSpeed = HIGH_OUTPUT_SPEED;
    Gpio_Init(&ConveyorEnablePin, GPIOA);

    /**************    Conveyor Enable Pin    *******************************/

    /**************    Electro magnet       *******************************/

    GPIOx_Config_t ElectroMagnet = {0};  
    ElectroMagnet.Pin = GPIO_PIN0;
    ElectroMagnet.Mode = GENERAL_PURPOSE_OUTPUT_PP_MODE;
    ElectroMagnet.OutputSpeed = HIGH_OUTPUT_SPEED;
    Gpio_Init(&ElectroMagnet, GPIOA);

    /**************    Conveyor Enable Pin    *******************************/

}

static void TimerInit()
{
    //Timer_Config MasterTimer = {0};
    //MasterTimer.ARR = 1;
    //MasterTimer.PSC = 100;
    //MasterTimer.TimerMode = PWM;
    //MasterTimer.CCRx = 1;
    //MasterTimer.TimerxChannelx = TimerxChannel1;
    //MasterTimer.TimerOutput = ENABLE;
    //MasterTimer.OutputPinNumber = GPIO_PIN6;
    //MasterTimer.AFNumber = AF02;
    //MasterTimer.OutputPinPort = GPIOA;
    //MasterTimer.MMS = MMS_UPDATE; 
    //TimInit(TIM3, &MasterTimer);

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
    //BaseTimer.Trigger = ITR2;
    //BaseTimer.SMS = SMS_EXTERNAL_CLK;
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
    //ArmTimer.Trigger = ITR2;
    //ArmTimer.SMS = SMS_EXTERNAL_CLK;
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
    //ZTimer.Trigger = ITR1;
    //ZTimer.SMS = SMS_EXTERNAL_CLK;
    TimInit(TIM5, &ZTimer);

}
