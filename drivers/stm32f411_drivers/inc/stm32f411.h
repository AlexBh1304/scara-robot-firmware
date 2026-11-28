#ifndef STM32F411_H
#define STM32F411_H
#define USING_STM32F411

#define ENABLE  1
#define DISABLE  0

#include <stdint.h>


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

#define GPIOA_BASE_ADDRESS 0x40020000
#define GPIOB_BASE_ADDRESS 0x40020400
#define GPIOC_BASE_ADDRESS 0x40020800
#define GPIOD_BASE_ADDRESS 0x40020C00

#define GPIOA ((GPIO_t*)GPIOA_BASE_ADDRESS)
#define GPIOB ((GPIO_t*)GPIOB_BASE_ADDRESS)
#define GPIOC ((GPIO_t*)GPIOC_BASE_ADDRESS)
#define GPIOD ((GPIO_t*)GPIOD_BASE_ADDRESS)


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


#define RCC_BASE_ADDRESS    (0x40023800)
#define RCC     ((RCC_t*)RCC_BASE_ADDRESS)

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

#define USART1_BASE_ADDRESS (0x40011000)
#define USART2_BASE_ADDRESS (0x40004400)
#define USART6_BASE_ADDRESS (0x40011400)

#define USART1  ((USART_t*)USART1_BASE_ADDRESS)
#define USART2  ((USART_t*)USART2_BASE_ADDRESS)
#define USART6  ((USART_t*)USART6_BASE_ADDRESS)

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

#define I2C1_BASE_ADDRESS (0x40005400)
#define I2C2_BASE_ADDRESS (0x40005800)
#define I2C3_BASE_ADDRESS (0x40005C00)

//I2Cx CR1 Bit register positions
#define I2Cx_CR1_PE 0
#define I2Cx_CR1_SMBUS 1
#define I2Cx_CR1_SMBTYPE 3
#define I2Cx_CR1_ENARP 4
#define I2Cx_CR1_ENPEC 5
#define I2Cx_CR1_ENGC 6
#define I2Cx_CR1_NOSTRETCH 7
#define I2Cx_CR1_START 8
#define I2Cx_CR1_STOP 9
#define I2Cx_CR1_ACK 10
#define I2Cx_CR1_POS 11
#define I2Cx_CR1_PEC 12
#define I2Cx_CR1_ALERT 13
#define I2Cx_CR1_SWRST 15

//I2Cx SR1 Bit Flag masks
#define SR1_SB_FLAGMASK (1 << 0)
#define SR1_ADDR_FLAGMASK (1 << 1)
#define SR1_BTF_FLAGMASK (1 << 2)
#define SR1_ADD10_FLAGMASK (1 << 3)
#define SR1_STOPF_FLAGMASK (1 << 4)
#define SR1_RXNE_FLAGMASK (1 << 6)
#define SR1_TXE_FLAGMASK (1 << 7)
#define SR1_BERR_FLAGMASK (1 << 8)
#define SR1_ARLO_FLAGMASK (1 << 9)
#define SR1_AF_FLAGMASK (1 << 10)
#define SR1_OVR_FLAGMASK (1 << 11)
#define SR1_PECERR_FLAGMASK (1 << 12)
#define SR1_TIMEOUT_FLAGMASK (1 << 14)
#define SR1_SMBALERT_FLAGMASK (1 << 15)



#define I2C1  ((I2C_t*)I2C1_BASE_ADDRESS)
#define I2C2  ((I2C_t*)I2C2_BASE_ADDRESS)
#define I2C3  ((I2C_t*)I2C3_BASE_ADDRESS)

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


#define TIM2_BASE_ADDRESS   (0x40000000)
#define TIM3_BASE_ADDRESS   (0x40000400)
#define TIM4_BASE_ADDRESS   (0x40000800)
#define TIM5_BASE_ADDRESS   (0x40000C00)

#define TIM2	((TIM_t*)(TIM2_BASE_ADDRESS))
#define TIM3	((TIM_t*)(TIM3_BASE_ADDRESS))
#define TIM4	((TIM_t*)(TIM4_BASE_ADDRESS))
#define TIM5	((TIM_t*)(TIM5_BASE_ADDRESS))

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

#define TIM9_BASE_ADDRESS	0x40014000UL
#define TIM9	((TIM9_t*)(TIM9_BASE_ADDRESS))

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

#define TIM10_BASE_ADDRESS	0x40014400UL
#define TIM11_BASE_ADDRESS	0x40014800UL

#define TIM10	((TIM_10_11_t*)(TIM10_BASE_ADDRESS))
#define TIM11	((TIM_10_11_t*)(TIM11_BASE_ADDRESS))




#include "gpio.h"
#include "rcc.h"
#include "usart.h"
#include "tim.h"
#include "i2c.h"


#endif

