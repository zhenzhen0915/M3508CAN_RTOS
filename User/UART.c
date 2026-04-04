#include "usart.h"
#include "dma.h"
#include "Self_CAN.h"
#include "UART.h"
#include "string.h"
#include "stdio.h"
#include "ctype.h"

/*变量定义*/
char UART_Rx_Buffer[64]; //UART接收缓冲区
char UART_Tx_Buffer[256];  //UART发送数据缓冲区

/*基础代码*/
void UART_Init(char *UART_Rx_Buffer)
{
	HAL_UARTEx_ReceiveToIdle_DMA(&huart6, (uint8_t *)UART_Rx_Buffer, sizeof(UART_Rx_Buffer));
	__HAL_DMA_DISABLE_IT(huart6.hdmarx,DMA_IT_HT);
}

void UART_Transmit(char *UART_Tx_Buffer)
{
    HAL_UART_Transmit_DMA(&huart6, (uint8_t *)UART_Tx_Buffer, strlen(UART_Tx_Buffer));
    __HAL_DMA_DISABLE_IT(huart6.hdmatx,DMA_IT_HT);
}

/*处理消息*/
int16_t UART_Parse_Motor_Data(char *UART_Rx_Buffer, uint16_t Buffer_Size)
{
    int16_t OutPut = 0;
    for(int i = 0; i < Buffer_Size; i++)
    {
        if((isalpha(UART_Rx_Buffer[i])) || (UART_Rx_Buffer[i]==NULL))
        {
            break;
        }
        if(isalnum(UART_Rx_Buffer[i]))
        {
            OutPut = ( OutPut * 10 ) + UART_Rx_Buffer[i] - '0';
        }
    }
    return OutPut;
}

/*传输电机数据*/
void UART_Transmit_Motor_Data(int16_t angle_3508_real, int16_t speed_3508_real, int16_t speed_3508_target,
                              int16_t speed_6020_real, int16_t speed_6020_target, int16_t angle_6020_real,
                              int16_t angle_6020_target)	//传输数据函数，VOFA+
{	
	sprintf(UART_Tx_Buffer,"channels: %d,%d,%d,%d,%d,%d,%d\n", 
            angle_3508_real, speed_3508_real, speed_3508_target, speed_6020_real, speed_6020_target, angle_6020_real, angle_6020_target);
    HAL_UART_Transmit_DMA(&huart6, (uint8_t *)UART_Tx_Buffer, strlen(UART_Tx_Buffer));
}

int16_t UART_Rx_Dispose(char *Rx_Buffer, uint16_t Size)
{
    if(Rx_Buffer[0] != NULL) 
    {
        int16_t Received_Data = UART_Parse_Motor_Data(Rx_Buffer, Size);

        if(Received_Data != 0)
        {
            if(Received_Data > 5000) //假设有效数据范围为0-5000
            {
                Received_Data = 5000;
            }
            else if(Received_Data < -5000)
            {
                Received_Data = -5000;
            }
            return Received_Data;
        }
    }

    return 0;
}

