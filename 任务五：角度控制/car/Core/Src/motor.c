#include "motor.h"
#include "tim.h"

/* TB6612 两路电机
 *   左轮：PWMA = PA7 = TIM3_CH2，方向 AIN1 = PB5 / AIN2 = PB6
 *   右轮：PWMB = PA6 = TIM3_CH1，方向 BIN1 = PB7 / BIN2 = PB8
 * 方向真值表（AIN1, AIN2）= (1,0) 正转，(0,1) 反转，(1,1) 短路刹车
 */

/**
 * @brief  方向脚归位并把两路 PWM 拉起来，占空比先给 0
 */
void MOTOR_Init(void)
{
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET);

    __HAL_TIM_SET_COMPARE(&MOTOR_TIM, MOTOR_CH_L, 0);
    __HAL_TIM_SET_COMPARE(&MOTOR_TIM, MOTOR_CH_R, 0);

    HAL_TIM_PWM_Start(&MOTOR_TIM, MOTOR_CH_L);
    HAL_TIM_PWM_Start(&MOTOR_TIM, MOTOR_CH_R);
}

/**
 * @brief  给某一轮设置速度，内部把方向和占空比一起处理
 * @param  ch     MOTOR_CH_L / MOTOR_CH_R
 * @param  speed  -7199 ~ +7199，正数前进，负数后退，0 刹车
 */
static void Motor_SetOne(uint32_t ch, int32_t speed)
{
    uint32_t duty;

    if (speed > (int32_t)CAR_PWM_MAX)
    {
        speed = (int32_t)CAR_PWM_MAX;
    }
    if (speed < -(int32_t)CAR_PWM_MAX)
    {
        speed = -(int32_t)CAR_PWM_MAX;
    }

    duty = (uint32_t)((speed < 0) ? -speed : speed);

    if (ch == MOTOR_CH_L)
    {
        if (speed > 0)
        {
            HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_SET);
        }
        else if (speed < 0)
        {
            HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);
        }
        else
        {
            /* 两脚同时拉高 = 短路刹车，比单纯关 PWM 停得干脆 */
            HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_SET);
        }
    }
    else
    {
        if (speed > 0)
        {
            HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET);
        }
        else if (speed < 0)
        {
            HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_SET);
        }
        else
        {
            HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_SET);
        }
    }

    __HAL_TIM_SET_COMPARE(&MOTOR_TIM, ch, duty);
}

/**
 * @brief  差速控制，左右轮各给一个带符号的速度
 * @note   原来的标准库版本直接用 TIM_SetCompare，占空比超过 ARR 时行为不确定，
 *         这里统一限幅到 ±7199
 */
void Set_Car_Speed(int32_t left_speed, int32_t right_speed)
{
    Motor_SetOne(MOTOR_CH_L, left_speed);
    Motor_SetOne(MOTOR_CH_R, right_speed);
}

void Car_Stop(void)
{
    Set_Car_Speed(0, 0);
}

void Car_Forward(int32_t speed)
{
    Set_Car_Speed(speed, speed);
}

void Car_Backward(int32_t speed)
{
    Set_Car_Speed(-speed, -speed);
}

/* 原地转：一轮正转一轮反转，履带式小车都是这么转的 */
void Car_SpinLeft(int32_t speed)
{
    Set_Car_Speed(-speed, speed);
}

void Car_SpinRight(int32_t speed)
{
    Set_Car_Speed(speed, -speed);
}
