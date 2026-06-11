//#include "stm32f4xx_hal_uart.h"
#include "usart.h"
#include "cmd_queue.h"
//
// Created by god on 2026/6/9.
//
typedef enum {
    UART_TX_IDLE = 0,
    UART_TX_BUSY = 1,
} UartTxState;

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart6;
extern uint8_t RxCmd[];
extern volatile UartTxState mot_tx_state;     // USART1 (电机) 的 TX 状态
extern volatile UartTxState usart6_tx_state;  // USART6 (PC) 的 TX 状态
extern CmdQueue   cmd_queue;    // 命令队列（STM32→电机）
extern ReplyQueue reply_queue;  // 回复队列（电机→STM32)
extern uint8_t RxBuf_usart1[255];  // USART1 RX 缓冲区（收电机回复）
//void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
//{
  //  HAL_UART_Transmit_DMA(&huart6,RxCmd,255);
    //HAL_UART_Receive_DMA(&huart1, RxCmd,255);
//}
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart,uint16_t Size)
{
    if (huart == &huart1)
    {
        HAL_UART_Transmit_DMA(&huart6,RxCmd,Size);
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1,RxCmd,255);
    }
}

