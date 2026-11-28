#define USING_STM32F411

#include "rcc.h"


void GPIOxClockControl(GPIO_t* pGPIO, uint8_t Action)
{
    if(Action == ENABLE)
    {
        if(pGPIO == GPIOA)
        {
            RCC->AHB1ENR |= (1 << 0);
        }
        else if(pGPIO == GPIOB)
        {
            RCC->AHB1ENR |= (1 << 1);
        }
        else if(pGPIO == GPIOC)
        {
            RCC->AHB1ENR |= (1 << 2);
        }
        else if(pGPIO == GPIOD)
        {
            RCC->AHB1ENR |= (1 << 3);
        }
    }
    
    if(Action == DISABLE)
    {
        if(pGPIO == GPIOA)
        {
            RCC->AHB1ENR &= ~(1 << 0);
        }
        else if(pGPIO == GPIOB)
        {
            RCC->AHB1ENR &= ~(1 << 1);
        }
        else if(pGPIO == GPIOC)
        {
            RCC->AHB1ENR &= ~(1 << 2);
        }
        else if(pGPIO == GPIOD)
        {
            RCC->AHB1ENR &= ~(1 << 3);
        }
    }
    
}

void TIMxClockControl(TIM_t* pTIM, uint8_t Action)
{    
    if(Action == ENABLE)
    {
        if(pTIM == TIM2)
        {
            RCC->APB1ENR |= (1 << 0);
        }
        else if(pTIM == TIM3)
        {
            RCC->APB1ENR |= (1 << 1);
        }
        else if(pTIM == TIM4)
        {
            RCC->APB1ENR |= (1 << 2);
        }
        else if(pTIM == TIM5)
        {
            RCC->APB1ENR |= (1 << 3);
        }
        else if(pTIM == TIM9)
        {
            RCC->APB2ENR |= (1 << 16);
        }
        else if(pTIM == TIM10)
        {
            RCC->APB2ENR |= (1 << 17);
        }
        else if(pTIM == TIM11)
        {
            RCC->APB2ENR |= (1 << 18);
        }
    }
    else if(Action == DISABLE)
    {
        if(pTIM == TIM2)
        {
            RCC->APB1ENR &= ~(1 << 0);
        }
        else if(pTIM == TIM3)
        {
            RCC->APB1ENR &= ~(1 << 1);
        }
        else if(pTIM == TIM4)
        {
            RCC->APB1ENR &= ~(1 << 2);
        }
        else if(pTIM == TIM5)
        {
            RCC->APB1ENR &= ~(1 << 3);
        }
        else if(pTIM == TIM9)
        {
            RCC->APB2ENR &= ~(1 << 16);
        }
        else if(pTIM == TIM10)
        {
            RCC->APB2ENR &= ~(1 << 17);
        }
        else if(pTIM == TIM11)
        {
            RCC->APB2ENR &= ~(1 << 18);
        }

    }
}



void I2CxClockControl(I2C_t* pI2C, uint8_t Action)
{
    if(Action == ENABLE)
    {
        if(pI2C == I2C1)
        {
            RCC->APB1ENR |= (1 << 21);
        }
        else if(pI2C == I2C2)
        {
            RCC->APB1ENR |= (1 << 22);
        }
        else if(pI2C == I2C3)
        {
            RCC->APB1ENR |= (1 << 23);
        }
        
    }
    else if(Action == DISABLE)
    {
        if(pI2C == I2C1)
        {
            RCC->APB1ENR &= ~(1 << 21);
        }
        else if(pI2C == I2C2)
        {
            RCC->APB1ENR &= ~(1 << 22);
        }
        else if(pI2C == I2C3)
        {
            RCC->APB1ENR &= ~(1 << 23);
        }
    }
}

void USARTxClockControl(USART_t* pUSART, uint8_t Action)
{
    if(Action == ENABLE)
    {
        if(pUSART == USART1)
        {
            RCC->APB2ENR |= (1 << 4);
        }
        else if(pUSART == USART2)
        {
            RCC->APB1ENR |= (1 << 17);
        }
        else if(pUSART == USART6)
        {
            RCC->APB2ENR |= (1 << 5);
        }
    }
    
    if(Action == DISABLE)
    {
        if(pUSART == USART1)
        {
            RCC->APB2ENR &= ~(1 << 4);
        }
        else if(pUSART == USART2)
        {
            RCC->APB1ENR &= ~(1 << 17);
        }
        else if(pUSART == USART6)
        {
            RCC->APB2ENR &= ~(1 << 5);
        }
    }
    
}


void ChangeClockSource(ClockConfig_t* clockconfig)
{
    if((clockconfig->TargetClockSource) == HSE)
    {   
        RCC->CR |= (1 << 16);
        while(!(RCC->CR &(1 << 17)));
        RCC->CFGR |= (0b01);
    }
}


    
