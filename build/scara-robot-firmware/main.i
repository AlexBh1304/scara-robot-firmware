# 0 "src/app/main.c"
# 1 "/home/Alex/BARE_METAL/scara-robot-firmware//"
# 0 "<built-in>"
# 0 "<command-line>"
# 1 "src/app/main.c"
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
# 2 "src/app/main.c" 2

# 1 "./drivers/stm32f411_drivers/inc/stm32f411.h" 1
# 11 "./drivers/stm32f411_drivers/inc/stm32f411.h"

# 11 "./drivers/stm32f411_drivers/inc/stm32f411.h"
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
# 36 "./drivers/stm32f411_drivers/inc/stm32f411.h"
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
# 100 "./drivers/stm32f411_drivers/inc/stm32f411.h"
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
# 156 "./drivers/stm32f411_drivers/inc/stm32f411.h"
typedef struct{
 volatile uint32_t CR1;
 volatile uint32_t CR2;
 volatile uint32_t SMCR;
 volatile uint32_t DIER;
 volatile uint32_t SR;
 volatile uint32_t EGR;
 volatile uint32_t CCMR1;
 volatile uint32_t CCMR2;
 volatile uint32_t CCER;
 volatile uint32_t CNT;
 volatile uint32_t PSC;
 volatile uint32_t ARR;
 volatile uint32_t RCR;
 volatile uint32_t CCR1;
 volatile uint32_t CCR2;
 volatile uint32_t CCR3;
 volatile uint32_t CCR4;
 volatile uint32_t BDTR;
 volatile uint32_t DCR;
 volatile uint32_t DMAR;
}TIM_t;
# 190 "./drivers/stm32f411_drivers/inc/stm32f411.h"
typedef struct{
 volatile uint32_t CR1;
 volatile uint32_t RESERVED1;
 volatile uint32_t SMCR;
 volatile uint32_t DIER;
 volatile uint32_t SR;
 volatile uint32_t EGR;
 volatile uint32_t CCMR1;
 volatile uint32_t RESERVED2;
 volatile uint32_t CCER;
 volatile uint32_t CNT;
 volatile uint32_t PSC;
 volatile uint32_t ARR;
 volatile uint32_t RESERVED3;
 volatile uint32_t CCR1;
 volatile uint32_t CCR2;
}TIM9_t;




typedef struct{
 volatile uint32_t CR1;
 volatile uint32_t RESERVED1;
 volatile uint32_t SMCR;
 volatile uint32_t DIER;
 volatile uint32_t SR;
 volatile uint32_t EGR;
 volatile uint32_t CCMR1;
 volatile uint32_t RESERVED2;
 volatile uint32_t CCER;
 volatile uint32_t CNT;
 volatile uint32_t PSC;
 volatile uint32_t ARR;
 volatile uint32_t RESERVED3;
 volatile uint32_t CCR1;
}TIM_10_11_t;
# 237 "./drivers/stm32f411_drivers/inc/stm32f411.h"
# 1 "./drivers/common/gpio.h" 1
# 21 "./drivers/common/gpio.h"
typedef struct{
 uint8_t Pin;
 uint8_t Mode;
 uint8_t OutputSpeed;
 uint8_t PullOption;
 uint8_t AFOutputType;
    uint8_t AFNumber;
}GPIOx_Config_t;
# 128 "./drivers/common/gpio.h"
void Gpio_Init(GPIOx_Config_t* pGpioConfig, GPIO_t* pGPIO);
void Gpio_Pin_Set(GPIO_t* pGPIO, uint8_t PinNumber);
void Gpio_Pin_Reset(GPIO_t* pGPIO, uint8_t PinNumber);
void Gpio_Pin_Toggle(GPIO_t* pGPIO, uint8_t PinNumber);
# 238 "./drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 1 "./drivers/common/rcc.h" 1
# 31 "./drivers/common/rcc.h"
typedef struct
{
    uint8_t TargetClockSource;

}ClockConfig_t;


void GPIOxClockControl(GPIO_t* pGPIO, uint8_t Action);
void TIMxClockControl(TIM_t* pTIM, uint8_t Action);
void I2CxClockControl(I2C_t* pI2C, uint8_t Action);
void USARTxClockControl(USART_t* pUSART, uint8_t Action);

void ChangeClockSource(ClockConfig_t* clockconfig);
# 239 "./drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 1 "./drivers/common/usart.h" 1






# 1 "./drivers/stm32f411_drivers/inc/stm32f411.h" 1
# 8 "./drivers/common/usart.h" 2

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
# 240 "./drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 1 "./drivers/common/tim.h" 1
# 26 "./drivers/common/tim.h"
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
    uint8_t MMS;
    uint8_t Trigger;
    uint8_t SMS;
}Timer_Config;

void TimInit(TIM_t* TIMx, Timer_Config* pTimConfig);
void TIMxEnableCounter(TIM_t* TIMx);
void TIMxDisableCounter(TIM_t* TIMx);
void TIMxSetPSC(TIM_t* TIMx, uint32_t PSC);
void TIMxSetARR(TIM_t* TIMx, uint32_t ARR);
uint8_t TimFlagStatus(TIM_t* TIMx, uint8_t FlagMask);
void TimClearFlag(TIM_t* TIMx, uint8_t FlagMask);
void TimInterruptEnable(TIM_t* TIMx, uint8_t InterruptName);
# 241 "./drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 1 "./drivers/common/i2c.h" 1
# 9 "./drivers/common/i2c.h"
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
# 242 "./drivers/stm32f411_drivers/inc/stm32f411.h" 2
# 4 "src/app/main.c" 2

# 1 "./src/conveyor-control/conveyor-control.h" 1






void ConveyorControl(void (*pFirstOperation)(void), void (*pCondition)(void), void (*pSecondOperation)(void));
# 6 "src/app/main.c" 2
# 1 "./src/classify-color/classify-color.h" 1



# 1 "./libs/tcs34725/tcs34725.h" 1






typedef struct
{
    uint16_t ClearData;
    uint16_t RedData;
    uint16_t GreenData;
    uint16_t BlueData;
}ChannelData_t;

typedef union
{
    ChannelData_t ChannelData;
    uint8_t RxBytes[8];
}ColorSensorData_t;


void SensorInit(void);
void GetRGBCValue(uint8_t* buffer);
# 5 "./src/classify-color/classify-color.h" 2



typedef enum
{
    RED,
    BLUE,
    GREEN,
    YELLOW,
    BLACK,
    SCRAP
}Colors;


void Sqrt(uint32_t* S);

uint16_t GetDistance(ChannelData_t* ChannelData, ChannelData_t* TargetChannelData);

void ClassifyColor(ChannelData_t* ChannelData, Colors* color, ChannelData_t* TargetChannelData);

void SortMaxValue(uint16_t* Number1, uint16_t* Number2, uint32_t* Max, uint32_t* Min);
# 7 "src/app/main.c" 2
# 1 "./src/piece-movement/piece-movement.h" 1





typedef enum
{
    CLOCKWISE,
    ANTICLOCKWISE
}Direction_t;

typedef enum
{
    ARM,
    BASE,
    ZAXIS
}Joint_t;

void SetDirection(((Direction_t)(*pCondition)(uint8_t*)), Joint_t joint, uint8_t* params);
uint16_t GetArmCurrentAngle();
uint16_t GetBaseCurrentAngle();
Direction_t ByAngle(uint8_t* params);
Direction_t ByCommand();
void ArmClockwise();
void ArmAntiClockwise();
void BaseClockwise();
void BaseAntiClockwise();
void MapValues(uint16_t* Value, uint8_t joint);
# 8 "src/app/main.c" 2




# 1 "src/app/app.h" 1


typedef enum
{
    AUTO,
    MANUAL
}RobotMode_t;
# 13 "src/app/main.c" 2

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



                ConveyorControl(EnableConveyor, AtColorSensorPosition, DisableConveyor);
                delay(1000U);

                GetRGBCValue(ColorSensor.RxBytes);

                distancesbuffer[0] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[0]);
                distancesbuffer[1] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[1]);
                distancesbuffer[2] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[2]);
                distancesbuffer[3] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[3]);
                distancesbuffer[4] = GetDistance(&ColorSensor.ChannelData, &TargetColorData[4]);

                ClassifyColor(&ColorSensor.ChannelData, &color, TargetColorData);


                ConveyorControl(EnableConveyor, AtScaraPickUpPosition, DisableConveyor);

                typedef struct
                {
                    Joint_t Joint;
                    uint16_t TargetAngle;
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
