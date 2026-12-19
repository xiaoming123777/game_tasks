#ifndef __LED_H
#define __LED_H

#include "main.h"

void LED_Init(void);
void LED_On(void);
void LED_Off(void);
void LED_Toggle(void);
void LED_Flash(uint16_t times);

#endif
