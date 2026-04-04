#ifndef UART_H
#define UART_H

#include <stdint.h>

extern char UART_Rx_Buffer[64]; //UART接收缓冲区
extern char UART_Tx_Buffer[256] ; //UART发送缓冲区

void UART_Init(char *UART_Rx_Buffer);
void UART_Transmit(char *UART_Tx_Buffer);

int16_t UART_Parse_Motor_Data(char *UART_Rx_Buffer, uint16_t Buffer_Size);

void UART_Transmit_Motor_Data(int16_t angle_3508_real, int16_t speed_3508_real, int16_t speed_3508_target,
                              int16_t speed_6020_real, int16_t speed_6020_target, int16_t angle_6020_real,
                              int16_t angle_6020_target);//传输数据函数，VOFA+
int16_t UART_Rx_Dispose(char *Rx_Buffer, uint16_t Size);

#endif
