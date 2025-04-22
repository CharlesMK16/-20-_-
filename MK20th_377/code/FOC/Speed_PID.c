#include "Speed_PID.h"

float v_Kp=0,v_Kp_2=0,v_Ki=0.2,v_Kd=0;
#define Up_Limit    3
#define Down_Limit  -3

MKPID LPID,RPID;

float Position_PID(float Target,float Now_Data)
{
    static float Err_Sum=0,Err=0,Err_Last=0;
    float OutPut=0;

    Err=Target-Now_Data;

    if(fabs(Err)<Target/4)Err_Sum+=Err;
    else Err_Sum=0;

    OutPut=v_Kp*Err/100+v_Ki*Err_Sum/1000+v_Kd/1000*(Err-Err_Last);
    Err_Last=Err;

    if(OutPut>Up_Limit)OutPut=Up_Limit;
    else if(OutPut<Down_Limit)OutPut=Down_Limit;

    return OutPut;
}

float Increase_PID(MKPID* Motor,float Target,float Now_Data)
{
    Motor->Kp=0;
    Motor->Ki=v_Ki;
    Motor->Kd=0;

    Motor->Err = (Target - Now_Data)/10000; // 计算偏差
    Motor->OutPut += Motor->Kp * (Motor->Err-Motor->Err_Last) +
                        Motor->Ki * Motor->Err +
                        Motor->Kd * (Motor->Err-2*Motor->Err_Last+Motor->Err_Last2);

    // 限制控制输出范围
    if (Motor->OutPut > Up_Limit) Motor->OutPut = Up_Limit;
    else if (Motor->OutPut < Down_Limit) Motor->OutPut = Down_Limit;

    // 更新偏差和上一次偏差
    Motor->Err_Last2 = Motor->Err_Last;
    Motor->Err_Last  = Motor->Err;

    return Motor->OutPut;
}
