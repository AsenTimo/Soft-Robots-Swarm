#ifndef __PID_H
#define __PID_H

#include "stm32f10x.h"

typedef struct {
    float Kp, Ki, Kd;
    float Target;     // 目标转速 (RPM)
    float Error, LastError, SumError;
    float IntegralMax; // 积分上限(抗积分饱和)
} PID_TypeDef;

void PID_Init(PID_TypeDef *pid, float Kp, float Ki, float Kd, float Imax);
int16_t PID_Calc(PID_TypeDef *pid, float feedback);


#endif
