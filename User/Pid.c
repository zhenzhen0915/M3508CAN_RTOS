#include "Pid.h"
#include "Self_CAN.h"
#include "math.h"
#include "stdio.h"

struct Struct_CAN_Motor_TargetSpeed M3508_Target_Speed1 = {0};
struct Struct_CAN_Motor_TargetSpeed GM6020_Target_Speed1 = {0};
struct Struct_CAN_Motor_TargetAngle GM6020_Target_Angle1 = {0};

int16_t PID_Speed(int16_t target_speed, int16_t current_speed, float Kp, float Ki, float Kd)
{
    static int16_t previous_error = 0;
    static int16_t integral = 0;

    int16_t error = target_speed - current_speed;
    integral += error;
    int16_t derivative = error - previous_error;

    int16_t output = (int16_t)(Kp * error + Ki * integral + Kd * derivative);
    previous_error = error;
	
	if(output > 10000)
		{output = 10000;}
	if(output < -10000)
		{output = -10000;}
	
    return output;
}

int16_t PID_Angle(int16_t target_angle, int16_t current_angle, float Kp, float Ki, float Kd)
{
    static int16_t previous_error = 0;
    static int16_t integral = 0;

    int16_t error = Angle_Error(target_angle, current_angle);
    integral += error;
    int16_t derivative = error - previous_error;

    int16_t output = (int16_t)(Kp * error + Ki * integral + Kd * derivative);
    previous_error = error;

	if(output > 300)
		{output = 300;}
	if(output < -300)
		{output = -300;}
	
    return output;
}

int16_t Angle_Error(int16_t target_angle, int16_t current_angle)
{
	int16_t a , b;
	a = target_angle - current_angle;
	if(target_angle < 4196)
		{b = a + 8192;}
	if(target_angle > 4196)
		{b = a - 8192;}

	if(abs_int16_t (a) > abs_int16_t (b) )
	{return b;}
	else
	{return a;}
}

int16_t abs_int16_t(int16_t a)
{
	if(a > 0)
	{return a;}
	else 
	{return -a;}
}
