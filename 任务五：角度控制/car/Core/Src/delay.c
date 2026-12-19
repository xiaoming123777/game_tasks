#include "delay.h"

/* 微秒延时用 DWT 的周期计数器，不占用任何定时器，也不影响 SysTick 的毫秒节拍。
   标准库版本是直接改 SysTick 的 LOAD/VAL 做延时，在 HAL 下会把 HAL_Delay 的
   1ms 时基一起改坏，所以这里换掉。 */

static uint32_t cycles_per_us = 72U;

/**
 * @brief  打开 DWT 周期计数器，必须在 SystemClock_Config 之后调用
 */
void Delay_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    cycles_per_us = SystemCoreClock / 1000000U;   /* 72MHz -> 72 */
}

/**
 * @brief  微秒级延时（阻塞）
 * @param  us 延时长度，单次不要超过 50s，否则计数器溢出会算错
 */
void Delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * cycles_per_us;

    while ((DWT->CYCCNT - start) < ticks)
    {
    }
}

/**
 * @brief  毫秒级延时，直接走 HAL 的 SysTick 时基
 * @param  ms 延时长度
 */
void Delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}
