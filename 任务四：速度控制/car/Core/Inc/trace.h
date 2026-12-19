#ifndef __TRACE_H
#define __TRACE_H

#include "main.h"

/* 四路循迹，模块丝印从右到左 B0 B1 B10 B11
 * 白底黑线：探头压到白底输出高，压到黑线输出低 */
#define X1  (HAL_GPIO_ReadPin(TRACE_X1_GPIO_Port, TRACE_X1_Pin) == GPIO_PIN_SET)
#define X2  (HAL_GPIO_ReadPin(TRACE_X2_GPIO_Port, TRACE_X2_Pin) == GPIO_PIN_SET)
#define X3  (HAL_GPIO_ReadPin(TRACE_X3_GPIO_Port, TRACE_X3_Pin) == GPIO_PIN_SET)
#define X4  (HAL_GPIO_ReadPin(TRACE_X4_GPIO_Port, TRACE_X4_Pin) == GPIO_PIN_SET)

/* 左右红外避障，检测到障碍输出高（原标准库代码里没用到，先留接口） */
#define AVOID_LEFT   (HAL_GPIO_ReadPin(AVOID_L_GPIO_Port, AVOID_L_Pin) == GPIO_PIN_SET)
#define AVOID_RIGHT  (HAL_GPIO_ReadPin(AVOID_R_GPIO_Port, AVOID_R_Pin) == GPIO_PIN_SET)

void Trace_Init(void);
uint8_t Trace_ReadMask(void);

#endif
