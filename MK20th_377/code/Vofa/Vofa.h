#ifndef __VOFA_H
#define __VOFA_H

#include "zf_common_headfile.h"

extern uint8 uart_get_data[64];                                                        // 串口接收数据缓冲区
extern uint8 fifo_get_data[64];                                                        // fifo 输出读出缓冲区
extern uint8  get_data;                                                            // 接收数据变量
extern uint32 fifo_data_count;                                                     // fifo 数据个数
extern fifo_struct uart_data_fifo;

void vofa_Send_4(int16 a,int16 b,int16 c,int16 d,int16 e);
void vofa_Send_5(int16 a,float b,float c,float d,float e,float f);
void vofa_Send_7(int16 a,float b,float c,float d,float e,float f,float g,float h);
void uart_rx_interrupt_handler(void);

#endif
