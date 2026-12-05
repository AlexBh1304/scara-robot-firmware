#ifndef CLASSIFY_COLOR_H
#define CLASSIFY_COLOR_H

#include "tcs34725.h"

#define COLOR_TOLERANCE 2000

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



//uint16_t RGBC_SetPoints[5][4] = {{,798,755,3677}, //RED
//                                        {422, 1731, 3460, 5413}, //BLUE
//                                        {6427,8932, 2818, 18287}, //YELLOW
//                                        {2931, 1920, 960, 5667}, //ORANGE
//                                        {314, 495, 398, 1183}, //BLACK
//                                        };


#endif /*CLASSIFY_COLOR_H*/
