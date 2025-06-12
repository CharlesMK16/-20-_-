/*********************************************************************************************************************
* TC377 Opensourec Library 即（TC377 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC377 开源库的一部分
*
* TC377 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          cpu1_main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.9.20
* 适用平台          TC377TP
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-11-03       pudding            first version
********************************************************************************************************************/
#include "MyDevice.h"
#include "zf_common_headfile.h"
#pragma section all "cpu1_dsram"
// 将本语句与#pragma section all restore语句之间的全局变量都放在CPU1的RAM中
uint16_t tim = 0;
uint8_t Send_Flag = 0;
// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设

// **************************** 代码区域 ****************************
void core1_main(void)
{
    disable_Watchdog();                     // 关闭看门狗
    interrupt_global_enable(0);             // 打开全局中断
    // 此处编写用户代码 例如外设初始化代码等
    ips200_init(IPS200_TYPE_SPI);
    while(mt9v03x_init());
    Menu_Init();
    // 此处编写用户代码 例如外设初始化代码等
    cpu_wait_event_ready();                 // 等待所有核心初始化完毕
    while (TRUE)
    {
        // 此处编写需要循环执行的代码
        if(mt9v03x_finish_flag)
        {
            imageGrey_process();
            mt9v03x_finish_flag=0;
        }
        if(gpio_get_level(P21_5) && !Start_Flag)
        {
            ips200_show_gray_image(132, 0, (const uint8 *)mt9v03x_image, MT9V03X_W, MT9V03X_H, MT9V03X_W, MT9V03X_H, 0);

            ips200_set_font(IPS200_6X8_FONT);
            ips200_show_float(0,232,eulerAngle.pitch,3,5);
            ips200_show_float(80,232,eulerAngle.yaw,3,5);
            ips200_show_float(160,232,eulerAngle.roll,3,5);
//           ips200_show_float(0,232,Motor_Speed_L,4,2);
//            ips200_show_float(80,232,Motor_Speed_R,4,2);
            ips200_set_font(IPS200_8X16_FONT);

            ips200_show_int(132,120,Bias, 3);

            Bat_InfoShow(240,224,RGB565_YELLOW,RGB565_RED);

            for (uint8_t i = 0; i < MT9V03X_H; i++)
            {
                ips200_draw_point(centerline[i]+Show_X, i+Show_Y, RGB565_RED);//显示起点 显示中线
                ips200_draw_point(leftside[i]+Show_X, i+Show_Y, RGB565_GREEN);//显示起点 显示左边线
                ips200_draw_point(rightside[i]+Show_X, i+Show_Y, RGB565_BLUE);//显示起点 显示右边线
            }
//            vofa_Send_4(0, icm_data.gyro_x * 1000, icm_data.gyro_y * 1000, icm_data.gyro_z * 1000, 0);
//            vofa_Send_4(0, eulerAngle.yaw, eulerAngle.pitch, eulerAngle.roll, 0);
        }
        MKMenu();
         //此处编写需要循环执行的代码
    }
}
#pragma section all restore
