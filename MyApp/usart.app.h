#ifndef USART
#define USART

#include "mydefine.h"
int my_printf(UART_HandleTypeDef* huart,const char *format,...);
void uart_init(void);
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size);
void uart_task(void);
void websocket_task(void);
#endif
