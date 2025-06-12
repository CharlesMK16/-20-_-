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

// 二阶巴特沃斯低通滤波器结构体
typedef struct
{
    float b0, b1, b2;  // 分子系数
    float a1, a2;      // 分母系数
    float x1, x2;      // 前两个输入值
    float y1, y2;      // 前两个输出值
} ButterworthFilter;

void butterworth_init(ButterworthFilter *filter, float cutoff_freq, float sample_freq);
float butterworth_filter(ButterworthFilter *filter, float input);
void HighPassFliter(uint8 Alpha, float* Data, float Last_Raw);
void LowPassFliter(uint16_t Alpha,float* Data,float Last_Data);
float DualLowPassFliter(uint8_t Alpha, float Data);
float kalmanFilter(KFP *kfp,float input);
float CenterWeightedAvgFilter(float Data, uint8_t Dir, uint8_t window_size);
float GaussianFilter(float input, float buffer[], uint8_t* index);

#endif
