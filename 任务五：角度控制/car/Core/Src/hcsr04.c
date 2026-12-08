#include "hcsr04.h"
#include "tim.h"
#include "delay.h"

/* HC-SR04：Trig = PA4，Echo = PA5
 * 标准库版本用 TIM4 每 100us 进一次中断、在中断里数 Echo 高电平宽度，
 * 中断里做事多、精度还被拉到 100us（约 1.7cm）。
 * HAL 下直接把 TIM4 跑成 1MHz 自由计数器，主循环里读 CNT 相减，
 * 分辨率 1us，也不用开中断了。 */

#define RANGER_TIMEOUT_US   30000U   /* 回波最长等 30ms，对应 5m 左右 */
#define RANGER_MIN_US       100U     /* 小于 100us 当作无效回波 */
#define RANGER_MIN_INTERVAL 60U      /* 两次触发间隔，手册要求 >=60ms */

void HCSR04_Init(void)
{
    HAL_GPIO_WritePin(SR04_TRIG_GPIO_Port, SR04_TRIG_Pin, GPIO_PIN_RESET);
    HAL_TIM_Base_Start(&RANGER_TIM);           /* 计数器一直跑，测的时候清零就行 */
}

/**
 * @brief  测一次距离
 * @return 距离，单位 cm；超时或没接模块返回 0
 * @note   内部是阻塞的，最坏等 30ms
 */
uint16_t HCSR04_GetValue(void)
{
    static uint32_t last_trig_tick = 0;
    uint16_t t_rise, t_fall, width;
    uint32_t now;

    /* 两次触发要隔开，否则上一次的回波会串到这一次 */
    now = HAL_GetTick();
    if ((now - last_trig_tick) < RANGER_MIN_INTERVAL)
    {
        Delay_ms(RANGER_MIN_INTERVAL - (now - last_trig_tick));
    }
    last_trig_tick = HAL_GetTick();

    __HAL_TIM_SET_COUNTER(&RANGER_TIM, 0);

    /* 10us 以上的高脉冲就能触发，这里给 15us 留余量 */
    HAL_GPIO_WritePin(SR04_TRIG_GPIO_Port, SR04_TRIG_Pin, GPIO_PIN_SET);
    Delay_us(15);
    HAL_GPIO_WritePin(SR04_TRIG_GPIO_Port, SR04_TRIG_Pin, GPIO_PIN_RESET);

    /* 等回波上升沿 */
    while (HAL_GPIO_ReadPin(SR04_ECHO_GPIO_Port, SR04_ECHO_Pin) == GPIO_PIN_RESET)
    {
        if (__HAL_TIM_GET_COUNTER(&RANGER_TIM) > 8000U)
        {
            return 0;                          /* 模块没响应 */
        }
    }
    t_rise = __HAL_TIM_GET_COUNTER(&RANGER_TIM);

    /* 等回波下降沿 */
    while (HAL_GPIO_ReadPin(SR04_ECHO_GPIO_Port, SR04_ECHO_Pin) == GPIO_PIN_SET)
    {
        if ((uint16_t)(__HAL_TIM_GET_COUNTER(&RANGER_TIM) - t_rise) > RANGER_TIMEOUT_US)
        {
            return 0;
        }
    }
    t_fall = __HAL_TIM_GET_COUNTER(&RANGER_TIM);

    width = (uint16_t)(t_fall - t_rise);
    if (width < RANGER_MIN_US)
    {
        return 0;
    }

    /* 声速按 340m/s 算，往返 1cm 约 58us */
    return (uint16_t)(width / 58U);
}
