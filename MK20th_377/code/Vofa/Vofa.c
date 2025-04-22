#include "Vofa.h"


uint8 uart_get_data[64];                                                        // 串口接收数据缓冲区
uint8 fifo_get_data[64];                                                        // fifo 输出读出缓冲区
uint8  get_data = 0;                                                            // 接收数据变量
uint32 fifo_data_count = 0;                                                     // fifo 数据个数

/*
 * vofa+ float通讯协议，先发出数据，最后发出四个字节的帧尾即可
 */
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     向vofa+上位机发送数据（看波形图）
// 参数说明     b~e             发送数据
// 返回参数     void
// 使用示例     vofa_Send_4(0,100,200,300,400);
// 备注信息     经调试发现第一个数据通道有时会出错，故通道1给0，不使用通道一
// 作    者     HSB
// 修改时间     2024 - 01
//-------------------------------------------------------------------------------------------------------------------
void vofa_Send_4(int16 a,int16 b,int16 c,int16 d,int16 e)
{
    uint8 cnt=0;
    float DataToSend[5];

    DataToSend[cnt++]=a;
    DataToSend[cnt++]=b;
    DataToSend[cnt++]=c;
    DataToSend[cnt++]=d;
    DataToSend[cnt++]=e;

    /*这个发送数据块的函数根据自己使用而修改*/
    //wireless_uart_send_buffer((uint8 *)DataToSend,cnt*sizeof(uint8));
    uart_write_buffer(UART_0,(uint8*)DataToSend,cnt*sizeof(float));
    uint8 tail[4] = {0x00, 0x00, 0x80, 0x7f};
    //wireless_uart_send_buffer(tail,4);
    uart_write_buffer(UART_0,tail,4);
}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     向vofa+上位机发送数据（看波形图）
// 参数说明     b~e             发送数据
// 返回参数     void
// 使用示例     vofa_Send_5(0,100,200,300,400,500);
// 备注信息     经调试发现第一个数据通道有时会出错，故通道1给0，不使用通道一
// 作    者     HSB
// 修改时间     2024 - 01
//-------------------------------------------------------------------------------------------------------------------
void vofa_Send_5(int16 a,float b,float c,float d,float e,float f)
{
    uint8 cnt=0;
    float DataToSend[6];

    DataToSend[cnt++]=a;
    DataToSend[cnt++]=b;
    DataToSend[cnt++]=c;
    DataToSend[cnt++]=d;
    DataToSend[cnt++]=e;
    DataToSend[cnt++]=f;

    /*这个发送数据块的函数根据自己使用而修改*/
    wireless_uart_send_buffer((uint8 *)DataToSend,cnt*sizeof(float));

    uint8 tail[4] = {0x00, 0x00, 0x80, 0x7f};
    wireless_uart_send_buffer(tail,4);
}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     向vofa+上位机发送数据（看波形图）
// 参数说明     b~e             发送数据
// 返回参数     void
// 使用示例     vofa_Send_7(0,100,200,300,400,500,600,700);
// 备注信息     经调试发现第一个数据通道有时会出错，故通道1给0，不使用通道一
// 作    者     HSB
// 修改时间     2024 - 01
//-------------------------------------------------------------------------------------------------------------------
void vofa_Send_7(int16 a,float b,float c,float d,float e,float f,float g,float h)
{
    uint8 cnt=0;
    float DataToSend[8];

    DataToSend[cnt++]=a;
    DataToSend[cnt++]=b;
    DataToSend[cnt++]=c;
    DataToSend[cnt++]=d;
    DataToSend[cnt++]=e;
    DataToSend[cnt++]=f;
    DataToSend[cnt++]=g;
    DataToSend[cnt++]=h;

    /*这个发送数据块的函数根据自己使用而修改*/
    wireless_uart_send_buffer((uint8 *)DataToSend,cnt*sizeof(float));

    uint8 tail[4] = {0x00, 0x00, 0x80, 0x7f};
    wireless_uart_send_buffer(tail,4);
}

