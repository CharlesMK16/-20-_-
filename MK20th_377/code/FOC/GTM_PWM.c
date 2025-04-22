/*********************************************************************************************************************
* TC264 Opensourec Library 即（TC264 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC264 开源库的一部分
*
* TC264 开源库 是免费软件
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
* 文件名称          gtm_pwm
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.9.4
* 适用平台          TC264D
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2023-10-17       pudding            first version
********************************************************************************************************************/
#include "GTM_PWM.h"


IfxGtm_Tom_Timer gtm_tom_timer;             // 定时器参数配置结构体
IfxGtm_Tom_PwmHl gtm_tom_pwm_a;             // A通道配置结构体
IfxGtm_Tom_PwmHl gtm_tom_pwm_b;             // B通道配置结构体
IfxGtm_Tom_PwmHl gtm_tom_pwm_c;             // C通道配置结构体

//-------------------------------------------------------------------------------------------------------------------
//  函数简介      GTM的TOM模块输出初始化
//  返回参数      无
//  使用示例      gtm_tom_pwm_init();
//  备注信息      直接初始化TOM模块为互补输出模式
//-------------------------------------------------------------------------------------------------------------------
void gtm_tom_pwm_init(void)
{
    IfxGtm_Tom_Timer_Config timerConfig;
    IfxGtm_Tom_PwmHl_Config pwmHlConfig;

    // **********************************初始化GTM模块时钟**********************************
    Ifx_GTM *gtm = &MODULE_GTM;                                                             // 获取GTM模块地址
    IfxGtm_enable(gtm);                                                                     // 使能GTM模块
    IfxGtm_Cmu_setClkFrequency(gtm, IfxGtm_Cmu_Clk_0, IfxGtm_Cmu_getGclkFrequency(gtm));    // 设置模块时钟源
    IfxGtm_Cmu_enableClocks(gtm, IFXGTM_CMU_CLKEN_FXCLK | IFXGTM_CMU_CLKEN_CLK0);           // 使能模块时钟

    // **********************************初始化GTM模块基本参数**********************************
    IfxGtm_Tom_Timer_initConfig(&timerConfig, &MODULE_GTM);                                 // TOM模块参数初始化（设置默认参数，如需要修改可以在下面重新设置）
    timerConfig.tom                             = IfxGtm_Tom_0;                             // 选择TOM0模块 可选TOM1
    timerConfig.timerChannel                    = IfxGtm_Tom_Ch_0;                          // 使用通道0作为计数通道(其他通道直接与该通道计数器比较从而输出信号) 选择后不可使用该通道作为PWM输出通道 但该通道可以输出中断脉冲信号
    timerConfig.base.frequency                  = GTM_TOM_FREQUENCY;                        // 设置PWM频率 20000则代表输出20Khz的PWM信号
    timerConfig.base.isrPriority                = GTM_TOM_ISR_PRIORITY;                     // 设置中断优先级 通过中断优先级找到中断服务函数的位置并执行
    timerConfig.base.isrProvider                = GTM_TOM_INT_SERVICE;                      // 设置TOM模块的中断响应核心
    timerConfig.base.minResolution              = 0;                                        // 设置中断最小分辨率 范围为0-frequency 0则不触发中断 其他则代表输出多少个周期触发一次中断
    timerConfig.base.countDir                   = IfxStdIf_Timer_CountDir_up;               // 设置定时器计数方式为向上计数
    IfxGtm_Tom_Timer_init(&gtm_tom_timer, &timerConfig);                                    // 调用配置函数使配置参数生效

    // **********************************初始化互补PWM输出参数**********************************
    IfxGtm_Tom_ToutMapP a_phase_up_bridge_pin   = &A_PHASE_PIN_H;                           // a相上桥引脚参数指针
    IfxGtm_Tom_ToutMapP b_phase_up_bridge_pin   = &B_PHASE_PIN_H;                           // b相上桥引脚参数指针
    IfxGtm_Tom_ToutMapP c_phase_up_bridge_pin   = &C_PHASE_PIN_H;                           // c相上桥引脚参数指针
    IfxGtm_Tom_ToutMapP a_phase_down_bridge_pin = &A_PHASE_PIN_L;                           // a相下桥引脚参数指针
    IfxGtm_Tom_ToutMapP b_phase_down_bridge_pin = &B_PHASE_PIN_L;                           // b相下桥引脚参数指针
    IfxGtm_Tom_ToutMapP c_phase_down_bridge_pin = &C_PHASE_PIN_L;                           // c相下桥引脚参数指针

    pwmHlConfig.timer                 = &gtm_tom_timer;                                     // 选择上面初始化过的定时器
    pwmHlConfig.tom                   = timerConfig.tom;                                    // 选择模块
    pwmHlConfig.base.deadtime         = 0.0000002;                                          // 配置死区值 单位为秒0.0000002
    pwmHlConfig.base.minPulse         = 0.0;                                                // 配置最小电平持续时间 也就是占空比区间 单位秒 不需要则设置0
    pwmHlConfig.base.channelCount     = 1;                                                  // 配置通道数 一个通道对应一对互补引脚 没有把三对引脚一起初始化的原因是需要分开设置占空比 所以要用不同的结构体保存参数
    pwmHlConfig.base.emergencyEnabled = FALSE;                                              // 刹车失能 需要链接其他模块才能使用刹车 作用不大
    pwmHlConfig.base.outputMode       = IfxPort_OutputMode_pushPull;                        // 配置PWM引脚模式为推挽输出
    pwmHlConfig.base.outputDriver     = IfxPort_PadDriver_cmosAutomotiveSpeed1;             // 配置引脚输出速率
    pwmHlConfig.base.ccxActiveState   = Ifx_ActiveState_low;                                // 配置上桥引脚初始电平
    pwmHlConfig.base.coutxActiveState = Ifx_ActiveState_low;                                // 配置下桥引脚初始电平
    pwmHlConfig.initPins              = TRUE;                                               // 引脚初始化使能

    // **********************************配置A相输出参数**********************************
    pwmHlConfig.ccx                   = &a_phase_up_bridge_pin;                             // 绑定上桥引脚
    pwmHlConfig.coutx                 = &a_phase_down_bridge_pin;                           // 绑定下桥引脚
    IfxGtm_Tom_PwmHl_init(&gtm_tom_pwm_a, &pwmHlConfig);                                    // 调用配置函数使配置参数生效
    IfxGtm_Tom_PwmHl_setMode(&gtm_tom_pwm_a, Ifx_Pwm_Mode_centerAligned);                   // 配置PWM输出模式为中心对齐模式

    // **********************************配置B相输出参数**********************************
    pwmHlConfig.ccx                   = &b_phase_up_bridge_pin;                             // 绑定上桥引脚
    pwmHlConfig.coutx                 = &b_phase_down_bridge_pin;                           // 绑定下桥引脚
    IfxGtm_Tom_PwmHl_init(&gtm_tom_pwm_b, &pwmHlConfig);                                    // 调用配置函数使配置参数生效
    IfxGtm_Tom_PwmHl_setMode(&gtm_tom_pwm_b, Ifx_Pwm_Mode_centerAligned);                   // 配置PWM输出模式为中心对齐模式

    // **********************************配置C相输出参数**********************************
    pwmHlConfig.ccx                   = &c_phase_up_bridge_pin;                             // 绑定上桥引脚
    pwmHlConfig.coutx                 = &c_phase_down_bridge_pin;                           // 绑定下桥引脚
    IfxGtm_Tom_PwmHl_init(&gtm_tom_pwm_c, &pwmHlConfig);                                    // 调用配置函数使配置参数生效
    IfxGtm_Tom_PwmHl_setMode(&gtm_tom_pwm_c, Ifx_Pwm_Mode_centerAligned);                   // 配置PWM输出模式为中心对齐模式

    IfxGtm_Tom_Timer_run(&gtm_tom_timer);                                                   // 启动定时器
}

//-------------------------------------------------------------------------------------------------------------------
//  函数简介      TOM模块占空比输出
//  参数说明      a_phase_duty    A相占空比 范围 0 - 100 代表 0% - 100%
//  参数说明      b_phase_duty    B相占空比 范围 0 - 100 代表 0% - 100%
//  参数说明      c_phase_duty    C相占空比 范围 0 - 100 代表 0% - 100%
//  返回参数      无
//  使用示例      gtm_output_pwm(22.3f, 50.6f, 70);
//  备注信息
//-------------------------------------------------------------------------------------------------------------------
void gtm_output_pwm(float a_phase_duty, float b_phase_duty, float c_phase_duty)
{
    IfxGtm_Tom_Timer *timer = &gtm_tom_timer;                                               // 绑定定时器模块
    uint32 period_value, duty_value_a, duty_value_b, duty_value_c;                          // 定义临时变量

    period_value = IfxGtm_Tom_Timer_getPeriod(timer);                                       // 获取周期值  占空比 = 比较值 ÷ 定时器周期值

    duty_value_a = ((uint32)((float)period_value * ((100 - a_phase_duty) / 100)));              // 通过传参的占空比计算A相通道比较值
    duty_value_b = ((uint32)((float)period_value * ((100 - b_phase_duty) / 100)));              // 通过传参的占空比计算B相通道比较值
    duty_value_c = ((uint32)((float)period_value * ((100 - c_phase_duty) / 100)));              // 通过传参的占空比计算C相通道比较值

    IfxGtm_Tom_Timer_disableUpdate(timer);                                                  // 设置比较值前先禁用更新
    IfxGtm_Tom_PwmHl_setOnTime(&gtm_tom_pwm_a, &duty_value_a);                              // 设置A相比较值
    IfxGtm_Tom_PwmHl_setOnTime(&gtm_tom_pwm_b, &duty_value_b);                              // 设置B相比较值
    IfxGtm_Tom_PwmHl_setOnTime(&gtm_tom_pwm_c, &duty_value_c);                              // 设置C相比较值
    IfxGtm_Tom_Timer_applyUpdate(timer);                                                    // 启用更新
}

