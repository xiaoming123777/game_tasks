#include "bt_usart.h"
#include "usart.h"

/* 串口接收走 HAL 的中断方式：先挂 1 个字节的接收，收完在回调里把数据存下来再挂下一次。
   这样主循环里读到的一直是最新指令，不会因为 OLED 刷屏慢而丢字节。 */

volatile uint8_t RxData = 0x00;
static uint8_t rx_byte = 0x00;

void BT_Init(void)
{
    HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
}

void BT_SendByte(uint8_t data)
{
    HAL_UART_Transmit(&huart1, &data, 1, 10);
}

void BT_SendString(const char *str)
{
    uint16_t len = 0;

    while (str[len] != '\0')
    {
        len++;
    }
    HAL_UART_Transmit(&huart1, (uint8_t *)str, len, 100);
}

/**
 * @brief  收到一个字节
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        RxData = rx_byte;
        HAL_UART_Receive_IT(&huart1, &rx_byte, 1);   /* 继续收下一个 */
    }
}

/**
 * @brief  溢出/校验错误时把接收重新挂上，否则串口会“哑掉”
 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        __HAL_UART_CLEAR_OREFLAG(huart);
        __HAL_UART_CLEAR_NEFLAG(huart);
        __HAL_UART_CLEAR_FEFLAG(huart);
        HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
    }
}
