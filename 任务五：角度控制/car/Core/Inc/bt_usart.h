#ifndef __BT_USART_H
#define __BT_USART_H

#include "main.h"

/* JDY-31 蓝牙：USART1，PA9=TX / PA10=RX，波特率 9600
 * 手机 APP 发一个字节，值就是动作码（0x00~0x10） */
extern volatile uint8_t RxData;

void BT_Init(void);
void BT_SendByte(uint8_t data);
void BT_SendString(const char *str);

#endif
