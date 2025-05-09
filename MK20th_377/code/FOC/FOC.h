#ifndef __FOC_H
#define __FOC_H

#include "MyDevice.h"
#include "Fliter.h"
#include "MT6701.h"
#include "Speed_PID.h"
#include "MKMath.h"
#include "GTM_PWM.h"
#include "GTM_PWM_ATOM.h"

#define Pole_Pairs      7
#define Sqrt3           1.73205
#define t               0.0001f
#define t_reciprocal    10000

#define Zero_Angle_L 201.12
#define Zero_Angle_R 158.10

extern float Motor_Speed_L,Motor_Speed_R;
extern float Now_Angle_L, Now_Angle_R;

void FOC_Init(void);

float Normalize_Angle(float Angle);
void APark(float* Alpha,float* Beta,const float Uq,const float Ud,float EAngle);
void AClark(float* UA,float* UB,float* UC,float Alpha,float Beta);
void Set_PWM(float UA,float UB,float UC,uint8_t Dir);

void OpenLoop(float Target_Speed,uint8_t Dir);
//void Velocity_Turn(float Target_Speed,uint8_t Dir);
//void Torque_Turn(float Uq,uint8_t Dir);
//void Angle_Turn(float Target_Angle,uint8_t Dir);
float Get_EAngle(uint8_t Dir);
void Double_Motor_Velocity(float Target_L,float Target_R);
void Double_Motor_Torque(float UqL,float UqR);

#endif
