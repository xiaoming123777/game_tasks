#ifndef __OLED_IIC_H
#define __OLED_IIC_H

#include "main.h"

/* 软件 IIC，只用两根开漏引脚：
 *   SCL = PA11, SDA = PA12
 * 只写不读，所以从机应答位直接放过（屏幕一般都会应答，没必要判断） */

#define OLED_SCL_H()    HAL_GPIO_WritePin(OLED_SCL_GPIO_Port, OLED_SCL_Pin, GPIO_PIN_SET)
#define OLED_SCL_L()    HAL_GPIO_WritePin(OLED_SCL_GPIO_Port, OLED_SCL_Pin, GPIO_PIN_RESET)
#define OLED_SDA_H()    HAL_GPIO_WritePin(OLED_SDA_GPIO_Port, OLED_SDA_Pin, GPIO_PIN_SET)
#define OLED_SDA_L()    HAL_GPIO_WritePin(OLED_SDA_GPIO_Port, OLED_SDA_Pin, GPIO_PIN_RESET)

void IIC_Delay(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_WaitAck(void);
void Send_Byte(uint8_t dat);

#endif
