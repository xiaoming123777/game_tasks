#include "led.h"
#include "delay.h"

/* 板载 LED 接 PC13，低电平点亮（和最小系统板一致） */

void LED_Init(void)
{
    LED_Off();
}

void LED_On(void)
{
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
}

void LED_Off(void)
{
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
}

void LED_Toggle(void)
{
    HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
}

/**
 * @brief 闪烁若干次，用来做状态提示
 */
void LED_Flash(uint16_t times)
{
    while (times--)
    {
        LED_On();
        Delay_ms(80);
        LED_Off();
        Delay_ms(80);
    }
}
