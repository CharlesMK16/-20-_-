#include "Balance.h"

uint8_t Jump_Flag=0;
float Up_K = 0,Down_K = 0,Area_Up = 0,Area_Down = 0,K_Push = 0;

float s_Kp0=0,s_Kd0=0;               //角速度环
float s_Kp1=0,s_Kd1=0;               //角度环
float s_Kp2=0,s_Kd2=0;               //加速度环
float s_Kp3=0,s_Ki3=0,s_Kd3=0;       //速度环

float s_Kp4=0,s_Kpp4=0,s_Kd4=0,s_KdG=0;       //方向环
float s_Kp5=0,s_Ki5=0;                      //z轴角速度环

float s_KpS=0,s_KiS=0,s_KpMarc = 0;              //舵机控制,翻滚
float single_Velocity = 140, Single_Height = 60;                  //单边桥升高高度
float s_KpJ=0;                      //跳跃收腿比例系数

float TorqueL=0,TorqueR=0;          //输出力矩

float LY = Y_Init, RY = Y_Init;

extern uint8_t Limit_Flag;

void LSERVO_SET_ANGLE(float A,float B)
{
    A += A_Bias;
    B += B_Bias;

    A=A>MAX_ANGLE?MAX_ANGLE:A;
    A=A<MIN_ANGLE?MIN_ANGLE:A;
    B=B>MAX_ANGLE?MAX_ANGLE:B;
    B=B<MIN_ANGLE?MIN_ANGLE:B;

    pwm_set_duty(SERVOA,SERVO_DUTY(A));
    pwm_set_duty(SERVOB,SERVO_DUTY(180 - B));
}

void RSERVO_SET_ANGLE(float C,float D)
{
    C += C_Bias;
    D += D_Bias;

    C=C>MAX_ANGLE?MAX_ANGLE:C;
    C=C<MIN_ANGLE?MIN_ANGLE:C;
    D=D>MAX_ANGLE?MAX_ANGLE:D;
    D=D<MIN_ANGLE?MIN_ANGLE:D;

    pwm_set_duty(SERVOC,SERVO_DUTY(180 - C));
    pwm_set_duty(SERVOD,SERVO_DUTY(D));
}

void Get_Servo_Turn_Polar(float* Alpha,float* Beta,float Length,float Target_Angle)
{
    Target_Angle*=M_PI/180;

    float Temp_Alpha,Temp_Beta;
    float X=Length*cosf(Target_Angle)+L0/2,Y=Length*sinf(Target_Angle);
    float a,b,c,d,e,f;
    a=2*X*L1;
    b=2*Y*L1;
    c=X*X+Y*Y+L1*L1-L2*L2;

    d=2*(X-L0)*L1;
    e=2*Y*L1;
    f=(X-L0)*(X-L0)+Y*Y+L1*L1-L2*L2;

    Temp_Alpha=2*atan((b+sqrtf(a*a+b*b-c*c))/(a+c))*180/M_PI;
    if(Temp_Alpha<0)Temp_Alpha+=360;

    Temp_Beta =2*atan((e-sqrtf(d*d+e*e-f*f))/(d+f))*180/M_PI;//与倒立过来的x正方向为夹角

    Temp_Alpha=Temp_Alpha>Alpha_Max?Alpha_Max:Temp_Alpha;
    Temp_Alpha=Temp_Alpha<Alpha_Min?Alpha_Min:Temp_Alpha;
    Temp_Beta =Temp_Beta >Beta_Max ?Beta_Max :Temp_Beta ;
    Temp_Beta =Temp_Beta <Beta_Min ?Beta_Min :Temp_Beta ;//限幅

    *Alpha=Temp_Alpha;
    *Beta =Temp_Beta ;
}

void Get_Servo_Turn_Rectangular(float* Alpha,float* Beta,float X,float Y)
{
    float Temp_Alpha,Temp_Beta;
    float a,b,c,d,e,f;

    a=2*X*L1;
    b=2*Y*L1;
    c=X*X+Y*Y+L1*L1-L2*L2;

    d=2*(X-L0)*L1;
    e=2*Y*L1;
    f=(X-L0)*(X-L0)+Y*Y+L1*L1-L2*L2;

    Temp_Alpha=2*atan((b+sqrtf(a*a+b*b-c*c))/(a+c))*180/M_PI;
    if(Temp_Alpha<0)Temp_Alpha+=360;

    Temp_Beta =2*atan((e-sqrtf(d*d+e*e-f*f))/(d+f))*180/M_PI;//与倒立过来的x正方向为夹角

    Temp_Alpha=Temp_Alpha>Alpha_Max?Alpha_Max:Temp_Alpha;
    Temp_Alpha=Temp_Alpha<Alpha_Min?Alpha_Min:Temp_Alpha;
    Temp_Beta =Temp_Beta >Beta_Max ?Beta_Max :Temp_Beta ;
    Temp_Beta =Temp_Beta <Beta_Min ?Beta_Min :Temp_Beta ;//限幅

    *Alpha=Temp_Alpha;
    *Beta =Temp_Beta ;
}

void Set_SERVO_Polar(float L_Length,float L_Angle,float R_Length,float R_Angle)
{
    float Alpha,Beta;

    Get_Servo_Turn_Polar(&Alpha,&Beta,L_Length,L_Angle);
    LSERVO_SET_ANGLE(Beta+90,270-Alpha);

    Get_Servo_Turn_Polar(&Alpha,&Beta,R_Length,R_Angle);
    RSERVO_SET_ANGLE(Beta+90,270-Alpha);
}

void Set_SERVO_Rectangular(float L_X,float L_Y,float R_X,float R_Y)
{
    float Alpha,Beta;

    Get_Servo_Turn_Rectangular(&Alpha,&Beta,L_X,L_Y);
    LSERVO_SET_ANGLE(Beta+90,270-Alpha);

    Get_Servo_Turn_Rectangular(&Alpha,&Beta,R_X,R_Y);
    RSERVO_SET_ANGLE(Beta+90,270-Alpha);
}

void Get_Average_Speed(float* Speed_Avg, uint16_t Get_Num)
{
    static uint8_t Cnt = 0;
    static float Speed_Sum = 0;

    Speed_Sum += (Motor_Speed_L + Motor_Speed_R) / 2;
    Cnt += 1;
    if(Cnt >= Get_Num)
    {
        *Speed_Avg = Speed_Sum / Cnt;
        Speed_Sum = 0;
        Cnt = 0;
    }
}

void MK_Jump(float Length_Start,float Length_Jump,float Length_End)
{
    static float Count = 0;
    static uint16_t Start_Time = 0;
    static float Length = 140;
    static uint8_t Jump_Times = 0;
    static float KpV_Origin = 0,KpP_Origin = 0;

    if(Limit_Flag)  Jump_Flag = 0;
    if(!Jump_Flag)  Start_Time += 1;

    switch (Jump_Flag)
    {
        case 0:                     //保持为0，不跳等待指令
//            if(Start_Time >= 600)        //自己跳那就从0自己进入喔
//            {
//                Start_Time = 0;
//                if(!Limit_Flag)  Jump_Flag += 1;
//                system_start();
//            }
            if(blockflag == 1)
            {
                KpV_Origin = s_Kp3;
                KpP_Origin = s_Kp1;
                Jump_Flag += 1;
                system_start();
            }
            break;
        case 1:                     //收腿到最低
            if(Jump_Times < Max_Jump_Times)
            {
                LY = Length_Start;
                RY = Length_Start;
                Count += system_getval_ms();
                system_start();
                if(Count >= 60)          //收腿等一会
                {
                    Jump_Times += 1;
                    Count = 0;
                    Jump_Flag += 1;
                }
                break;
            }
            else
            {
                Count += system_getval_ms();
                system_start();
                if(Count >= 40)          //状态保持1等一会图像判断
                {
                    Count = 0;
                    Jump_Flag = 0;
                }
                break;
            }
            break;
        case 2:                      //伸腿
            s_Kp3 = 1.2;            //速度环给小
            LY = Length_Jump;
            RY = Length_Jump;
            Length = Length_Jump;
            Count += system_getval_ms();
            system_start();
            if(Count >= 80)         //伸腿后等一会
            {
                Count = 0;
                Jump_Flag += 1;
                system_getval();
            }
            break;
        case 3:                     //收腿
            Length -= s_KpJ * (Length - Length_End);
            if(Length - Length_End < 2) Length = Length_End;

            LY = Length;
            RY = Length;
            if(Length == Length_End)
            {
                Count = 0;
                system_start();
                Jump_Flag += 1;
            }
            break;
        case 4:
            Count += system_getval_ms();
            system_start();
            if(Count >= 300)
            {
                s_Kp3 = KpV_Origin;
                s_Kp1 = KpP_Origin;
                Count = 0;
                Jump_Flag = 0;
                system_getval();
            }
            break;
        default:
            break;
    }
}

float Bal_Gyro(float Target_Gyro)
{
    float Err = Target_Gyro - icm_data.gyro_x, OutPut = 0;
    static float Err_Last = 0;

    OutPut = s_Kp0 * Err + s_Kd0 * (Err - Err_Last);
    Err_Last = Err;

    OutPut = OutPut > Max_Torque ? Max_Torque : OutPut;
    OutPut = OutPut <-Max_Torque ?-Max_Torque : OutPut;                  //输出限幅

    return OutPut;
}

float Bal_Z_Gyro(float Target_Gyro)
{
    float Err = Target_Gyro - icm_data.gyro_z, OutPut = 0;
    static float Err_Sum = 0;

    Err /= 100;
    Err_Sum += Err;
    Err_Sum = Err_Sum > 10 ? 10 : Err_Sum;
    Err_Sum = Err_Sum < -10 ? -10 : Err_Sum;

    OutPut = s_Kp5 * Err + s_Ki5 * Err_Sum;

    OutPut = OutPut > Max_Delta ? Max_Delta : OutPut;
    OutPut = OutPut <-Max_Delta ?-Max_Delta : OutPut;                  //输出限幅

    return OutPut;
}

float Bal_Pitch(float Target_Pitch)
{
    float Err = 0, OutPut = 0;
    static float Last_Err = 0;

    Err = Target_Pitch - eulerAngle.pitch;

    Err /= 100;
    OutPut = s_Kp1 * Err + s_Kd1 * (Err - Last_Err);
    Last_Err = Err;

    OutPut = OutPut > Max_Gyro ? Max_Gyro : OutPut;
    OutPut = OutPut <-Max_Gyro ?-Max_Gyro : OutPut;

    return OutPut;
}

float Bal_Vel(float Target_Vel)
{
    float Vel = (Motor_Speed_L + Motor_Speed_R)/2;
    float Err = -(Target_Vel - Vel), OutPut = 0;
    static float Last_Err = 0, Err_Sum = 0;

    Err /= 1000;
    if(fabs(Err) < 2&&fabs(Err_Sum) < 200) Err_Sum += Err;             //积分限幅及分离
    if(fabs(Err) < 1) Err_Sum = 0;//误差过零清空


    OutPut = s_Kp3 * Err + s_Kp3 * Err_Sum / 200 - s_Kd3 * (Err - Last_Err);
    Last_Err = Err;

    OutPut = OutPut > Max_Pitch ? Max_Pitch : OutPut;
    OutPut = OutPut <-Max_Pitch ?-Max_Pitch : OutPut;

    OutPut += Balance_Angle - 90;

    return OutPut;
}

float Bal_ACC(float Target_Acc)
{
    static float Vel_Last = 0 , Err_Last = 0;
    float Vel_Now = -(Motor_Speed_L + Motor_Speed_R)/2, Acc_Now = Vel_Now - Vel_Last;
    float Err = (Target_Acc - Acc_Now) / 1000, OutPut = 0;
    Vel_Last = Vel_Now;

    OutPut = - s_Kp2 * Err + s_Kd2 * (Err - Err_Last);

    OutPut = OutPut > Max_VMC ? Max_VMC : OutPut;
    OutPut = OutPut <-Max_VMC ?-Max_VMC : OutPut;

    OutPut += L0/2;
    return OutPut;
}

float Bal_VMC_Vel(float Target_Vel)
{
    float SpeedL = Motor_Speed_L, SpeedR = Motor_Speed_R;
    float Vel = 0;//-(Motor_Speed_L + Motor_Speed_R)/2;
    static float Vel_Last = 0;

    if(singleflag < 3)Vel = fabs(SpeedL) > fabs(SpeedR) ? SpeedL : SpeedR;   //普通情况信任最大速度
    else Vel = fabs(SpeedL) < fabs(SpeedR) ? SpeedL : SpeedR;             //单边桥信任最小速度

    LowPassFliter(500, &Vel, Vel_Last);                   //速度低通滤波
    Vel_Last = Vel;

    float Err = -(Target_Vel - Vel), OutPut = 0;
    static float Last_Err = 0, Err_Sum = 0;

    Err /= 1000;
    if(fabs(Err_Sum) < 200) Err_Sum += Err;             //积分限幅及分离

    OutPut = s_Kp3 * Err + s_Ki3 * Err_Sum / 200 - s_Kd3 * (Err - Last_Err);
    Last_Err = Err;

//    OutPut = OutPut > Max_ACC ? Max_ACC : OutPut;
//    OutPut = OutPut <-Max_ACC ?-Max_ACC : OutPut;
    OutPut = OutPut > Max_VMC ? Max_VMC: OutPut;
    OutPut = OutPut <-Max_VMC ?-Max_VMC : OutPut;

    OutPut += L0/2;                 //以两关节中心为原点
    return OutPut;
}

float Bal_Turn(float Bias)
{
    float OutPut = 0, Err = Bias / 10;
    static float Last_Err = 0;

    OutPut = - s_Kp4 * Err - s_Kpp4 * fabs(Err) * Err - s_Kd4 * (Err - Last_Err) - s_KdG * icm_data.gyro_z / 10;

    Last_Err = Err;

//    OutPut> Max_Delta? Max_Delta:OutPut;
//    OutPut<-Max_Delta?-Max_Delta:OutPut;
    OutPut> Max_Z_Gyro? Max_Z_Gyro:OutPut;
    OutPut<-Max_Z_Gyro?-Max_Z_Gyro:OutPut;

    return OutPut;
}

float Bal_Marc(float Target_GyroZ)
{
    float OutPut = 0;

    OutPut = - s_KpMarc * Target_GyroZ;

    OutPut = OutPut > 15 ? 15 : OutPut;
    OutPut = OutPut < -15 ? -15 : OutPut;

    return OutPut;
}

void Bal_Roll(float Target_Roll, float* LY, float* RY)
{
    float Err = Target_Roll - eulerAngle.roll;
    static float Err_Last = 0, Err_Sum = 0;
    static float OutPut = 0;                    //Output是两腿高度差递增值

    Err_Sum += Err;                             //误差累积
    Err_Sum = Err_Sum > 100 ? 100 : Err_Sum;
    Err_Sum = Err_Sum < -100 ? -100 : Err_Sum;

    LowPassFliter(2000, &Err, Err_Last);

    OutPut = s_KpS * Err + s_KiS * Err_Sum;
    Err_Last = Err;
    if(singleflag == 1 || singleflag == 2)
    {
        *LY = 30 + OutPut;
        *RY = 30 - OutPut;
    }
    else if(singleflag > 2)
    {
        *LY = Single_Height + OutPut;
        *RY = Single_Height - OutPut;
    }
    else
    {
        *LY = Y_Init;
        *RY = Y_Init;
    }

    *LY = *LY > Max_Roll ? Max_Roll : *LY;
    *LY = *LY < Min_Roll ? Min_Roll : *LY;
    *RY = *RY > Max_Roll ? Max_Roll : *RY;
    *RY = *RY < Min_Roll ? Min_Roll : *RY;        //翻滚姿态控制

}

void Bal_Torque_Delta(float Target_Torque, float Target_Delta, float LY, float RY)
{
    float L_Temp = 0,R_Temp = 0;

    L_Temp = Target_Torque - Target_Delta;
    R_Temp = Target_Torque + Target_Delta;

    if(singleflag > 2)
    {
        if(LY < RY - 10)
        {
            TorqueL = 1.1 * L_Temp;
            TorqueR = R_Temp;
        }
        else if(LY > RY + 10)
        {
            TorqueL = L_Temp;
            TorqueR = 1.1 * R_Temp;
        }
        else
        {
            TorqueL = L_Temp;
            TorqueR = R_Temp;
        }
    }
    else
    {
        TorqueL = L_Temp;
        TorqueR = R_Temp;
    }
}

float Pole2Win(float Basic_Target)
{
    static float Temp = 0;
    uint8_t Status = 0;          //0:原速，1：加速，2：减速
    float Up = Basic_Target * Up_K, Down = Basic_Target * Down_K;

    if(singleflag) return Basic_Target;

    if(GetCurve(MT9V03X_W - 1, longest_white_col[1],0) < 0.9
            && GetCurve(MT9V03X_W - 1, longest_white_col[1],1) < 0.9
            && longest_white_col[1] < Area_Up && fabs(Bias) < 20)
        Status = 1;
    else if(longest_white_col[1] > Area_Down || fabs(Bias) > 30 )
        Status = 2;
    else Status = 0;

    K_Push = K_Push > 1 ? 1 : K_Push;
    K_Push = K_Push < 0 ? 0 : K_Push;

    switch (Status)
    {
        case 0:
            Temp += K_Push * (Basic_Target - Temp);              //细分加减速，0-1对应加减速平滑程度，1为不细分
            if(fabs(Basic_Target - Temp) < 100) Temp = Basic_Target;
            break;
        case 1:
            Temp += K_Push * (Up - Temp);                 //加速加速加速！！！
            if((Up - Temp) < 100) Temp = Up;
            break;
        case 2:
            Temp += K_Push * (Down - Temp);               //减速到对应最低速度
            if((Temp - Down) < 100) Temp = Down;
            break;
        default:
            break;
    }

    Temp = Temp > Up ? Up : Temp;
    Temp = Temp < Down ? Down :Temp;          //输出限制在上下限

    return Temp;
}

void MK_Balance(float Target_Vel,float Bias,float Target_Height)
{
    static float Target_Gyro = 0, Target_Delta = 0, Target_Torque = 0, Target_Z_Gyro = 0, Target_Roll = 0;
    static float Target_X = X_Init;
    static uint16_t Time = 0;    //进入函数次数，分频使用
    static float Vel = 0;              //速度决策后的目标速度

    if(Time % 5 == 0)                           //五分频，角度5ms周期
    {
        if(Time % 10 == 0)                      //十分频，速度10ms周期
        {
            Vel = Pole2Win(Target_Vel);
            Target_Z_Gyro = Bal_Turn(Bias);
            Target_Roll = Bal_Marc(Target_Z_Gyro);
//            Target_Delta = Bal_Turn(Bias);                  //转向差速
        }

        Bal_Roll(Target_Roll,&LY,&RY);                              //翻滚角控制
        Target_X = Bal_VMC_Vel(Vel);           //纯舵机速度环
        Target_Gyro = Bal_Pitch(Balance_Angle - 90);        //角度环5ms周期

        MK_Jump(30, 140, 40);         //跳跃！
    }
    Target_Delta = Bal_Z_Gyro(Target_Z_Gyro);
    Target_Torque = Bal_Gyro(Target_Gyro);                  //不分频，角速度1ms周期

    Bal_Torque_Delta(Target_Torque, Target_Delta, LY, RY);  //差速输出

    if(!Limit_Flag && Jump_Flag != 2)Set_SERVO_Rectangular(Target_X, LY, Target_X, RY);                      //设置舵机打角
    else if(Jump_Flag == 2) Set_SERVO_Rectangular(X_Init, LY, X_Init, RY);

    Time = Time > 16000 ? 0 : Time + 1;                         //计时限幅
}

void SERVO_Init()
{
    pwm_init(SERVOA,SERVO_FREQ,SERVO_DUTY(SERVO_MID));
    pwm_init(SERVOB,SERVO_FREQ,SERVO_DUTY(SERVO_MID));
    pwm_init(SERVOC,SERVO_FREQ,SERVO_DUTY(SERVO_MID));
    pwm_init(SERVOD,SERVO_FREQ,SERVO_DUTY(SERVO_MID));
    Set_SERVO_Rectangular(X_Init,Y_Init,X_Init,Y_Init);                     //初始化到对应腿状态
}
