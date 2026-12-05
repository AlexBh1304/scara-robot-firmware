#include "stm32f411.h"

int main()
{
    

    ChannelData_t ChannelData;
    ColorSensorData_t ColorSensor;


    

    uint8_t RxBytes[8];
    while(1)
    {
        
        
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


