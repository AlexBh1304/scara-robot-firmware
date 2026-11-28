# 0 "main.c"
# 1 "/home/Alex/BARE_METAL/scara-robot-firmware/examples/stm32f411/master_timer//"
# 0 "<built-in>"
# 0 "<command-line>"
# 1 "main.c"






# 1 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h" 1







# 1 "/usr/lib/gcc/arm-none-eabi/15.2.0/include/stdint.h" 1 3 4
# 9 "/usr/lib/gcc/arm-none-eabi/15.2.0/include/stdint.h" 3 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
# 1 "/usr/arm-none-eabi/include/stdint.h" 1 3 4
# 12 "/usr/arm-none-eabi/include/stdint.h" 3 4
# 1 "/usr/arm-none-eabi/include/machine/_default_types.h" 1 3 4







# 1 "/usr/arm-none-eabi/include/sys/features.h" 1 3 4
# 28 "/usr/arm-none-eabi/include/sys/features.h" 3 4
# 1 "/usr/arm-none-eabi/include/_newlib_version.h" 1 3 4
# 29 "/usr/arm-none-eabi/include/sys/features.h" 2 3 4
# 9 "/usr/arm-none-eabi/include/machine/_default_types.h" 2 3 4
# 41 "/usr/arm-none-eabi/include/machine/_default_types.h" 3 4
typedef signed char __int8_t;

typedef unsigned char __uint8_t;
# 55 "/usr/arm-none-eabi/include/machine/_default_types.h" 3 4
typedef short int __int16_t;

typedef short unsigned int __uint16_t;
# 77 "/usr/arm-none-eabi/include/machine/_default_types.h" 3 4
typedef long int __int32_t;

typedef long unsigned int __uint32_t;
# 103 "/usr/arm-none-eabi/include/machine/_default_types.h" 3 4
typedef long long int __int64_t;

typedef long long unsigned int __uint64_t;
# 134 "/usr/arm-none-eabi/include/machine/_default_types.h" 3 4
typedef signed char __int_least8_t;

typedef unsigned char __uint_least8_t;
# 160 "/usr/arm-none-eabi/include/machine/_default_types.h" 3 4
typedef short int __int_least16_t;

typedef short unsigned int __uint_least16_t;
# 182 "/usr/arm-none-eabi/include/machine/_default_types.h" 3 4
typedef long int __int_least32_t;

typedef long unsigned int __uint_least32_t;
# 200 "/usr/arm-none-eabi/include/machine/_default_types.h" 3 4
typedef long long int __int_least64_t;

typedef long long unsigned int __uint_least64_t;
# 214 "/usr/arm-none-eabi/include/machine/_default_types.h" 3 4
typedef long long int __intmax_t;







typedef long long unsigned int __uintmax_t;







typedef int __intptr_t;

typedef unsigned int __uintptr_t;
# 13 "/usr/arm-none-eabi/include/stdint.h" 2 3 4
# 1 "/usr/arm-none-eabi/include/sys/_intsup.h" 1 3 4
# 35 "/usr/arm-none-eabi/include/sys/_intsup.h" 3 4
       
       
       
       
       
       
       
       
# 190 "/usr/arm-none-eabi/include/sys/_intsup.h" 3 4
       
       
       
       
       
       
       
       
# 14 "/usr/arm-none-eabi/include/stdint.h" 2 3 4
# 1 "/usr/arm-none-eabi/include/sys/_stdint.h" 1 3 4
# 20 "/usr/arm-none-eabi/include/sys/_stdint.h" 3 4
typedef __int8_t int8_t ;



typedef __uint8_t uint8_t ;







typedef __int16_t int16_t ;



typedef __uint16_t uint16_t ;







typedef __int32_t int32_t ;



typedef __uint32_t uint32_t ;







typedef __int64_t int64_t ;



typedef __uint64_t uint64_t ;






typedef __intmax_t intmax_t;




typedef __uintmax_t uintmax_t;




typedef __intptr_t intptr_t;




typedef __uintptr_t uintptr_t;
# 15 "/usr/arm-none-eabi/include/stdint.h" 2 3 4






typedef __int_least8_t int_least8_t;
typedef __uint_least8_t uint_least8_t;




typedef __int_least16_t int_least16_t;
typedef __uint_least16_t uint_least16_t;




typedef __int_least32_t int_least32_t;
typedef __uint_least32_t uint_least32_t;




typedef __int_least64_t int_least64_t;
typedef __uint_least64_t uint_least64_t;
# 51 "/usr/arm-none-eabi/include/stdint.h" 3 4
  typedef int int_fast8_t;
  typedef unsigned int uint_fast8_t;
# 61 "/usr/arm-none-eabi/include/stdint.h" 3 4
  typedef int int_fast16_t;
  typedef unsigned int uint_fast16_t;
# 71 "/usr/arm-none-eabi/include/stdint.h" 3 4
  typedef int int_fast32_t;
  typedef unsigned int uint_fast32_t;
# 81 "/usr/arm-none-eabi/include/stdint.h" 3 4
  typedef long long int int_fast64_t;
  typedef long long unsigned int uint_fast64_t;
# 12 "/usr/lib/gcc/arm-none-eabi/15.2.0/include/stdint.h" 2 3 4
#pragma GCC diagnostic pop
# 9 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h" 2



# 11 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h"
typedef struct
{
    uint32_t MODER;
    uint32_t OTYPER;
    uint32_t OSPEEDR;
    uint32_t PUPDR;
    uint32_t IDR;
    uint32_t ODR;
    uint32_t BSRR;
    uint32_t LCKR;
    uint32_t AFRL;
    uint32_t AFRH;
}GPIO_t;
# 36 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h"
typedef struct
{
    uint32_t CR;
    uint32_t PLLCFGR;
    uint32_t CFGR;
    uint32_t CIR;
    uint32_t AHB1RSTR;
    uint32_t AHB2RSTR;
    uint32_t Reserved1;
    uint32_t Reserved2;
    uint32_t APB1RSTR;
    uint32_t APB2RSTR;
    uint32_t Reserved3;
    uint32_t Reserved4;
    uint32_t AHB1ENR;
    uint32_t AHB2ENR;
    uint32_t Reserved5;
    uint32_t Reserved6;
    uint32_t APB1ENR;
    uint32_t APB2ENR;
    uint32_t Reserved7;
    uint32_t Reserved8;
    uint32_t AHB1LPENR;
    uint32_t AHB2LPENR;
    uint32_t Reserved9;
    uint32_t Reserved10;
    uint32_t APB1LPENR;
    uint32_t APB2LPENR;
    uint32_t Reserved11;
    uint32_t Reserved12;
    uint32_t BDCR;
    uint32_t CSR;
    uint32_t Reserved13;
    uint32_t Reserved14;
    uint32_t SSCGR;
    uint32_t PLLI2SCFGR;
    uint32_t Reserved15;
    uint32_t DCKCFGR;

}RCC_t;





typedef struct
{
    uint32_t SR;
    uint32_t DR;
    uint32_t BRR;
    uint32_t CR1;
    uint32_t CR2;
    uint32_t CR3;
    uint32_t GTPR;
}USART_t;
# 100 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h"
typedef struct
{
    uint32_t CR1;
    uint32_t CR2;
    uint32_t OAR1;
    uint32_t OAR2;
    uint32_t DR;
    uint32_t SR1;
    uint32_t SR2;
    uint32_t CCR;
    uint32_t TRISE;
    uint32_t FLTR;
}I2C_t;
# 156 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h"
typedef struct
{
    uint32_t CR1;
    uint32_t CR2;
    uint32_t SMCR;
    uint32_t DIER;
    uint32_t SR;
    uint32_t EGR;
    uint32_t CCMR1;
    uint32_t CCMR2;
    uint32_t CCER;
    uint32_t CNT;
    uint32_t PSC;
    uint32_t ARR;
    uint32_t RESERVED0;
    uint32_t CCR1;
    uint32_t CCR2;
    uint32_t CCR3;
    uint32_t CCR4;
    uint32_t RESERVED1;
    uint32_t DCR;
    uint32_t DMAR;
    uint32_t TIM2_OR;
}TIM_t;
# 192 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h"
# 1 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/gpio.h" 1
# 21 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/gpio.h"
typedef struct{
 uint8_t Pin;
 uint8_t Mode;
 uint8_t OutputSpeed;
 uint8_t PullOption;
 uint8_t AFOutputType;
    uint8_t AFNumber;
}GPIOx_Config_t;
# 128 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/gpio.h"
void Gpio_Init(GPIOx_Config_t* pGpioConfig, GPIO_t* pGPIO);
void Gpio_Pin_Set(GPIO_t* pGPIO, uint8_t PinNumber);
void Gpio_Pin_Reset(GPIO_t* pGPIO, uint8_t PinNumber);
void Gpio_Pin_Toggle(GPIO_t* pGPIO, uint8_t PinNumber);
# 193 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 1 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/rcc.h" 1
# 31 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/rcc.h"
typedef struct
{
    uint8_t TargetClockSource;

}ClockConfig_t;


void GPIOxClockControl(GPIO_t* pGPIO, uint8_t Action);
void TIMxClockControl(TIM_t* pTIM, uint8_t Action);
void I2CxClockControl(I2C_t* pI2C, uint8_t Action);
void USARTxClockControl(USART_t* pUSART, uint8_t Action);

void ChangeClockSource(ClockConfig_t* clockconfig);
# 194 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 1 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/usart.h" 1






# 1 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h" 1
# 8 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/usart.h" 2

typedef struct
{
    uint8_t DataSize;
    uint8_t Parity;
    uint8_t NoStopBits;
    uint16_t Baudrate;

}USART_Config;





void USARTInit(USART_t* pUSART, USART_Config* pConfig);

void UsartSendByte(USART_t* pUSART, uint8_t* byte, uint8_t amount);

void UsartRxByte(USART_t* pUSART, uint8_t* byte, uint8_t amount);

uint8_t UsartFlagStatus(uint8_t usartflag,USART_t* pUSART);
# 195 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 1 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/tim.h" 1
# 26 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/tim.h"
typedef struct{
 uint16_t ARR;
 uint16_t PSC;
 uint16_t TimerMode;
 uint16_t CCRx;
    uint8_t TimerxChannelx;
    uint8_t TimerOutput;
    uint16_t OutputPinNumber;
    uint16_t AFNumber;
    GPIO_t* OutputPinPort;
}Timer_Config;

void TimInit(TIM_t* TIMx, Timer_Config* pTimConfig);
void TIMxEnableCounter(TIM_t* TIMx);
void TIMxDisableCounter(TIM_t* TIMx);
void TIMxSetPSC(TIM_t* TIMx, uint32_t PSC);
void TIMxSetARR(TIM_t* TIMx, uint32_t ARR);
uint8_t TimFlagStatus(TIM_t* TIMx, uint8_t FlagMask);
void TimClearFlag(TIM_t* TIMx, uint8_t FlagMask);
void TimInterruptEnable(TIM_t* TIMx, uint8_t InterruptName);
# 196 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 1 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/i2c.h" 1
# 9 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/common/i2c.h"
typedef struct
{
    uint8_t SCL_AFNumber;
    uint8_t SCL_PinNumber;
    GPIO_t* SCL_PinPort;
    uint8_t SDA_AFNumber;
    uint8_t SDA_PinNumber;
    GPIO_t* SDA_PinPort;
    uint8_t PullUp;
    uint8_t I2C_Mode;
}I2C_Config_t;

void I2Cx_Init(I2C_t* I2Cx, I2C_Config_t* I2C_Config);
void GenerateStartCondition(I2C_t* I2Cx);
void GenerateStopCondition(I2C_t* I2Cx);
void MasterSendAddress(I2C_t* I2Cx, uint8_t deviceAddress, uint8_t Mode);
void MasterSendData(I2C_t* I2Cx, uint8_t* data);
void MasterReadData(I2C_t* I2Cx, uint8_t* data, uint8_t amount);
# 197 "/home/Alex/BARE_METAL/scara-robot-firmware/drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 8 "main.c" 2
void TIMER_INIT2();
void TIMER_INIT3();
void TIMER_INIT4();
void TIMER_INIT5();





int main()
{


    ((RCC_t*)(0x40023800))->CR |= (1 << 16);
    while(!(((RCC_t*)(0x40023800))->CR &(1 << 17)));
    ((RCC_t*)(0x40023800))->CFGR |= (0b01);
    TIMER_INIT2();
    TIMER_INIT4();
    TIMER_INIT5();
    TIMER_INIT3();

    while(!(TIM5->SR & (0b1)))
    {

        if((TIM5->CNT >= 0) && (TIM5->CNT <= 400))
        {
            ((TIM_t*)(0x40000400))->PSC = 350 * 8;
        }
        else if ((TIM5->CNT >= 401) && (TIM5->CNT <= 800))
        {
            ((TIM_t*)(0x40000400))->PSC = 350 * 4;
        }
        else if ((TIM5->CNT >= 801) && (TIM5->CNT <= 1200))
        {
            ((TIM_t*)(0x40000400))->PSC = 350 * 2;
        }
        else if ((TIM5->CNT >= 1201) && (TIM5->CNT <= 2000))
        {
            ((TIM_t*)(0x40000400))->PSC = 350;
        }
        else if ((TIM5->CNT >= 2001) && (TIM5->CNT <= 2400))
        {
            ((TIM_t*)(0x40000400))->PSC = 350 * 2;
        }
        else if ((TIM5->CNT >= 2401) && (TIM5->CNT <= 2800))
        {
            ((TIM_t*)(0x40000400))->PSC = 350 * 4;
        }
        else if ((TIM5->CNT >= 2801) && (TIM5->CNT <= 3200))
        {
            ((TIM_t*)(0x40000400))->PSC = 350 * 8;
        }

    }

    ((TIM_t*)(0x40000400))->CR1 &= ~(0b1);


    while(1);
    return 0;
}
void TIMER_INIT3()
{

    TIMxClockControl(((TIM_t*)(0x40000400)), 1);

    GPIOx_Config_t timerPin;
    timerPin.Pin = ((uint8_t)(0x06));
 timerPin.Mode = (0b0010);
 timerPin.OutputSpeed = (0b11);
    timerPin.AFOutputType = 0;
    timerPin.AFNumber = ((uint8_t)(0b0010));



    Gpio_Init(&timerPin, ((GPIO_t*)0x40020000));


    ((TIM_t*)(0x40000400))->PSC = 780;


    ((TIM_t*)(0x40000400))->ARR = 9;


    ((TIM_t*)(0x40000400))->CCR1 = 5;


    ((TIM_t*)(0x40000400))->CCMR1 |= (0b110 << 4);


    ((TIM_t*)(0x40000400))->CCMR1 |= (0b1 << 3);


    ((TIM_t*)(0x40000400))->CR1 |= (0b1 << 7);


    ((TIM_t*)(0x40000400))->EGR |= (0b1);


    ((TIM_t*)(0x40000400))->CCER |= (0b1);


    ((TIM_t*)(0x40000400))->CR2 |= (0b010 << 4);


    ((TIM_t*)(0x40000400))->CR1 |= (0b1);



}
void TIMER_INIT2()
{

    TIMxClockControl(((TIM_t*)(0x40000000)), 1);

    GPIOx_Config_t timerPin;
    timerPin.Pin = ((uint8_t)(0x00));
 timerPin.Mode = (0b0010);
 timerPin.OutputSpeed = (0b11);
    timerPin.AFOutputType = 0;
    timerPin.AFNumber = ((uint8_t)(0b0001));



    Gpio_Init(&timerPin, ((GPIO_t*)0x40020000));


    ((TIM_t*)(0x40000000))->PSC = 0;


    ((TIM_t*)(0x40000000))->ARR = 3;


    ((TIM_t*)(0x40000000))->CCR1 = 2;


    ((TIM_t*)(0x40000000))->CCMR1 |= (0b110 << 4);


    ((TIM_t*)(0x40000000))->CCMR1 |= (0b1 << 3);


    ((TIM_t*)(0x40000000))->CR1 |= (0b1 << 7);


    ((TIM_t*)(0x40000000))->SMCR |= ((0b010 << 4) | (0b111));


    ((TIM_t*)(0x40000000))->EGR |= (0b1);


    ((TIM_t*)(0x40000000))->CCER |= (0b1);




    ((TIM_t*)(0x40000000))->CR1 |= (0b1);


}

void TIMER_INIT4()
{

    TIMxClockControl(((TIM_t*)(0x40000800)), 1);

    GPIOx_Config_t timerPin;
    timerPin.Pin = ((uint8_t)(0x09));
 timerPin.Mode = (0b0010);
 timerPin.OutputSpeed = (0b11);
    timerPin.AFOutputType = 0;
    timerPin.AFNumber = ((uint8_t)(0b0010));



    Gpio_Init(&timerPin, ((GPIO_t*)0x40020400));


    ((TIM_t*)(0x40000800))->PSC = 0;


    ((TIM_t*)(0x40000800))->ARR = 7;


    ((TIM_t*)(0x40000800))->CCR4 = 4;


    ((TIM_t*)(0x40000800))->CCMR2 |= (0b110 << 12);


    ((TIM_t*)(0x40000800))->CCMR2 |= (0b1 << 11);


    ((TIM_t*)(0x40000800))->CR1 |= (0b1 << 7);


    ((TIM_t*)(0x40000800))->SMCR |= ((0b010 << 4) | (0b111));


    ((TIM_t*)(0x40000800))->EGR |= (0b1);


    ((TIM_t*)(0x40000800))->CCER |= (0b1 << 12);


    ((TIM_t*)(0x40000800))->CR1 |= (0b1);


}
void TIMER_INIT5()
{

    TIMxClockControl(TIM5, 1);

    GPIOx_Config_t timerPin;
    timerPin.Pin = ((uint8_t)(0x01));
 timerPin.Mode = (0b0010);
 timerPin.OutputSpeed = (0b11);
    timerPin.AFOutputType = 0;
    timerPin.AFNumber = ((uint8_t)(0b0010));



    Gpio_Init(&timerPin, ((GPIO_t*)0x40020000));


    TIM5->PSC = 0;


    TIM5->ARR = 3200 - 1;


    TIM5->CCR2 = 1600;


    TIM5->CCMR1 |= (0b110 << 12);


    TIM5->CCMR1 |= (0b1 << 11);


    TIM5->CR1 |= (0b1 << 7);


    TIM5->SMCR |= ((0b001 << 4) | (0b111));


    TIM5->EGR |= (0b1);


    TIM5->CCER |= (0b1 << 4);


    TIM5->SR &= ~(0b1);

    TIM5->CR1 |= (0b1);



}
