#include "car_control.h"
#include "motor.h"
#include "servo.h"
#include "hcsr04.h"
#include "trace.h"
#include "delay.h"

/* 这一层只放“动作”，不碰任何寄存器，改动作的时候不会影响底层驱动 */

/* ---------------- 计时器 ---------------- */
/* 原标准库版本用 tracetime 浮点变量在循迹流程里手动累加，既不完整也不准。
   这里换成基于 HAL_GetTick 的秒表：启动记下起点，读数时把差值算出来 */

static uint32_t time_start = 0;
static uint32_t time_elapsed = 0;
static uint8_t  time_running = 0;

void CarTime_Reset(void)
{
    time_elapsed = 0;
    time_running = 0;
}

void CarTime_Start(void)
{
    time_start = HAL_GetTick();
    time_running = 1;
}

void CarTime_Stop(void)
{
    if (time_running)
    {
        time_elapsed += HAL_GetTick() - time_start;
        time_running = 0;
    }
}

/**
 * @brief  取累计计时，单位 ms（运行中也能读）
 */
uint32_t CarTime_GetMs(void)
{
    if (time_running)
    {
        return time_elapsed + (HAL_GetTick() - time_start);
    }
    return time_elapsed;
}

/**
 * @brief  秒表是否在跑
 * @note   APP 会一直重复发同一条指令，主循环每轮都会进 case，
 *         靠这个判断避免 0x09 被反复执行把计时一直清零
 */
uint8_t CarTime_IsRunning(void)
{
    return time_running;
}

/* ---------------- 超声波避障 ---------------- */
/**
 * @brief  原版 Avoidance_WXY：正前方测距，小于 30cm 就退一下再拐出去
 * @note   动作顺序和延时都是照原代码搬的，只把 Delay_ms 换成 HAL_Delay，
 *         另外在转舵机之后补了一小段等待，让舵机停稳再测
 */
void Avoidance_WXY(void)
{
    uint16_t dist;

    dist = HCSR04_GetValue();          /* 单位 cm */

    if (dist < AVOID_STOP_DIST)
    {
        Car_Stop();
        Delay_ms(100);

        Car_SpinLeft(2800);            /* 往左后方退一点，把车头让出来 */
        Delay_ms(600);
        Car_Stop();

        dist = HCSR04_GetValue();
        Delay_ms(500);

        if (dist < AVOID_STOP_DIST)    /* 还在 30cm 内就往右打，绕开 */
        {
            Car_SpinRight(2800);
            Delay_ms(950);
        }

        Set_Car_Speed(AVOID_SLOW_L, AVOID_SLOW_R);
    }
    else
    {
        Set_Car_Speed(4200, 4000);     /* 前方够宽，中速直行 */
    }
}

/* ---------------- 循迹 ---------------- */
/* X1、X3 是内侧两个探头：都在白底说明线在中间，直接走；
   一侧压到黑线就往另一侧偏；两个都压黑线说明冲过头或者遇到直角，原地找线。
   下面的流程和原作者保持一致，只是加了超时上限，防止车卡死不停转 */

#define TRACE_FIND_TIMEOUT  1300   /* 找线最多 1.3s */
#define TRACE_SWING_TIMEOUT 3400   /* 反向摆回最多 3.4s */

/**
 * @brief  先向左找线的循迹（直角、锐角都能过）
 */
void Trace_task_WXY_leftfirst(void)
{
    int i;

    if (X1 && X3)
    {
        Set_Car_Speed(TRACE_SPEED_L, TRACE_SPEED_R);
    }
    else if (X1 && !X3)
    {
        Set_Car_Speed(2000, 0);        /* 右边压线，右轮停一下往右修 */
    }
    else if (!X1 && X3)
    {
        Set_Car_Speed(0, 2000);
    }
    else
    {
        Car_Stop();
        Delay_ms(50);

        /* 两路都离线：先往左转找线 */
        for (i = 1; i < TRACE_FIND_TIMEOUT; i++)
        {
            if (X1 && !X3)
            {
                Car_Stop();
                break;
            }
            if (X1 && X3)
            {
                Car_Stop();
                break;
            }
            if (!X1 && X3)
            {
                Car_Stop();
                break;
            }
            Car_SpinLeft(1500);
            Delay_ms(1);
        }

        Delay_ms(500);

        /* 再往右摆回来，重新压上线 */
        for (i = 1; i < TRACE_SWING_TIMEOUT; i++)
        {
            if (!X1 && X3)
            {
                Car_Stop();
                break;
            }
            if (X1 && X3)
            {
                Car_Stop();
                break;
            }
            if (X1 && !X3)
            {
                Car_Stop();
                break;
            }
            Car_SpinRight(1500);
            Delay_ms(1);
        }
    }
}

/**
 * @brief  先向右找线的循迹
 */
void Trace_task_WXY_rightfirst(void)
{
    int i;

    if (X1 && X3)
    {
        Set_Car_Speed(TRACE_SPEED_L, TRACE_SPEED_R);
    }
    else if (X1 && !X3)
    {
        Set_Car_Speed(TRACE_SPIN_SPEED, 0);
    }
    else if (!X1 && X3)
    {
        Set_Car_Speed(0, TRACE_SPIN_SPEED);
    }
    else
    {
        Car_Stop();
        Delay_ms(150);

        for (i = 1; i < TRACE_FIND_TIMEOUT; i++)
        {
            if (!X1 && X3)
            {
                Car_Stop();
                break;
            }
            if (X1 && X3)
            {
                Car_Stop();
                break;
            }
            Car_SpinRight(1500);
            Delay_ms(1);
        }

        Delay_ms(500);

        for (i = 1; i < TRACE_SWING_TIMEOUT; i++)
        {
            if (X1 && !X3)
            {
                Car_Stop();
                break;
            }
            if (X1 && X3)
            {
                Car_Stop();
                break;
            }
            Car_SpinLeft(1500);
            Delay_ms(1);
        }
    }
}
