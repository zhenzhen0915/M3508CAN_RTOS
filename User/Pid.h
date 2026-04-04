#ifndef PID_H
#define PID_H

#include "stm32f4xx_hal.h"

struct Struct_CAN_Motor_TargetSpeed
{
    int16_t speed1;
    int16_t speed2;
    int16_t speed3;
    int16_t speed4;
};

struct Struct_CAN_Motor_TargetAngle
{
    int16_t angle1;
    int16_t angle2;
    int16_t angle3;
    int16_t angle4;
};

extern struct Struct_CAN_Motor_TargetSpeed M3508_Target_Speed1;
extern struct Struct_CAN_Motor_TargetSpeed GM6020_Target_Speed1;
extern struct Struct_CAN_Motor_TargetAngle GM6020_Target_Angle1;

int16_t PID_Speed(int16_t target_speed, int16_t current_speed, float Kp, float Ki, float Kd);
int16_t PID_Angle(int16_t target_angle, int16_t current_angle, float Kp, float Ki, float Kd);

int16_t Angle_Error(int16_t target_angle, int16_t current_angle);
int16_t abs_int16_t(int16_t a);

#endif  
