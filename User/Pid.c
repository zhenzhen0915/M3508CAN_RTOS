#include "Pid.h"
#include "Self_CAN.h"

#include "stdio.h"

struct Struct_CAN_M3508_TargetSpeed M3508_Target_Speed1 = {0};
extern struct M3508 M3508_1_Data;

int16_t PID_Speed(int16_t target_speed, int16_t current_speed, float Kp, float Ki, float Kd)
{
    static int16_t previous_error = 0;
    static int16_t integral = 0;

    int16_t error = target_speed - current_speed;
    integral += error;
    int16_t derivative = error - previous_error;

    int16_t output = (int16_t)(Kp * error + Ki * integral + Kd * derivative);
    previous_error = error;

    return output;
}

int16_t PID_Angle(int16_t target_angle, int16_t current_angle, float Kp, float Ki, float Kd)
{
    static int16_t previous_error = 0;
    static int16_t integral = 0;

    int16_t error = target_angle - current_angle;
    integral += error;
    int16_t derivative = error - previous_error;

    int16_t output = (int16_t)(Kp * error + Ki * integral + Kd * derivative);
    previous_error = error;

    return output;
}
