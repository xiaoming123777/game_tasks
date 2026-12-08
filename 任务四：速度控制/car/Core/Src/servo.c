#include "servo.h"
#include "tim.h"

/* SG90 舵机，接扩展板 A0 = TIM2_CH1
 * 50Hz / 20ms 周期，0.5ms~2.5ms 对应 0°~180°
 * TIM2 PSC=719、ARR=1999，一个计数 10us：CCR=50 -> 0.5ms，CCR=250 -> 2.5ms */

#define SERVO_MIN_PULSE   50U
#define SERVO_MAX_PULSE   250U

void Servo_Init(void)
{
    /* 上电先给 90° 的脉宽，避免一上电舵机往一边打死 */
    __HAL_TIM_SET_COMPARE(&SERVO_TIM, SERVO_CH, 150);
    HAL_TIM_PWM_Start(&SERVO_TIM, SERVO_CH);
}

/**
 * @brief  设置舵机角度
 * @param  angle 0~180，超出范围按边界处理
 * @note   这个函数只改占空比、不等舵机转到位，需要等的话在调用处 Delay_ms
 */
void Servo_SetAngle(uint8_t angle)
{
    if (angle > 180U)
    {
        angle = 180U;
    }

    uint16_t pulse = SERVO_MIN_PULSE +
                     (uint16_t)((uint32_t)angle * (SERVO_MAX_PULSE - SERVO_MIN_PULSE) / 180U);

    __HAL_TIM_SET_COMPARE(&SERVO_TIM, SERVO_CH, pulse);
}
