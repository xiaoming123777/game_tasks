#include "trace.h"

/* 四个探头在 MX_GPIO_Init 里已经配成下拉输入，这里只做一个状态汇总，
 * 方便调试时一次性看四路电平 */

void Trace_Init(void)
{
    /* 无额外硬件初始化，GPIO 由 CubeMX 生成的 MX_GPIO_Init 完成 */
}

/**
 * @brief  把四路电平打包成一个字节，bit0~bit3 依次是 X1~X4
 */
uint8_t Trace_ReadMask(void)
{
    uint8_t mask = 0;

    if (X1) mask |= 0x01;
    if (X2) mask |= 0x02;
    if (X3) mask |= 0x04;
    if (X4) mask |= 0x08;

    return mask;
}
