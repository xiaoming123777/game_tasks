#ifndef __CAR_CONTROL_H
#define __CAR_CONTROL_H

#include "main.h"

/* 上层动作：避障、循迹、计时，蓝牙指令直接调这几个函数 */

void Avoidance_WXY(void);
void Trace_task_WXY_leftfirst(void);
void Trace_task_WXY_rightfirst(void);

void CarTime_Start(void);
void CarTime_Stop(void);
uint32_t CarTime_GetMs(void);
uint8_t CarTime_IsRunning(void);
void CarTime_Reset(void);

#endif
