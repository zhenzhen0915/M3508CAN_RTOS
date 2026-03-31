#include "usart.h"
#include "dma.h"
#include "Self_CAN.h"
#include "UART.h"
#include "string.h"
#include "stdio.h"

/*变量定义*/
char UART_Rx_Buffer[256]; //UART接收缓冲区

/*基础代码*/
void UART_Init(char *UART_Rx_Buffer)
{
	HAL_UART_Receive_DMA(&huart6, (uint8_t *)UART_Rx_Buffer, strlen(UART_Rx_Buffer));
}

void UART_Transmit(char *UART_Tx_Buffer)
{
    HAL_UART_Transmit_DMA(&huart6, (uint8_t *)UART_Tx_Buffer, strlen(UART_Tx_Buffer));
    __HAL_DMA_DISABLE_IT(huart6.hdmatx,DMA_IT_HT);
}

/*传输电机数据*/
void UART_Transmit_Motor_Data(int16_t angle, int16_t speed)
{
	char Data_Tx[16];
	sprintf(Data_Tx,"%d, %d\n", angle, speed);
    HAL_UART_Transmit(&huart6, (uint8_t *)Data_Tx, strlen(Data_Tx), HAL_MAX_DELAY);
}

