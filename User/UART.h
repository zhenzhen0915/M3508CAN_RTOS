#ifndef UART_H
#define UART_H

void UART_Init(char *UART_Rx_Buffer);
void UART_Transmit(char *UART_Tx_Buffer);

void UART_Transmit_Motor_Data(int16_t angle, int16_t speed);

#endif
