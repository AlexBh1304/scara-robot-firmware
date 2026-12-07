/**
 *
 */
#ifndef CONVEYOR_CONTROL_H
#define CONVEYOR_CONTROL_H
#include <stdint.h>

typedef enum
{
    FIRST_OPERATION,
    SECOND_OPERATION,
    ASSERT_CONDITION,
    FINISHED
}ConditionState_t;

void ConveyorControl(void (*pFirstOperation)(void), uint8_t (*pCondition)(void), void (*pSecondOperation)(void), ConditionState_t* pConditionState);
uint8_t AtColorSensorPosition(void);
uint8_t AtScaraPickUpPosition(void);
void EnableConveyor(void);
void DisableConveyor(void);

#endif /*CONVEYOR_CONTROL_H*/




