#include "Fliter.h"

void LowPassFliter(uint8 Alpha,float* Data,float Last_Data)
{
    if(fabs(*Data-Last_Data)>0.2*fabs(Last_Data)) Alpha = 98;//特别大尖峰
    else if(fabs(*Data-Last_Data)>0.4*fabs(Last_Data))Alpha = 100;

    *Data=(Alpha*Last_Data+(100-Alpha)*(*Data))/100;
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
