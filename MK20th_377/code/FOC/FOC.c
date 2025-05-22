#include "FOC.h"
#include "SVPWM_LUT.h"

float UA,UB,UC;
float Motor_Angle=0,Motor_Speed_L=0,Motor_Speed_R=0;
float Now_Angle_L = 0, Now_Angle_R = 0;

float Speed=0;

/*-------------------------------------基础函数----------------------------------------------------------------------*/

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     角度归一化
// 返回参数     归一化后的角度
// 使用示例     Normalize_Angle(3*M_PI);
// 备注信息     输入弧度，返回弧度
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
float Normalize_Angle(float Angle)
{
    while(Angle>=2*M_PI) Angle-=2*M_PI;
    while(Angle<0) Angle+=2*M_PI;

    return Angle;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     计算电角度(0-2*PI)
// 返回参数     归一化后的电角度
// 使用示例     Get_EAngle();
// 备注信息     返回弧度
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
float Get_EAngle(uint8_t Dir)
{
    static float Last_EAngle_L=0,Last_EAngle_R=0,EAngle_L=0,EAngle_R=0;

    if(!Dir)
    {
        MT6701_Get_Absolute_Angle(&Now_Angle_L,Dir);
        EAngle_L=Pole_Pairs*(Now_Angle_L-Zero_Angle_L)*M_PI/180;
    }
    else
    {
        MT6701_Get_Absolute_Angle(&Now_Angle_R,Dir);
        EAngle_R=Pole_Pairs*(Now_Angle_R-Zero_Angle_R)*M_PI/180;
    }

    if(Now_Angle_L<360&&Now_Angle_R<360&&Now_Angle_L>=0&&Now_Angle_R>=0)
    {
        if(!Dir)
        {
            Last_EAngle_L=EAngle_L;
            return Normalize_Angle(EAngle_L);
        }
        else
        {
            Last_EAngle_R = EAngle_R;
            return Normalize_Angle(EAngle_R);
        }

    }
    else
    {
        if(!Dir)return Normalize_Angle(Last_EAngle_L);
        else return Normalize_Angle(Last_EAngle_R);
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     计算电角度(0-16384)
// 返回参数     归一化后的电角度
// 使用示例     Get_EAngle();
// 备注信息     返回弧度
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
uint16_t Get_EAngle_ORIGIN(uint8_t Dir)
{
    uint16_t RAngle=0,EAngle=0;

    MT6701_Get_ORIGIN_Angle(&RAngle,Dir);

    if(!Dir)EAngle=Pole_Pairs*(RAngle-Zero_Angle_L*16384/360);
    else EAngle=Pole_Pairs*(RAngle-Zero_Angle_R*16384/360);

    while(EAngle>=16384)EAngle-=16384;
    while(EAngle<0)EAngle+=16384;

    return EAngle;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     逆帕克变换
// 返回参数     void
// 使用示例     APark(&Alpha,&Beta,Uq,Ud,EAngle);
// 备注信息
// 作    者     MK~
// 修改时间     2025 - 1
//-------------------------------------------------------------------------------------------------------------------
void APark(float* Alpha,float* Beta,const float Uq,const float Ud,float EAngle)
{
    *Alpha=-Uq*sinf(EAngle) + Ud*cosf(EAngle);
    *Beta = Uq*cosf(EAngle) + Ud*sinf(EAngle);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     逆克拉克变换
// 返回参数     void
// 使用示例     AClark(&UA,&UB,&UC,Alpha,Beta);
// 备注信息
// 作    者     MK~
// 修改时间     2025 - 1
//-------------------------------------------------------------------------------------------------------------------
void AClark(float* UA,float* UB,float* UC,float Alpha,float Beta)
{
    *UA = Alpha + Bat_Voltage/2;
    *UB = (Sqrt3/2)*Beta - (Alpha/2) + Bat_Voltage/2;
    *UC = -(Alpha/2)-(Sqrt3/2)*Beta + Bat_Voltage/2;

//    vofa_Send_4(0, *UA*100, *UB*100, *UC*100, 0);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     输出PWM
// 返回参数     void
// 使用示例     Set_PWM(UA,UB,UC,0);
// 备注信息     UAUBUC范围0-100
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
void Set_PWM(float UA,float UB,float UC,uint8_t Dir)
{
    UA=UA>100?100:UA;
    UA=UA<0?0:UA;
    UB=UB>100?100:UB;
    UB=UB<0?0:UB;
    UC=UC>100?100:UC;
    UC=UC<0?0:UC;                  //限幅0-100

    if(!Dir)
    {
        gtm_output_atom_pwmL(UA, UB, UC);
    }
    else
    {
        gtm_output_atom_pwmR(UA, UB, UC);
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     spwm驱动
// 返回参数     void
// 使用示例     SPWM_DriveMos(Uq,Ud,Angle_Now,0);
// 备注信息     Angle_Now为弧度，当前电角度
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
void SPWM_DriveMos(float Uq,float Ud,float EAngle_Now,uint8_t Dir)
{
    float Alpha,Beta,UA,UB,UC;
    EAngle_Now=Normalize_Angle(EAngle_Now);

    APark(&Alpha,&Beta,Uq,Ud,EAngle_Now);
    AClark(&UA,&UB,&UC,Alpha,Beta);

    UA*=100/Bat_Voltage;
    UB*=100/Bat_Voltage;
    UC*=100/Bat_Voltage;

    Set_PWM(UA,UB,UC,Dir);
}


//-------------------------------------------------------------------------------------------------------------------
// 函数简介     14bit svpwm驱动
// 返回参数     void
// 使用示例     AClark(&UA,&UB,&UC,Alpha,Beta);
// 备注信息
// 作    者     MK~
// 修改时间     2025 - 1
//-------------------------------------------------------------------------------------------------------------------
void SVPWM_DriveMos(float Uq,float Ud,uint16_t EAngle_Now)
{
    uint16_t EAngle_A=EAngle_Now,EAngle_B=EAngle_Now,EAngle_C=EAngle_Now;

    while(EAngle_B<  5461)EAngle_B+=16384;
    EAngle_B-=5461;

    EAngle_C+=5461;
    while(EAngle_C>=16384)EAngle_C-=16384;

    UA=SVPWM_14bit_LUT[EAngle_A]*Uq/Bat_Voltage;
    UB=SVPWM_14bit_LUT[EAngle_B]*Uq/Bat_Voltage;
    UC=SVPWM_14bit_LUT[EAngle_C]*Uq/Bat_Voltage;

//    Set_PWM(UA/100,UB/100,UC/100,0);
}
/*-------------------------------------基础函数----------------------------------------------------------------------*/

/*-------------------------------------电机转动----------------------------------------------------------------------*/
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     开环
// 返回参数     void
// 使用示例     OpenLoop(2*M_PI);
// 备注信息     输入目标速度 弧度/s，尽量少用，超级烫
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
void OpenLoop(float Target_Speed,uint8_t Dir)
{
    static float Now_AngleL=0,Now_AngleR=0;
    if(!Dir)
    {
        Now_AngleL=Normalize_Angle(Now_AngleL+Target_Speed*t);
        SPWM_DriveMos(Bat_Voltage/12,0,Normalize_Angle(Now_AngleL*Pole_Pairs),Dir);
    }
    else
    {
        Now_AngleR=Normalize_Angle(Now_AngleR+Target_Speed*t);
        SPWM_DriveMos(Bat_Voltage/12,0,Normalize_Angle(Now_AngleR*Pole_Pairs),Dir);
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     角度环
// 返回参数     void
// 使用示例     Angle_Turn(60,0);
// 备注信息     输入角度
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
void Angle_Turn(float Target_Angle,uint8_t Dir)
{
    static float Uq=0,Err=0,Err_Sum=0;

    MT6701_Get_Absolute_Angle(&Motor_Angle,Dir);
    if(Target_Angle>5&&Target_Angle<355)Err=Target_Angle - Motor_Angle;
    else Err=0;

    if(Err<5)Err_Sum+=Err;
    else Err_Sum=0;
    Uq=v_Kp*Err+0.0001*Err_Sum;

    if(Uq>Bat_Voltage/8)Uq=Bat_Voltage/8;
    else if(Uq<-Bat_Voltage/8)Uq=-Bat_Voltage/8;

    SPWM_DriveMos(Uq,0,Get_EAngle(Dir),Dir);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     速度环
// 返回参数     void
// 使用示例     Velocity_Turn(360,0);
// 备注信息     输入 角度/s
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
void Velocity_Turn(float Target_Speed,uint8_t Dir)
{
    float Uq=0;
    if(!Dir)
    {
        Motor_Speed_L=MT6701_Get_Velocity(t_reciprocal,0);
        Uq=Increase_PID(&LPID,-Target_Speed,Motor_Speed_L);
    }
    else
    {
        Motor_Speed_R=MT6701_Get_Velocity(t_reciprocal,1);
        Uq=Increase_PID(&RPID,Target_Speed,Motor_Speed_R);
    }

    SPWM_DriveMos(Uq,0,Get_EAngle(Dir),Dir);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     无环，给定力矩
// 返回参数     void
// 使用示例     Torque_Turn(Bat_Voltage/12,0);
// 备注信息     输入 角度/s
// 作    者     MK~
// 修改时间     2025 - 2
//-------------------------------------------------------------------------------------------------------------------
void Torque_Turn(float Uq,uint8_t Dir)
{
    float EAngle_L = 0,EAngle_R = 0;
    static uint8_t Cnt = 0;
    if(Uq<Bat_Voltage/2&&Uq>-Bat_Voltage/2)
    {
        Cnt += 1;
        if(!Dir)
        {
            EAngle_L = Get_EAngle(Dir);
//            ips200_show_float(0,223,EAngle_L,3,2);
            SPWM_DriveMos(Uq,0,EAngle_L,Dir);
        }
        else
        {
            EAngle_R = Get_EAngle(Dir);
//            ips200_show_float(80,223,EAngle_R,3,2);
            SPWM_DriveMos(Uq,0,EAngle_R,Dir);
        }

        if(Cnt >= 9)
        {
            Motor_Speed_L = Dir == 0 ? MT6701_Get_Vel(Now_Angle_L,t_reciprocal,0) : Motor_Speed_L;
            Motor_Speed_R = Dir == 1 ? MT6701_Get_Vel(Now_Angle_R,t_reciprocal,1) : Motor_Speed_R;
            Cnt = 0;
        }
    }
}
/*-------------------------------------电机转动----------------------------------------------------------------------*/


/*-------------------------------------用户调用----------------------------------------------------------------------*/
void Double_Motor_Velocity(float Target_L,float Target_R)
{
    Velocity_Turn(Target_L,0);
    Velocity_Turn(Target_R,1);
}

void Double_Motor_Torque(float UqL,float UqR)
{
    Torque_Turn(UqL,0);
    Torque_Turn(UqR,1);
}
/*-------------------------------------用户调用----------------------------------------------------------------------*/


/*-------------------------------------初始化相关---------------------------------------------------------------------*/
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     获得零电角度对应机械角度
// 返回参数     void
// 使用示例     Get_Zero_Angle();
// 备注信息
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
void Get_Zero_Angle(void)
{
    static float Zero_AngleL=0,Zero_AngleR=0;

    SPWM_DriveMos(Bat_Voltage/6, 0, M_PI * 3 / 2, 0);
    SPWM_DriveMos(Bat_Voltage/6, 0, M_PI * 3 / 2, 1);

    system_delay_ms(500);
    MT6701_Get_Absolute_Angle(&Zero_AngleL,0);
    MT6701_Get_Absolute_Angle(&Zero_AngleR,1);
    ips200_show_float(0  ,208,Zero_AngleL,4,5);
    ips200_show_float(100,208,Zero_AngleR,4,5);


    SPWM_DriveMos(0,0,0,0);
    SPWM_DriveMos(0,0,0,1);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     FOC相关初始化
// 返回参数     void
// 使用示例     FOC_Init();
// 备注信息
// 作    者     MK~
// 修改时间     2024 - 12
//-------------------------------------------------------------------------------------------------------------------
void FOC_Init(void)
{
    gtm_atom_pwmL_init();
    gtm_atom_pwmR_init();
//    Get_Zero_Angle();
}
/*-------------------------------------初始化相关---------------------------------------------------------------------*/
