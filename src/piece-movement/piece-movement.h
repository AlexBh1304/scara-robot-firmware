#ifndef PIECE_MOVEMENT_H
#define PIECE_MOVEMENT_H

#include <stdint.h>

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

void SetDirection(Direction_t(*pCondition)(uint8_t*), Joint_t joint, uint8_t* params);
uint16_t GetArmCurrentAngle();
uint16_t GetBaseCurrentAngle();
Direction_t ByAngle(uint8_t* params);
Direction_t ByCommand();
void ArmClockwise();
void ArmAntiClockwise();
void BaseClockwise();
void BaseAntiClockwise();
void MapValues(uint16_t* Value, uint8_t joint);


#endif /*PIECE_MOVEMENT_H*/
