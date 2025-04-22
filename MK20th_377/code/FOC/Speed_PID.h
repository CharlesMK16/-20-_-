#ifndef __SPEEDPID_H
#define __SPEEDPID_H

#include "MyDevice.h"

extern float v_Kp,v_Kp_2,v_Ki,v_Kd;
typedef struct
{
    float Kp;
    float Kd;
    float Ki;
    float Kp_2;
    float Err;
    float Err_Last;
    float Err_Last2;
    float Err_Sum;
    float OutPut;
}MKPID;

extern MKPID LPID,RPID;

float Position_PID(float Target,float Now_Data);
float Increase_PID(MKPID*Motor,float Target,float Now_Data);

#endif
