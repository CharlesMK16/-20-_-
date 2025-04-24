#include "zf_common_headfile.h"

extern uint8_t Wireless_Flag,Start_Flag,IMU_Flag,Limit_Flag;

extern float Target,Angle;

#define Key_1 P20_0
#define Key_2 P15_6
#define Key_3 P20_3
#define Key_4 P14_8
#define Key_5 P20_8

#define Switch1 P21_4
#define Switch2 P21_5

#define A_H           (IfxGtm_ATOM0_0_TOUT48_P22_1_OUT)    // 电机A相上桥控制引脚
#define A_L           (IfxGtm_ATOM0_1_TOUT47_P22_0_OUT)    // 电机A相下桥控制引脚
#define B_H           (IfxGtm_ATOM0_4_TOUT50_P22_3_OUT)   // 电机B相上桥控制引脚
#define B_L           (IfxGtm_ATOM0_3_TOUT49_P22_2_OUT)   // 电机B相下桥控制引脚
#define C_H           (IfxGtm_ATOM0_5_TOUT40_P32_4_OUT)    // 电机C相上桥控制引脚
#define C_L           (IfxGtm_ATOM0_6_TOUT42_P23_1_OUT)    // 电机C相下桥控制引脚

#define X_H           (IfxGtm_ATOM1_0_TOUT87_P14_7_OUT)    // 电机X相上桥控制引脚
#define X_L           (IfxGtm_ATOM1_1_TOUT79_P15_8_OUT)    // 电机X相下桥控制引脚
#define Y_H           (IfxGtm_ATOM1_2_TOUT104_P10_2_OUT)   // 电机Y相上桥控制引脚
#define Y_L           (IfxGtm_ATOM1_3_TOUT105_P10_3_OUT)   // 电机Y相下桥控制引脚
#define Z_H           (IfxGtm_ATOM1_4_TOUT102_P10_0_OUT)    // 电机Z相上桥控制引脚
#define Z_L           (IfxGtm_ATOM1_5_TOUT110_P10_8_OUT)    // 电机Z相下桥控制引脚

#define Motor_FREQ    30000

#define SERVOA        ATOM2_CH3_P00_12  //左前
#define SERVOB        ATOM3_CH0_P33_4   //左后
#define SERVOC        ATOM2_CH6_P11_11  //右前
#define SERVOD        ATOM3_CH5_P11_10  //右后



