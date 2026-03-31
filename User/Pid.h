#ifndef PID_H
#define PID_H

#include "stm32f4xx_hal.h"

int16_t PID_Speed(int16_t target_speed, int16_t current_speed, float Kp, float Ki, float Kd);
int16_t PID_Angle(int16_t target_angle, int16_t current_angle, float Kp, float Ki, float Kd);

#endif  
