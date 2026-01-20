#include "stm32f10x.h"
#include "PID.h"

void PID_Init(PID_TypeDef *pid, float Kp, float Ki, float Kd, float Imax)
{
    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;
    pid->Error = pid->LastError = pid->SumError = 0;
    pid->Target = 0;
    pid->IntegralMax = Imax;
}

int16_t PID_Calc(PID_TypeDef *pid, float feedback)
{
    pid->Error = pid->Target - feedback;
    pid->SumError += pid->Error;

    // 抗积分饱和
    if (pid->SumError > pid->IntegralMax) pid->SumError = pid->IntegralMax;
    if (pid->SumError < -pid->IntegralMax) pid->SumError = -pid->IntegralMax;

    float dErr = pid->Error - pid->LastError;
	
	float output = pid->Kp * pid->Error
                 + pid->Ki * pid->SumError
                 + pid->Kd * dErr;

    pid->LastError = pid->Error;

    // 限制在 PWM 范围
    if (output > 1000) output = 1000;
    if (output < -1000) output = -1000;

    return (int16_t)output;
}
