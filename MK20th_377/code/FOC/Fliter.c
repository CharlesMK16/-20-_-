#include "Fliter.h"

void LowPassFliter(uint8 Alpha,float* Data,float Last_Data)
{
//    if(fabs(*Data-Last_Data)>0.2*fabs(Last_Data)) Alpha = 98;//特别大尖峰
//    else if(fabs(*Data-Last_Data)>0.4*fabs(Last_Data))Alpha = 100;

    *Data=(Alpha*Last_Data+(100-Alpha)*(*Data))/100;
}

float DualLowPassFliter(uint8_t Alpha, float Data)
{
    static float Last_Data = 0, Next_Data = 0, Now_Data = 0;

    Next_Data = Data;

    Data = ((50 - Alpha / 2) * Last_Data + Alpha * Data + (50 - Alpha / 2) * Next_Data ) / 100;

    Last_Data = Now_Data;
    Now_Data = Next_Data;

    return Data;
}
/*----------------------------------------------------------
 * 函数名称：HighPassFliter
 * 功能说明：带动态阈值调整的一阶高通滤波器
 * 参数说明：
 *   Alpha    - 基础滤波系数 (0-100)，值越小高频通过越多
 *   Data     - [输入/输出] 当前采样数据指针
 *   Last_Raw - [输入/输出] 上一次的原始数据
 * 注意事项：
 *   1. Alpha参数需根据传感器噪声特性调整，典型值范围30-70
 *   2. 动态阈值系数(0.2,0.4)可根据实际信号特征调整
 *   3. 适用于需要抑制低频漂移的角速度、加速度信号处理
 *---------------------------------------------------------*/
void HighPassFliter(uint8 Alpha, float* Data, float Last_Raw)
{
    // 当前原始数据值
    float current_raw = *Data;

    // 计算本次变化量
    float delta = current_raw - Last_Raw;

    // 动态调整滤波系数（根据信号变化剧烈程度）
    // 当变化量超过前值的40%时，判定为剧烈运动，增强高频通过性
    if(fabs(delta) > 0.4f * fabs(Last_Raw)) {
        Alpha = 30;  // 降低Alpha使更多高频通过
    }
    // 当变化量超过前值的20%时，适度调整
    else if(fabs(delta) > 0.2f * fabs(Last_Raw)) {
        Alpha = (uint8)(Alpha * 0.7f); // 原系数的70%
    }

    // 一阶高通滤波核心公式：
    // y[n] = α*y[n-1] + (1-α)*(x[n]-x[n-1])
    // 其中α=Alpha/100，为方便整数运算保持百分比形式
    *Data = (Alpha*(*Data) + (100-Alpha)*delta) / 100.0f;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     一阶卡尔曼滤波
// 参数说明     *kfp            卡尔曼滤波结构体
// 参数说明     input           输入需要滤波的数据
// 返回参数     float           滤波之后的结果
// 使用示例     static KFP KFP_encoder_1={0.02,0,0,0,0.001,0.015};
//             encoder_data_1=kalmanFilter(&KFP_encoder_1,*encoder_data_1);
// 备注信息
// 作    者     HSB
// 修改时间     2024 - 01
//-------------------------------------------------------------------------------------------------------------------
float kalmanFilter(KFP *kfp,float input)
 {
     //预测协方差方程：k时刻系统估算协方差 = k-1时刻的系统协方差 + 过程噪声协方差
     kfp->Now_P = kfp->LastP + kfp->Q;
     //卡尔曼增益方程：卡尔曼增益 = k时刻系统估算协方差 / （k时刻系统估算协方差 + 观测噪声协方差）
     kfp->Kg = kfp->Now_P / (kfp->Now_P + kfp->R);
     //更新最优值方程：k时刻状态变量的最优值 = 状态变量的预测值 + 卡尔曼增益 * （测量值 - 状态变量的预测值）
     kfp->out = kfp->out + kfp->Kg * (input -kfp->out);//因为这一次的预测值就是上一次的输出值
     //更新协方差方程: 本次的系统协方差付给 kfp->LastP 威下一次运算准备。
     kfp->LastP = (1-kfp->Kg) * kfp->Now_P;
     return kfp->out;
 }
