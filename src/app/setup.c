/**
 * @brief This file includes the initialization of the target's peripherals
 * @author Alexandro Beltrán
 */

#include "stm32f411.h"

static void UsartInit();
static void I2CInit();
static void SystemClockInit();
static void GpioInit();

void PeripheralsSetup()
{
    SystemClockInit();
    GpioInit();
    UsartInit();
    I2CInit();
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

    /**************   Direction Pins    *******************************/

    /**************    Conveyor Enable Pin    *******************************/

    GPIOx_Config_t ConveyorEnablePin = {0};  
    ConveyorEnablePin.Pin = GPIO_PIN7;
    ConveyorEnablePin.Mode = GENERAL_PURPOSE_OUTPUT_PP_MODE;
    ConveyorEnablePin.OutputSpeed = HIGH_OUTPUT_SPEED;
    Gpio_Init(&ConveyorEnablePin, GPIOA);

    /**************    Conveyor Enable Pin    *******************************/
}
