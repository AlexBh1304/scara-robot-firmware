#include "classify-color.h"

ChannelData_t TargetColorData[5] = {
                                    [RED].RedData = 2368,
                                    [RED].GreenData = 798,
                                    [RED].BlueData = 755,
                                    [RED].ClearData = 3677,

                                    [BLUE].RedData = 422,
                                    [BLUE].GreenData = 1731,
                                    [BLUE].BlueData = 3460,
                                    [BLUE].ClearData = 5413,

                                    [YELLOW].RedData = 6427,
                                    [YELLOW].GreenData = 8932,
                                    [YELLOW].BlueData = 2818,
                                    [YELLOW].ClearData = 18287,

                                    [GREEN].RedData = 1218,
                                    [GREEN].GreenData = 4147,
                                    [GREEN].BlueData = 2890,
                                    [GREEN].ClearData = 8123,

                                    [BLACK].RedData = 314,
                                    [BLACK].GreenData = 495,
                                    [BLACK].BlueData = 398,
                                    [BLACK].ClearData = 1183};



void Sqrt(uint32_t* S)
{
    uint32_t Xn = (uint32_t)(*S/2);
    for(uint32_t i = 0; i < 50; i++)
    {
        Xn = ((Xn + ((uint32_t)(*S/Xn))) >> 1);
    }
    *S = Xn;
}

uint16_t GetDistance(ChannelData_t* ChannelData, ChannelData_t* TargetChannelData)
{
    uint32_t Distance; 
    uint32_t q1;
    uint32_t q2;
    uint32_t q3;
    uint32_t q4;
    
    uint32_t Max;
    uint32_t Min;

    SortMaxValue(&ChannelData->RedData, &TargetChannelData->RedData, &Max, &Min);
    q1 = Max - Min;

    SortMaxValue(&ChannelData->GreenData, &TargetChannelData->GreenData, &Max, &Min);
    q2 = Max - Min;

    SortMaxValue(&ChannelData->BlueData, &TargetChannelData->BlueData, &Max, &Min);
    q3 = Max - Min;

    //SortMaxValue(&ChannelData->ClearData, &RGBC_SetPoints[color][3], &Max, &Min);
    //q4 = Max - Min;

    //Distance = ((q1 * q1) + (q2 * q2) + (q3 * q3) + (q4 * q4));
    Distance = ((q1 * q1) + (q2 * q2) + (q3 * q3));
    Sqrt(&Distance);
    return Distance;
}

void ClassifyColor(ChannelData_t* ChannelData, Colors* color, ChannelData_t* TargetChannelData)
{
    uint16_t temp;
    uint16_t min;
    for(uint8_t i = 0; i < 5; i++)
    {
        if(i == 0)
        {
            min = GetDistance(ChannelData, &TargetChannelData[(Colors)i]);
            *color = i;
            continue;
        }

        temp = GetDistance(ChannelData, &TargetChannelData[(Colors)i]);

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

