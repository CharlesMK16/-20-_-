#include "MyDevice.h"
#include "Fliter.h"
#include "math.h"

#define L1  60      //上臂
#define L2  90      //下臂
#define L0  37      //舵盘距离

#define X_Init      L0/2
#define Y_Init      40
#define Balance_Angle   98

#define Max_Jump_Times  5
#define Round_Times     1

#define Alpha_Max   240
#define Beta_Max    90
#define Alpha_Min   90
#define Beta_Min    -60

#define Max_Delta   Bat_Voltage/4       //转向环输出目标力矩限制
#define Max_Z_Gyro  18                  //转向环输出目标角速度限制
#define Max_Torque  Bat_Voltage/4       //角速度环输出目标力矩限制
#define Max_Gyro    60                   //角度环输出目标角速度限制
#define Max_Pitch   30                  //速度环输出目标俯仰角限幅

#define Max_VMC     30                  //vmc加速度环输出x限制
#define Max_ACC     400                //加速度环输出最大加速度
#define Max_Roll    120
#define Min_Roll    30                  //翻滚姿态控制限制

#define SERVO_FREQ 300
#define MAX_ANGLE  170
#define MIN_ANGLE  30
#define SERVO_MID  90
#define A_Bias      0                   //舵机偏差（安装误差导致的）
#define B_Bias      0
#define C_Bias      -8
#define D_Bias      0
#define SERVO_DUTY(x)         ((float)PWM_DUTY_MAX/(1000.0/(float)SERVO_FREQ)*(0.5+(float)(x)/90.0))

extern uint8_t Jump_Flag;
extern float Up_K,Down_K,Area_Up,Area_Down,K_Push;
extern float s_Kp0,s_Kd0,s_Kp1,s_Kd1,s_Kp2,s_Kd2,s_Kp3,s_Ki3,s_Kd3,s_Kp4,s_Kpp4,s_Kd4,s_Kp5,s_Ki5,s_KdG,s_KpS,s_KiS,s_KpMarc,s_KpJ,TorqueL,TorqueR;
extern float single_Velocity,Single_Height;

extern float LY, RY;

extern float Speed;

void Set_SERVO_Polar(float L_Length,float L_Angle,float R_Length,float R_Angle);
void Set_SERVO_Rectangular(float L_X,float L_Y,float R_X,float R_Y);
void Get_Average_Speed(float* Speed_Avg,uint16_t Get_Num);
void MK_Jump(float Length_Start,float Length_Jump,float Length_End);
void MK_Balance(float Target_Vel,float Bias,float Target_Height);
void SERVO_Init(void);
