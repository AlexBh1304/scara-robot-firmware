/**
 *
 */
#ifndef CONVEYOR_CONTROL_H
#define CONVEYOR_CONTROL_H

void ConveyorControl(void (*pFirstOperation)(void), void (*pCondition)(void), void (*pSecondOperation)(void));

#endif /*CONVEYOR_CONTROL_H*/




