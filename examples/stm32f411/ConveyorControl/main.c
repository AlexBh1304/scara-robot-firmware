#include "stm32f411.h"
#define SENSOR_ADDRESS  0x29
#define COLOR_TOLERANCE 1000

void setup();
void delay(uint32_t N);
int main2();
typedef enum
{
    RED,
    BLUE,
    YELLOW,
    ORANGE,
    BLACK,
    SCRAP
}Colors;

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


void GPIO_INIT();
void USART_INIT();
void GetRGBCValue(uint8_t* buffer);
void Sqrt(uint32_t* S);
uint16_t GetDistance(ChannelData_t* ChannelData, Colors color);
void ClassifyColor(ChannelData_t* ChannelData, Colors* color);

void SortMaxValue(uint16_t* Number1, uint16_t* Number2, uint32_t* Max, uint32_t* Min);

uint16_t RGBC_SetPoints[5][4] = {{2368,798,755,3677}, //RED
                                        {422, 1731, 3460, 5413}, //BLUE
                                        {5583,7703, 2448, 18287}, //YELLOW
                                        {2931, 1920, 960, 5667}, //ORANGE
                                        {314, 495, 398, 1183}, //BLACK
                                        };



int main()
{
    ChannelData_t ChannelData;
    ColorSensorData_t ColorSensor;

    Colors color;
    setup();
    while(1)
    {
        Gpio_Pin_Set(GPIOA, GPIO_PIN7);
        while(GPIOA->IDR & (1U << 5U)); 
        delay(1U);
        Gpio_Pin_Reset(GPIOA, GPIO_PIN7);

        delay(20U);

        GetRGBCValue(ColorSensor.RxBytes);
        ClassifyColor(&ColorSensor.ChannelData, &color);
        UsartSendByte(USART1, &color, 1);

        Gpio_Pin_Set(GPIOA, GPIO_PIN7);
        while(GPIOA->IDR & (1U << 6U)); 
        Gpio_Pin_Reset(GPIOA, GPIO_PIN7);

        while(1);
    }
    return 0;
}

void setup()
{
    //Change clock to hse 25mhz
    ClockConfig_t clockconfig;
    clockconfig.TargetClockSource = HSE;
    ChangeClockSource(&clockconfig);
    
    GPIOx_Config_t ConveyorEnable = {0};  
    ConveyorEnable.Pin = GPIO_PIN7;
    ConveyorEnable.Mode = GENERAL_PURPOSE_OUTPUT_PP_MODE;
    ConveyorEnable.OutputSpeed = HIGH_OUTPUT_SPEED;
    Gpio_Init(&ConveyorEnable ,GPIOA);

    GPIOx_Config_t Sensor1 = {0};  
    Sensor1.Pin = GPIO_PIN6;
    Sensor1.Mode = INPUT_MODE;
    Sensor1.PullOption = NO_PU_PD;                            
    Gpio_Init(&Sensor1 ,GPIOA);

    GPIOx_Config_t Sensor2 = {0};  
    Sensor2.Pin = GPIO_PIN5;
    Sensor2.Mode = INPUT_MODE;
    Sensor2.PullOption = NO_PU_PD;                            
    Gpio_Init(&Sensor2 ,GPIOA);


    USART_INIT();
    GPIO_INIT();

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

}

void delay(uint32_t N)
{
    for(volatile uint32_t j = 0; j< N; j++){
        for(volatile uint32_t i = 0; i< 100000; i++){
        }   
    }
}

int main2()
{
    
    ChannelData_t ChannelData;
    ColorSensorData_t ColorSensor;
    

    uint8_t RxBytes[8];
    while(1)
    {

        uint8_t data;
        /*Enable setup*/
        data = 0b10000000;
        GenerateStartCondition(I2C1);
        MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
        MasterSendData(I2C1, &data);
        data = 0b00010011;
        MasterSendData(I2C1, &data);
        while(!(I2C1->SR1 & (1 << 2)));

        /*Upper byte interrupt register*/
        data = 0b10000111;
        GenerateStartCondition(I2C1);
        MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
        MasterSendData(I2C1, &data);
        while(!(I2C1->SR1 & (1 << 2)));

        data = 0x03;
        GenerateStartCondition(I2C1);
        MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
        MasterSendData(I2C1, &data);
        while(!(I2C1->SR1 & (1 << 2)));

        /*Upper byte interrupt register*/
        data = 0b10001100;
        GenerateStartCondition(I2C1);
        MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
        MasterSendData(I2C1, &data);
        while(!(I2C1->SR1 & (1 << 2)));

        data = 0b00000011;
        GenerateStartCondition(I2C1);
        MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
        MasterSendData(I2C1, &data);
        while(!(I2C1->SR1 & (1 << 2)));


        //Clear interrupts pending
        data = 0b11100110;
        GenerateStartCondition(I2C1);
        MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
        MasterSendData(I2C1, &data);
        while(!(I2C1->SR1 & (1 << 2)));


        data = 0b10010011;
        GenerateStartCondition(I2C1);
        MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
        MasterSendData(I2C1, &data);
        while(!(I2C1->SR1 & (1 << 2)));

        data = 0b00000001;
        GenerateStartCondition(I2C1);
        MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_READ);
        uint8_t status;
        MasterReadData(I2C1, &status, 1);
        GenerateStopCondition(I2C1);
        /*Upper byte interrupt register*/

        /*Enable setup*/

        /*Send command to read at the start of the data registers and subsequent reads*/
        uint8_t rxcommand;
        uint16_t distancesbuffer[5];
        uint16_t channeldatabuffer[5];
        Colors color;

        typedef union
        {
            uint16_t distancesbuffer[5];
            uint8_t txbuffer[10];
        }txdata_t;
        txdata_t txdata;
        while(1)
        {
            UsartRxByte(USART1, &rxcommand, 1);
            if(rxcommand == 1)
            {
                GetRGBCValue(ColorSensor.RxBytes);
                
                ClassifyColor(&ColorSensor.ChannelData, &color);
                UsartSendByte(USART1, &color, 1);
                //UsartSendByte(USART1, ColorSensor.RxBytes, 8);
                //UsartSendByte(USART1, txdata.txbuffer, 10);

            }
            else if(rxcommand == 2)
            {
                GetRGBCValue(ColorSensor.RxBytes);
                UsartSendByte(USART1, ColorSensor.RxBytes, 8);
                //UsartSendByte(USART1, txdata.txbuffer, 10);
            }

            else if(rxcommand == 3)
            {
                GetRGBCValue(ColorSensor.RxBytes);
                txdata.distancesbuffer[0] = GetDistance(&ColorSensor.ChannelData, 0);
                txdata.distancesbuffer[1] = GetDistance(&ColorSensor.ChannelData, 1);
                txdata.distancesbuffer[2] = GetDistance(&ColorSensor.ChannelData, 2);
                txdata.distancesbuffer[3] = GetDistance(&ColorSensor.ChannelData, 3);
                txdata.distancesbuffer[4] = GetDistance(&ColorSensor.ChannelData, 4);
                UsartSendByte(USART1, txdata.txbuffer, 10);
            }
            else if(rxcommand == 4)
            {
                UsartSendByte(USART1, &status, 1);
            }
        }
        
        while(1);
    }
    return 0;
}

void Sqrt(uint32_t* S)
{
    uint32_t Xn = (uint32_t)(*S/2);
    for(uint32_t i = 0; i < 50; i++)
    {
        Xn = ((Xn + ((uint32_t)(*S/Xn))) >> 1);
    }
    *S = Xn;
}
uint16_t GetDistance(ChannelData_t* ChannelData, Colors color)
{
    uint32_t Distance; 
    uint32_t q1;
    uint32_t q2;
    uint32_t q3;
    uint32_t q4;
    
    uint32_t Max;
    uint32_t Min;

    SortMaxValue(&ChannelData->RedData, &RGBC_SetPoints[color][0], &Max, &Min);
    q1 = Max - Min;

    SortMaxValue(&ChannelData->GreenData, &RGBC_SetPoints[color][1], &Max, &Min);
    q2 = Max - Min;

    SortMaxValue(&ChannelData->BlueData, &RGBC_SetPoints[color][2], &Max, &Min);
    q3 = Max - Min;

    //SortMaxValue(&ChannelData->ClearData, &RGBC_SetPoints[color][3], &Max, &Min);
    //q4 = Max - Min;

    //Distance = ((q1 * q1) + (q2 * q2) + (q3 * q3) + (q4 * q4));
    Distance = ((q1 * q1) + (q2 * q2) + (q3 * q3));
    Sqrt(&Distance);
    return Distance;
}

void ClassifyColor(ChannelData_t* ChannelData, Colors* color)
{
    GetDistance(ChannelData, *color);
    uint16_t temp;
    uint16_t min;
    for(uint8_t i = 0; i < 5; i++)
    {
        if(i == 0)
        {
            min = GetDistance(ChannelData, (Colors)i);
            *color = i;
            continue;
        }

        temp = GetDistance(ChannelData, (Colors)i);

        if(temp < min)
        {
            min = temp;
            *color = i;
        }
    }

    if(min > COLOR_TOLERANCE)
    {
        *color = SCRAP;
    }
    
}

void SortMaxValue(uint16_t* Number1, uint16_t* Number2, uint32_t* Max, uint32_t* Min)
{
    if(*Number1 > *Number2)
    {
        *Max = (uint32_t)*Number1;
        *Min = (uint32_t)*Number2;
    }
    else
    {
        *Max = (uint32_t)*Number2;
        *Min = (uint32_t)*Number1;
    }
}
void GetRGBCValue(uint8_t* buffer)
{
    uint8_t data;
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_WRITE);
    data = 0b10110100;
    MasterSendData(I2C1, &data);
    while(!(I2C1->SR1 & (1 << 2)));
    GenerateStartCondition(I2C1);
    MasterSendAddress(I2C1, SENSOR_ADDRESS, I2C_MASTER_READ);
    MasterReadData(I2C1, buffer, 8);
    GenerateStopCondition(I2C1);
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
