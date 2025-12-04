#ifndef MYDEFINE_H
#define MYDEFINE_H

#include "main.h"
#include "tim.h"
#include "usart.h"
#include "i2c.h"
//
#include "scheduler.h"
#include <led_app.h>
#include <mytime.h>
#include "rc522.h"
#include <usart.app.h>
#include <oled.app.h>
#include <buffer_app.h>
#include <Key.h>
#include "json_parser.h"


//
#include "oled.h"
#include "ringbuffer.h"

//
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
extern uint16_t time;
extern uint8_t ucled[5];
extern uint8_t buffer[2];



//
//extern uint16_t led_flag;
//
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_usart1_rx ;
extern DMA_HandleTypeDef hdma_usart2_rx ;


extern uint8_t uart_flag;
//extern uint8_t uart_data_buffer[256]; // ?????????????

////DMA+ringbuffer
//extern uint8_t ring_buffer_pool_x[256]; // ???λ??????????????????
//extern struct rt_ringbuffer ring_buffer_x; // ???λ?????
//extern uint8_t uart_rx_dma_buffer[256];
//extern uint8_t uart_dma_buffer[256];




extern uint8_t show_mode;
extern uint8_t identify_flag;
extern uint8_t reagent_flag;


////websocket
//extern uint8_t websocket_ringbuffer_pool[256]; // 存储和管理信息
//extern struct rt_ringbuffer websocket_ringbuffer; // 结构体生成一个缓冲区
//extern uint8_t websocket_rx_dma_buffer[256]; //接受数据
//extern uint8_t websocket_dma_buffer[256];//搬运数据

//超时解析
extern uint16_t uart_rx_index;
extern uint16_t uart_rx_ticks;
extern uint8_t uart_rx_buffer[128];
#define UART_TIMEOUT_MS 100
extern UART_HandleTypeDef huart1;
//DMA
extern uint8_t uart_rx_dma_buffer[128];
extern uint8_t websocket_rx_dma_buffer[128];


extern uint8_t uart_dma_buffer[128];
extern uint8_t websocket_dma_buffer[128];
//extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_usart1_rx ;
extern DMA_HandleTypeDef hdma_usart2_rx ;


//ringbuffer
extern uint8_t ring_buffer_pool_x[256]; // 环形缓冲区对应的线性数组
extern struct rt_ringbuffer ring_buffer_x; // 环形缓冲区
extern uint8_t uart_data_buffer[256]; // 数据处理缓冲区
extern uint8_t websocket_data_buffer[256]; // 数据处理缓冲区

//websocket
extern uint8_t ring_buffer_pool_y[256]; // 环形缓冲区对应的线性数组
extern struct rt_ringbuffer ring_buffer_y; // 环形缓冲区
extern uint8_t uart_data_buffer_A[256]; // 数据处理缓冲区
#endif


