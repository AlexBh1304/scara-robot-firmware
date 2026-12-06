#ifndef APP_H
#define APP_H
typedef enum 
{
    AUTO, 
    MANUAL,
    DEBUG
}RobotMode_t;

typedef struct
{
    uint16_t ArmAngle;
    uint16_t BaseAngle;
}Position_t;

typedef union
{
    Position_t Angles;
    uint8_t TxBytes[4];
}TxAngles_t;

typedef enum 
{
    MOVING_TO_COLOR_SENSOR, 
    DETECTING_COLOR,
    MOVING_TO_PICKUP_POSITION,
    WAITING_FOR_PICKUP
}SystemStates_t;


#endif /*APP_H*/
