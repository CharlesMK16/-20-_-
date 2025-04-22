#ifndef _GTM_ATOM_PWM_H_
#define _GTM_ATOM_PWM_H_
#include "IfxGtm_reg.h"
#include "IfxGtm_cfg.h"
#include "Gtm\Atom\PwmHl\IfxGtm_Atom_PwmHl.h"
#include "MyDevice.h"

#define GTM_ATOM_INT_SERVICE     (IfxSrc_Tos_cpu0)                   // 定义GTM_ATOM通道中断服务类型，即中断是由谁响应处理 IfxSrc_Tos_cpu0 IfxSrc_Tos_cpu1 IfxSrc_Tos_dma  不可设置为其他值
#define GTM_ATOM_ISR_PRIORITY    (0)                                // 定义GTM_ATOM通道中断优先级 优先级范围1-255 越大优先级越高

extern IfxGtm_Atom_Timer gtm_atomL_timer;             // 定时器参数配置结构体
extern IfxGtm_Atom_Timer gtm_atomR_timer;             // 定时器参数配置结构体

void gtm_atom_pwmL_init(void);
void gtm_atom_pwmR_init(void);
void gtm_output_atom_pwmL     (float a_phase_duty, float b_phase_duty, float c_phase_duty);
void gtm_output_atom_pwmR     (float a_phase_duty, float b_phase_duty, float c_phase_duty);



#endif
