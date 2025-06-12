#include "Fliter.h"

void LowPassFliter(uint16_t Alpha,float* Data,float Last_Data)
{
    float Now_Data = *Data;

    *Data=((10000 - Alpha) * Last_Data + Alpha * Now_Data)/10000;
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

//移动含权重平均滤波器
float CenterWeightedAvgFilter(float Data, uint8_t Dir, uint8_t window_size)
{
    #define MAX_WINDOW_SIZE 25

    static float buffer_L[MAX_WINDOW_SIZE] = {0};
    static float buffer_R[MAX_WINDOW_SIZE] = {0};
    static uint8_t index_L = 0, index_R = 0;
    static uint8_t initialized_L = 0;
    static uint8_t initialized_R = 0;

    float sum = 0.0f;
    float weight_sum = 0.0f;
    float* buffer = Dir ? buffer_R : buffer_L;
    uint8_t* index = Dir ? &index_R : &index_L;
    uint8_t* initialized = Dir ? &initialized_R : &initialized_L;

    if(window_size % 2 == 0) window_size++;
    if(window_size > MAX_WINDOW_SIZE) window_size = MAX_WINDOW_SIZE;
    if(window_size < 3) window_size = 3;

    if(*initialized == 0)
    {
        for(uint8_t i = 0; i < window_size; i++) {
            buffer[i] = Data;
        }
        *initialized = 1;
        *index = 0;
    }

    buffer[*index] = Data;
    *index = (*index + 1) % window_size;

    uint8_t latest = (*index + window_size - 1) % window_size;  // 最新数据索引

    for(uint8_t i = 0; i < window_size; i++)
    {
        // 计算距离最新数据位置的时间差
        uint8_t diff = (latest + window_size - i) % window_size;
        float weight = (float)(window_size - diff); // 距离越近权重越大，越远越小

        sum += buffer[i] * weight;
        weight_sum += weight;
    }

    return sum / weight_sum;
}

// 初始化二阶巴特沃斯低通滤波器
void butterworth_init(ButterworthFilter *filter, float cutoff_freq, float sample_freq)
{
    float wc = 2 * M_PI * cutoff_freq / sample_freq;
    float k = tan(wc / 2);
    float k_squared = k * k;
    float sqrt2 = sqrt(2.0);

    // 计算滤波器系数
    float denominator = 1 + sqrt2 * k + k_squared;
    filter->b0 = k_squared / denominator;
    filter->b1 = 2 * filter->b0;
    filter->b2 = filter->b0;
    filter->a1 = 2 * (k_squared - 1) / denominator;
    filter->a2 = (1 - sqrt2 * k + k_squared) / denominator;

    // 初始化输入输出历史值
    filter->x1 = 0;
    filter->x2 = 0;
    filter->y1 = 0;
    filter->y2 = 0;
}

// 应用二阶巴特沃斯低通滤波器
float butterworth_filter(ButterworthFilter *filter, float input)
{
    float output = filter->b0 * input + filter->b1 * filter->x1 + filter->b2 * filter->x2
                   - filter->a1 * filter->y1 - filter->a2 * filter->y2;

//    // 更新输入输出历史值
    filter->x2 = filter->x1;
    filter->x1 = input;
    filter->y2 = filter->y1;
    filter->y1 = output;

    return output;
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


// 高斯权重，中心最大，和为1。可根据需求调整
static const float gaussian_weights[GAUSSIAN_WINDOW_SIZE] = {
    0.06136f,
    0.24477f,
    0.38774f,
    0.24477f,
    0.06136f
};
/**
 * @brief 高斯滤波
 * @param input 新输入数据
 * @param buffer 用来缓存历史数据的数组，必须长度为GAUSSIAN_WINDOW_SIZE
 * @param index  当前buffer的索引指针，调用时传地址，函数更新该索引
 * @return 滤波后的数据
 */
float GaussianFilter(float input, float buffer[], uint8_t* index)
{
    buffer[*index] = input;
    (*index)++;
    if (*index >= GAUSSIAN_WINDOW_SIZE) *index = 0;

    float output = 0.0f;
    for (uint8_t i = 0; i < GAUSSIAN_WINDOW_SIZE; i++)
    {
        int idx = *index + i;
        if (idx >= GAUSSIAN_WINDOW_SIZE) idx -= GAUSSIAN_WINDOW_SIZE;
        output += buffer[idx] * gaussian_weights[i];
    }

    return output;
}
