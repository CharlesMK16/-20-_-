#ifndef __FLITER_H
#define __FLITER_H

#include "MyDevice.h"

typedef struct
{
    float LastP;//上次估算协方差
    float Now_P;//当前估算协方差
    float out;//卡尔曼滤波器输出
    float Kg;//卡尔曼增益
    float Q;//过程噪声协方差
    float R;//观测噪声协方差
}KFP;

void HighPassFliter(uint8 Alpha, float* Data, float Last_Raw);
void LowPassFliter(uint8 Alpha,float* Data,float Last_Data);
float DualLowPassFliter(uint8_t Alpha, float Data);
float kalmanFilter(KFP *kfp,float input);

#endif
