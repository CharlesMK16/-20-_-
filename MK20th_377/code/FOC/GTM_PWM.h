#ifndef _GTM_PWM_H_
#define _GTM_PWM_H_
#include "IfxGtm_reg.h"
#include "IfxGtm_cfg.h"
#include "Gtm\Tom\PwmHl\IfxGtm_Tom_PwmHl.h"
#include "MyDevice.h"

#define A_PHASE_PIN_H           (IfxGtm_TOM0_8_TOUT48_P22_1_OUT)    // 电机A相上桥控制引脚
#define A_PHASE_PIN_L           (IfxGtm_TOM0_9_TOUT47_P22_0_OUT)    // 电机A相下桥控制引脚
#define B_PHASE_PIN_H           (IfxGtm_TOM0_12_TOUT50_P22_3_OUT)   // 电机B相上桥控制引脚
#define B_PHASE_PIN_L           (IfxGtm_TOM0_11_TOUT49_P22_2_OUT)   // 电机B相下桥控制引脚
#define C_PHASE_PIN_H           (IfxGtm_TOM0_5_TOUT40_P32_4_OUT)    // 电机C相上桥控制引脚
#define C_PHASE_PIN_L           (IfxGtm_TOM0_6_TOUT42_P23_1_OUT)    // 电机C相下桥控制引脚
//
//#define A_PHASE_PIN_H           (IfxGtm_TOM0_3_TOUT105_P10_3_OUT)    // 电机A相上桥控制引脚IfxGtm_TOM1_2_TOUT79_P15_8_OUT
//#define A_PHASE_PIN_L           (IfxGtm_TOM1_0_TOUT77_P15_6_OUT)    // 电机A相下桥控制引脚IfxGtm_TOM1_2_TOUT20_P00_11_OUT
//#define B_PHASE_PIN_H           (IfxGtm_TOM1_15_TOUT7_P02_7_OUT)   // 电机B相上桥控制引脚IfxGtm_TOM1_3_TOUT21_P00_12_OUT
//#define B_PHASE_PIN_L           (IfxGtm_TOM1_1_TOUT78_P15_7_OUT)   // 电机B相下桥控制引脚IfxGtm_TOM1_4_TOUT22_P33_0_OUT
//#define C_PHASE_PIN_H           (IfxGtm_TOM1_13_TOUT65_P20_9_OUT)    // 电机C相上桥控制引脚IfxGtm_TOM1_5_TOUT23_P33_1_OUT
//#define C_PHASE_PIN_L           (IfxGtm_TOM0_2_TOUT104_P10_2_OUT)    // 电机C相下桥控制引脚IfxGtm_TOM1_6_TOUT24_P33_2_OUT

#define GTM_TOM_FREQUENCY       (30000)                             // PWM频率
#define GTM_TOM_INT_SERVICE     (IfxSrc_Tos_cpu2)                   // 定义GTM_TOM通道中断服务类型，即中断是由谁响应处理 IfxSrc_Tos_cpu0 IfxSrc_Tos_cpu1 IfxSrc_Tos_dma  不可设置为其他值
#define GTM_TOM_ISR_PRIORITY    (71)                                // 定义GTM_TOM通道中断优先级 优先级范围1-255 越大优先级越高

extern IfxGtm_Tom_Timer gtm_tom_timer;             // 定时器参数配置结构体

void gtm_tom_pwm_init   (void);
void gtm_output_pwm     (float a_phase_duty, float b_phase_duty, float c_phase_duty);



#endif
