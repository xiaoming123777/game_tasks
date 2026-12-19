#include "oled_iic.h"

/* 72MHz 下 HAL_GPIO_WritePin 本身的几条指令就够 SSD1306 用了，
   这里再补几个空操作，确保 SCL 高电平时间不少于 1us */

void IIC_Delay(void)
{
    volatile uint8_t t = 4;

    while (t--)
    {
    }
}

void I2C_Start(void)
{
    OLED_SDA_H();
    OLED_SCL_H();
    IIC_Delay();
    OLED_SDA_L();
    IIC_Delay();
    OLED_SCL_L();
    IIC_Delay();
}

void I2C_Stop(void)
{
    OLED_SDA_L();
    OLED_SCL_H();
    IIC_Delay();
    OLED_SDA_H();
    IIC_Delay();
}

void I2C_WaitAck(void)
{
    OLED_SDA_H();       /* 释放 SDA，让从机拉低应答 */
    IIC_Delay();
    OLED_SCL_H();
    IIC_Delay();
    OLED_SCL_L();
    IIC_Delay();
}

/**
 * @brief  高位在前发一个字节
 */
void Send_Byte(uint8_t dat)
{
    uint8_t i;

    for (i = 0; i < 8; i++)
    {
        if (dat & 0x80)
        {
            OLED_SDA_H();
        }
        else
        {
            OLED_SDA_L();
        }
        IIC_Delay();
        OLED_SCL_H();
        IIC_Delay();
        OLED_SCL_L();
        dat <<= 1;
    }
}
