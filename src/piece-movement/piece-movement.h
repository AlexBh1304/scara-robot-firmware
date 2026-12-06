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

typedef enum
{
    CONDITION_PENDING,
    CONDITION_COMPLETED
}ConditionStatus;

typedef enum
{
    MOVING,
    READY,
    WAITING
}JointState_t;


void MovementControl(void(*pEnableMovement)(void), void(*pDisableMovement)(void), uint8_t(*pCondition)(uint8_t* params), JointState_t* _jointState, uint8_t* params);

uint8_t IsArmAtTargetAngle(uint8_t* params);
uint8_t IsBaseAtTargetAngle(uint8_t* params);
void EnableArmMovement();
void DisableArmMovement();
void EnableBaseMovement();
void DisableBaseMovement();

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
