#ifndef __FLITER_H
#define __FLITER_H

#include "MyDevice.h"

#define GAUSSIAN_WINDOW_SIZE 5
typedef struct
{
    float LastP;//上次估算协方差
    float Now_P;//当前估算协方差
    float out;//卡尔曼滤波器输出
    float Kg;//卡尔曼增益
    float Q;//过程噪声协方差
    float R;//观测噪声协方差
}KFP;

typedef struct {
    float a1, a2;    // 反馈系数
    float b0, b1, b2; // 前向系数
    float x1, x2;     // 上一次的输入
    float y1, y2;     // 上一次的输出
} IIR2_Filter_t;

// 二阶巴特沃斯滤波器初始化，参数系数需要设计得到后填入
void IIR2_Init(IIR2_Filter_t* filter);
float IIR2_Filter_Calc(IIR2_Filter_t* filter, float input);
void HighPassFliter(uint8 Alpha, float* Data, float Last_Raw);
void LowPassFliter(uint16_t Alpha,float* Data,float Last_Data);
float DualLowPassFliter(uint8_t Alpha, float Data);
float kalmanFilter(KFP *kfp,float input);
float CenterWeightedAvgFilter(float Data, uint8_t Dir, uint8_t window_size);
float GaussianFilter(float input, float buffer[], uint8_t* index);

#endif
