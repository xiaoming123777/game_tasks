#ifndef __MOTOR_H
#define __MOTOR_H

#include "main.h"

void MOTOR_Init(void);
void Set_Car_Speed(int32_t left_speed, int32_t right_speed);
void Car_Stop(void);
void Car_Forward(int32_t speed);
void Car_Backward(int32_t speed);
void Car_SpinLeft(int32_t speed);
void Car_SpinRight(int32_t speed);

#endif
