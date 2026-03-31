#ifndef PID_H
#define PID_H

#include "stm32f4xx_hal.h"

struct Struct_CAN_M3508_TargetSpeed
{
    int16_t speed1;
    int16_t speed2;
    int16_t speed3;
    int16_t speed4;
};

extern struct Struct_CAN_M3508_TargetSpeed M3508_Target_Speed1;

int16_t PID_Speed(int16_t target_speed, int16_t current_speed, float Kp, float Ki, float Kd);
int16_t PID_Angle(int16_t target_angle, int16_t current_angle, float Kp, float Ki, float Kd);

#endif  
