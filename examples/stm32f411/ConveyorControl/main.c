#include "stm32f411.h"
#include "as5600.h"
#define SENSOR_ADDRESS  0x29
#define COLOR_TOLERANCE 1000

#define ARM_FRECUENCY 4300

#define MAX_STEPS   2000
#define ARM_ARR     (20)
#define ARM_CCR     (ARM_ARR / 2)
#define BASE_ARR     (20)
#define BASE_CCR     (BASE_ARR / 2)
#define ZAXIS_ARR     (10)
#define ZAXIS_CCR     (ZAXIS_ARR / 2)

#define BASE 0
#define ARM  1

#define BASE_TIMER  TIM4
#define ARM_TIMER   TIM2
#define Z_AXIS_TIMER   TIM5

void MovePiece();

void setup();
void delay(uint32_t N);
void MapValues(uint16_t* Value, uint8_t joint);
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

typedef struct
{
    uint16_t ArmAngle;
    uint16_t BaseAngle;
}Positions_t;

typedef enum
{
    MOVING,
    FINISHED
}States_t;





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
    typedef union
    {
        uint8_t TxBytes[4];
        uint16_t CurrentAngles[2];
    }TxUsart_t;

    TxUsart_t TxUsart;

    ChannelData_t ChannelData;
    ColorSensorData_t ColorSensor;


    Colors color;
    uint8_t byte;
    setup();
    //while(1)
    //{

    //    UsartRxByte(USART1, &byte,1U);
    //    AS5600_GetRawAngle(I2C1, &TxUsart.CurrentAngles[0]);
    //    MapValues(&TxUsart.CurrentAngles[0], BASE);       

    //    AS5600_GetRawAngle(I2C2, &TxUsart.CurrentAngles[1]);
    //    MapValues(&TxUsart.CurrentAngles[1], ARM);       
    //    UsartSendByte(USART1, &TxUsart.TxBytes[0], 4);
    //}
    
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

        MovePiece();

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

    
    USART_INIT();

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




void MovePiece()
{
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
       
    Positions_t positions[6];
    positions[0].ArmAngle = 3657;
    positions[0].BaseAngle = 1555; 

    positions[1].ArmAngle = 59;
    positions[1].BaseAngle = 1719; 

    positions[2].ArmAngle = 3899;
    positions[2].BaseAngle = 1909; 

    positions[3].ArmAngle = 2937;
    positions[3].BaseAngle = 1758; 

    uint8_t option = 0;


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
    TIMxSetARR(TIM4, 9999);
    float Factor; 
    
    TIMxEnableCounter(TIM4);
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
    TIMxDisableCounter(TIM4);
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
    TIMxSetARR(TIM4, 9999);
    
    TIMxEnableCounter(TIM4);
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
    TIMxDisableCounter(TIM4);
    }
    if((TxUsart.CurrentAngles[1] >= positions[0].ArmAngle- 5) && (TxUsart.CurrentAngles[1] <=positions[0].ArmAngle + 5))
    {
    arm_current_state = FINISHED;
    TIMxDisableCounter(TIM2);
    }
    }while(((base_current_state != FINISHED) || (arm_current_state != FINISHED)));
}
