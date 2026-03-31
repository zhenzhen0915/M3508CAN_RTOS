#ifndef UART_H
#define UART_H

extern char UART_Rx_Buffer[256]; //UART接收缓冲区

void UART_Init(char *UART_Rx_Buffer);
void UART_Transmit(char *UART_Tx_Buffer);

void UART_Transmit_Motor_Data(int16_t angle, int16_t speed);

#endif
