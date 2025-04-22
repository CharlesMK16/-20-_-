#include "GTM_PWM_ATOM.h"


IfxGtm_Atom_Timer gtm_atomL_timer;             // 定时器参数配置结构体
IfxGtm_Atom_Timer gtm_atomR_timer;             // 定时器参数配置结构体

IfxGtm_Atom_PwmHl gtm_atom_pwm_a;             // A通道配置结构体
IfxGtm_Atom_PwmHl gtm_atom_pwm_b;             // B通道配置结构体
IfxGtm_Atom_PwmHl gtm_atom_pwm_c;             // C通道配置结构体

IfxGtm_Atom_PwmHl gtm_atom_pwm_x;             // A通道配置结构体
IfxGtm_Atom_PwmHl gtm_atom_pwm_y;             // B通道配置结构体
IfxGtm_Atom_PwmHl gtm_atom_pwm_z;             // C通道配置结构体

//-------------------------------------------------------------------------------------------------------------------
//  函数简介      GTM的ATOM模块输出初始化
//  返回参数      无
//  使用示例      gtm_atom_pwmL_init();
//  备注信息      直接初始化TOM模块为互补输出模式
//-------------------------------------------------------------------------------------------------------------------
void gtm_atom_pwmL_init(void)
{
    IfxGtm_Atom_Timer_Config timerConfig;
    IfxGtm_Atom_PwmHl_Config pwmHlConfig;

    // **********************************初始化GTM模块时钟**********************************
    Ifx_GTM *gtm = &MODULE_GTM;                                                             // 获取GTM模块地址
    IfxGtm_enable(gtm);                                                                     // 使能GTM模块
    IfxGtm_Cmu_setClkFrequency(gtm, IfxGtm_Cmu_Clk_3, IfxGtm_Cmu_getGclkFrequency(gtm));    // 设置模块时钟源
    IfxGtm_Cmu_enableClocks(gtm, IFXGTM_CMU_CLKEN_FXCLK | IFXGTM_CMU_CLKEN_CLK3);           // 使能模块时钟

    // **********************************初始化GTM模块基本参数**********************************
    IfxGtm_Atom_Timer_initConfig(&timerConfig, &MODULE_GTM);                                 // ATOM模块参数初始化（设置默认参数，如需要修改可以在下面重新设置）
    timerConfig.atom                            = IfxGtm_Atom_0;                             // 选择ATOM0模块 可选ATOM1
    timerConfig.timerChannel                    = IfxGtm_Atom_Ch_2;                          // 使用通道2作为计数通道(其他通道直接与该通道计数器比较从而输出信号) 选择后不可使用该通道作为PWM输出通道 但该通道可以输出中断脉冲信号
    timerConfig.clock                           = IfxGtm_Cmu_Clk_3;                          //时钟设置为clk1，和逐飞库clk0分开
    timerConfig.base.frequency                  = Motor_FREQ;                                // 设置PWM频率 20000则代表输出20Khz的PWM信号
    timerConfig.base.isrPriority                = GTM_ATOM_ISR_PRIORITY;                     // 设置中断优先级 通过中断优先级找到中断服务函数的位置并执行
    timerConfig.base.isrProvider                = GTM_ATOM_INT_SERVICE;                      // 设置TOM模块的中断响应核心
    timerConfig.base.minResolution              = 0;                                        // 设置中断最小分辨率 范围为0-frequency 0则不触发中断 其他则代表输出多少个周期触发一次中断
    timerConfig.base.countDir                   = IfxStdIf_Timer_CountDir_up;               // 设置定时器计数方式为向上计数
    IfxGtm_Atom_Timer_init(&gtm_atomL_timer, &timerConfig);                                    // 调用配置函数使配置参数生效

    // **********************************初始化互补PWM输出参数**********************************
    IfxGtm_Atom_ToutMapP a_phase_up_bridge_pin   = &A_H;                           // a相上桥引脚参数指针
    IfxGtm_Atom_ToutMapP b_phase_up_bridge_pin   = &B_H;                           // b相上桥引脚参数指针
    IfxGtm_Atom_ToutMapP c_phase_up_bridge_pin   = &C_H;                           // c相上桥引脚参数指针
    IfxGtm_Atom_ToutMapP a_phase_down_bridge_pin = &A_L;                           // a相下桥引脚参数指针
    IfxGtm_Atom_ToutMapP b_phase_down_bridge_pin = &B_L;                           // b相下桥引脚参数指针
    IfxGtm_Atom_ToutMapP c_phase_down_bridge_pin = &C_L;                           // c相下桥引脚参数指针

    pwmHlConfig.timer                 = &gtm_atomL_timer;                                     // 选择上面初始化过的定时器
    pwmHlConfig.atom                   = timerConfig.atom;                                    // 选择模块
    pwmHlConfig.base.deadtime         = 0.0000002;                                                  // 配置死区值 单位为秒
    pwmHlConfig.base.minPulse         = 0;                                                  // 配置最小电平持续时间 也就是占空比区间 单位秒 不需要则设置0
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
    IfxGtm_Atom_PwmHl_init(&gtm_atom_pwm_a, &pwmHlConfig);                                    // 调用配置函数使配置参数生效
    IfxGtm_Atom_PwmHl_setMode(&gtm_atom_pwm_a, Ifx_Pwm_Mode_centerAligned);                   // 配置PWM输出模式为中心对齐模式

    // **********************************配置B相输出参数**********************************
    pwmHlConfig.ccx                   = &b_phase_up_bridge_pin;                             // 绑定上桥引脚
    pwmHlConfig.coutx                 = &b_phase_down_bridge_pin;                           // 绑定下桥引脚
    IfxGtm_Atom_PwmHl_init(&gtm_atom_pwm_b, &pwmHlConfig);                                    // 调用配置函数使配置参数生效
    IfxGtm_Atom_PwmHl_setMode(&gtm_atom_pwm_b, Ifx_Pwm_Mode_centerAligned);                   // 配置PWM输出模式为中心对齐模式

    // **********************************配置C相输出参数**********************************
    pwmHlConfig.ccx                   = &c_phase_up_bridge_pin;                             // 绑定上桥引脚
    pwmHlConfig.coutx                 = &c_phase_down_bridge_pin;                           // 绑定下桥引脚
    IfxGtm_Atom_PwmHl_init(&gtm_atom_pwm_c, &pwmHlConfig);                                    // 调用配置函数使配置参数生效
    IfxGtm_Atom_PwmHl_setMode(&gtm_atom_pwm_c, Ifx_Pwm_Mode_centerAligned);                   // 配置PWM输出模式为中心对齐模式

    IfxGtm_Atom_Timer_run(&gtm_atomL_timer);                                                   // 启动定时器
}

//-------------------------------------------------------------------------------------------------------------------
//  函数简介      GTM的ATOM模块输出初始化
//  返回参数      无
//  使用示例      gtm_atom_pwmL_init();
//  备注信息      直接初始化ATOM模块为互补输出模式
//-------------------------------------------------------------------------------------------------------------------
void gtm_atom_pwmR_init(void)
{
    IfxGtm_Atom_Timer_Config timerConfig;
    IfxGtm_Atom_PwmHl_Config pwmHlConfig;

    // **********************************初始化GTM模块时钟**********************************
    Ifx_GTM *gtm = &MODULE_GTM;                                                             // 获取GTM模块地址
    IfxGtm_enable(gtm);                                                                     // 使能GTM模块
    IfxGtm_Cmu_setClkFrequency(gtm, IfxGtm_Cmu_Clk_4, IfxGtm_Cmu_getGclkFrequency(gtm));    // 设置模块时钟源
    IfxGtm_Cmu_enableClocks(gtm, IFXGTM_CMU_CLKEN_FXCLK | IFXGTM_CMU_CLKEN_CLK4);           // 使能模块时钟

    // **********************************初始化GTM模块基本参数**********************************
    IfxGtm_Atom_Timer_initConfig(&timerConfig, &MODULE_GTM);                                 // ATOM模块参数初始化（设置默认参数，如需要修改可以在下面重新设置）
    timerConfig.atom                            = IfxGtm_Atom_1;                             // 选择ATOM1模块 可选ATOM0
    timerConfig.timerChannel                    = IfxGtm_Atom_Ch_6;                          // 使用通道6作为计数通道(其他通道直接与该通道计数器比较从而输出信号) 选择后不可使用该通道作为PWM输出通道 但该通道可以输出中断脉冲信号
    timerConfig.clock                           = IfxGtm_Cmu_Clk_4;                          //时钟设置为clk2，和逐飞库clk0分开
    timerConfig.base.frequency                  = Motor_FREQ;                                // 设置PWM频率 20000则代表输出20Khz的PWM信号
    timerConfig.base.isrPriority                = GTM_ATOM_ISR_PRIORITY;                     // 设置中断优先级 通过中断优先级找到中断服务函数的位置并执行
    timerConfig.base.isrProvider                = GTM_ATOM_INT_SERVICE;                      // 设置ATOM模块的中断响应核心
    timerConfig.base.minResolution              = 0;                                        // 设置中断最小分辨率 范围为0-frequency 0则不触发中断 其他则代表输出多少个周期触发一次中断
    timerConfig.base.countDir                   = IfxStdIf_Timer_CountDir_up;               // 设置定时器计数方式为向上计数
    IfxGtm_Atom_Timer_init(&gtm_atomR_timer, &timerConfig);                                    // 调用配置函数使配置参数生效

    // **********************************初始化互补PWM输出参数**********************************
    IfxGtm_Atom_ToutMapP x_phase_up_bridge_pin   = &X_H;                           // a相上桥引脚参数指针
    IfxGtm_Atom_ToutMapP y_phase_up_bridge_pin   = &Y_H;                           // b相上桥引脚参数指针
    IfxGtm_Atom_ToutMapP z_phase_up_bridge_pin   = &Z_H;                           // c相上桥引脚参数指针
    IfxGtm_Atom_ToutMapP x_phase_down_bridge_pin = &X_L;                           // a相下桥引脚参数指针
    IfxGtm_Atom_ToutMapP y_phase_down_bridge_pin = &Y_L;                           // b相下桥引脚参数指针
    IfxGtm_Atom_ToutMapP z_phase_down_bridge_pin = &Z_L;                           // c相下桥引脚参数指针

    pwmHlConfig.timer                 = &gtm_atomR_timer;                                     // 选择上面初始化过的定时器
    pwmHlConfig.atom                   = timerConfig.atom;                                    // 选择模块
    pwmHlConfig.base.deadtime         = 0.0000002;                                                  // 配置死区值 单位为秒
    pwmHlConfig.base.minPulse         = 0;                                                  // 配置最小电平持续时间 也就是占空比区间 单位秒 不需要则设置0
    pwmHlConfig.base.channelCount     = 1;                                                  // 配置通道数 一个通道对应一对互补引脚 没有把三对引脚一起初始化的原因是需要分开设置占空比 所以要用不同的结构体保存参数
    pwmHlConfig.base.emergencyEnabled = FALSE;                                              // 刹车失能 需要链接其他模块才能使用刹车 作用不大
    pwmHlConfig.base.outputMode       = IfxPort_OutputMode_pushPull;                        // 配置PWM引脚模式为推挽输出
    pwmHlConfig.base.outputDriver     = IfxPort_PadDriver_cmosAutomotiveSpeed1;             // 配置引脚输出速率
    pwmHlConfig.base.ccxActiveState   = Ifx_ActiveState_low;                                // 配置上桥引脚初始电平
    pwmHlConfig.base.coutxActiveState = Ifx_ActiveState_low;                                // 配置下桥引脚初始电平
    pwmHlConfig.initPins              = TRUE;                                               // 引脚初始化使能

    // **********************************配置A相输出参数**********************************
    pwmHlConfig.ccx                   = &x_phase_up_bridge_pin;                             // 绑定上桥引脚
    pwmHlConfig.coutx                 = &x_phase_down_bridge_pin;                           // 绑定下桥引脚
    IfxGtm_Atom_PwmHl_init(&gtm_atom_pwm_x, &pwmHlConfig);                                    // 调用配置函数使配置参数生效
    IfxGtm_Atom_PwmHl_setMode(&gtm_atom_pwm_x, Ifx_Pwm_Mode_centerAligned);                   // 配置PWM输出模式为中心对齐模式

    // **********************************配置B相输出参数**********************************
    pwmHlConfig.ccx                   = &y_phase_up_bridge_pin;                             // 绑定上桥引脚
    pwmHlConfig.coutx                 = &y_phase_down_bridge_pin;                           // 绑定下桥引脚
    IfxGtm_Atom_PwmHl_init(&gtm_atom_pwm_y, &pwmHlConfig);                                    // 调用配置函数使配置参数生效
    IfxGtm_Atom_PwmHl_setMode(&gtm_atom_pwm_y, Ifx_Pwm_Mode_centerAligned);                   // 配置PWM输出模式为中心对齐模式

    // **********************************配置C相输出参数**********************************
    pwmHlConfig.ccx                   = &z_phase_up_bridge_pin;                             // 绑定上桥引脚
    pwmHlConfig.coutx                 = &z_phase_down_bridge_pin;                           // 绑定下桥引脚
    IfxGtm_Atom_PwmHl_init(&gtm_atom_pwm_z, &pwmHlConfig);                                    // 调用配置函数使配置参数生效
    IfxGtm_Atom_PwmHl_setMode(&gtm_atom_pwm_z, Ifx_Pwm_Mode_centerAligned);                   // 配置PWM输出模式为中心对齐模式

    IfxGtm_Atom_Timer_run(&gtm_atomR_timer);                                                   // 启动定时器
}
//-------------------------------------------------------------------------------------------------------------------
//  函数简介      ATOM模块占空比输出
//  参数说明      a_phase_duty    A相占空比 范围 0 - 100 代表 0% - 100%
//  参数说明      b_phase_duty    B相占空比 范围 0 - 100 代表 0% - 100%
//  参数说明      c_phase_duty    C相占空比 范围 0 - 100 代表 0% - 100%
//  返回参数      无
//  使用示例      gtm_output_atom_pwm(22.3f, 50.6f, 70);
//  备注信息
//-------------------------------------------------------------------------------------------------------------------
void gtm_output_atom_pwmL(float a_phase_duty, float b_phase_duty, float c_phase_duty)
{
    IfxGtm_Atom_Timer *timer;
    timer = &gtm_atomL_timer;                                               // 绑定定时器模块
    uint32 period_value, duty_value_a, duty_value_b, duty_value_c;                          // 定义临时变量

    period_value = IfxGtm_Atom_Timer_getPeriod(timer);                                       // 获取周期值  占空比 = 比较值 ÷ 定时器周期值

    duty_value_a = ((uint32)((float)period_value * ((100 - a_phase_duty) / 100)));              // 通过传参的占空比计算A相通道比较值
    duty_value_b = ((uint32)((float)period_value * ((100 - b_phase_duty) / 100)));              // 通过传参的占空比计算B相通道比较值
    duty_value_c = ((uint32)((float)period_value * ((100 - c_phase_duty) / 100)));              // 通过传参的占空比计算C相通道比较值

    IfxGtm_Atom_Timer_disableUpdate(timer);                                                  // 设置比较值前先禁用更新

    IfxGtm_Atom_PwmHl_setOnTime(&gtm_atom_pwm_a, &duty_value_a);                              // 设置A相比较值
    IfxGtm_Atom_PwmHl_setOnTime(&gtm_atom_pwm_b, &duty_value_b);                              // 设置B相比较值
    IfxGtm_Atom_PwmHl_setOnTime(&gtm_atom_pwm_c, &duty_value_c);                              // 设置C相比较值

    IfxGtm_Atom_Timer_applyUpdate(timer);                                                    // 启用更新
}

//-------------------------------------------------------------------------------------------------------------------
//  函数简介      ATOM模块占空比输出
//  参数说明      x_phase_duty    X相占空比 范围 0 - 100 代表 0% - 100%
//  参数说明      y_phase_duty    Y相占空比 范围 0 - 100 代表 0% - 100%
//  参数说明      z_phase_duty    Z相占空比 范围 0 - 100 代表 0% - 100%
//  返回参数      无
//  使用示例      gtm_output_atom_pwmR(22.3f, 50.6f, 70);
//  备注信息
//-------------------------------------------------------------------------------------------------------------------
void gtm_output_atom_pwmR(float x_phase_duty, float y_phase_duty, float z_phase_duty)
{
    IfxGtm_Atom_Timer *timer;
    timer = &gtm_atomR_timer;                                               // 绑定定时器模块
    uint32 period_value, duty_value_x, duty_value_y, duty_value_z;                          // 定义临时变量

    period_value = IfxGtm_Atom_Timer_getPeriod(timer);                                       // 获取周期值  占空比 = 比较值 ÷ 定时器周期值

    duty_value_x = ((uint32)((float)period_value * ((100 - x_phase_duty) / 100)));              // 通过传参的占空比计算X相通道比较值
    duty_value_y = ((uint32)((float)period_value * ((100 - y_phase_duty) / 100)));              // 通过传参的占空比计算Y相通道比较值
    duty_value_z = ((uint32)((float)period_value * ((100 - z_phase_duty) / 100)));              // 通过传参的占空比计算Z相通道比较值

    IfxGtm_Atom_Timer_disableUpdate(timer);                                                  // 设置比较值前先禁用更新

    IfxGtm_Atom_PwmHl_setOnTime(&gtm_atom_pwm_x, &duty_value_x);                              // 设置X相比较值
    IfxGtm_Atom_PwmHl_setOnTime(&gtm_atom_pwm_y, &duty_value_y);                              // 设置Y相比较值
    IfxGtm_Atom_PwmHl_setOnTime(&gtm_atom_pwm_z, &duty_value_z);                              // 设置Z相比较值

    IfxGtm_Atom_Timer_applyUpdate(timer);                                                    // 启用更新
}
