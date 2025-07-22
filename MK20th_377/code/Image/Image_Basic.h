#ifndef __IMAGE_BASIC_H
#define __IMAGE_BASIC_H

#include "Image_Main.h"

#define SEARCH_IMAGE_W               MT9V03X_W              //搜线宽度
#define SEARCH_IMAGE_H               MT9V03X_H              //搜线高度
#define BLACKPOINT                   50                     //黑点值
#define CBH_Threshold                60                     //差比和阈值
#define WHITEMAXVALUE                15                     //白点最大参考值的放大倍数  10为不放大
#define WHITEMINVALUE                3                      //白点最大参考值的放大倍数  10为不放大

#define Bias_Max                     110
#define Bias_Min                     10                      //误差边界范围

#define REFRENCEROW                  10                     //参考点选取范围
#define SEARCHRANGE                  15                     //搜线半径
#define STOPROW                      5                      //搜线停止行
#define CONTRASTOFFSET               5                      //搜线对比距离
#define longset_white_interval       10                     //长白列间隔距离
#define mid_line                     94                     //理想中线

#define Show_X                      132             //图像显示X偏移量
#define Show_Y                      0               //图像显示Y偏移量

extern uint8_t reference_point;
extern uint8_t every_longest_white_col[38];
extern uint8_t longest_white_col[2];
extern uint8_t white_max_point;
extern uint8_t white_min_point;
extern uint8_t Standard_Width[MT9V03X_H];                                    //标准赛道宽度
extern uint8_t reference_col_line[SEARCH_IMAGE_H];                            //参考列绘制
extern uint16_t leftside[SEARCH_IMAGE_H];                                      //左右边界数组
extern uint16_t rightside[SEARCH_IMAGE_H];
extern uint16_t centerline[SEARCH_IMAGE_H];
extern uint8_t lost_leftline;//左边界丢失数
extern uint8_t lost_rightline;//右边界丢失数
extern uint32_t if_count;
extern int16_t Offset;
extern int16_t Bias;
extern float Bias_Up,Bias_Down,Exposure,Special_Up,Special_Down;
extern float offset_point_coefficient;
extern float Exp_Time;
extern float Basic_gap;

extern uint8_t rightdown_point_flag;//四个拐点检测，1检测到，0未检测到
extern uint8_t leftdown_point_flag;
extern uint8_t rightup_point_flag;
extern uint8_t leftup_point_flag;
extern uint8_t ring_left_point_flag;
extern uint8_t ring_left_point;
extern uint8_t ring_right_point_flag;
extern uint8_t ring_right_point;

extern uint8_t right_turn_down[2];                                                  //存放四个拐点坐标，[0]存放纵坐标y，[1]存放横坐标x
extern uint8_t left_turn_down[2];
extern uint8_t left_turn_up[2];
extern uint8_t right_turn_up[2];

void CBH_Threshold_Search(void);
void get_white_reference_value(void);                       //找白色参考值
void find_longest_white_col(void);                          //找最长白列
void find_first_point(void);                                //找第一行起始点
void search_boundary(void);                                 //搜线函数
void CenterLine_Calculate(void);                            //中线计算函数
void Circle_Bias(uint8_t Dir);                              //圆环前瞻计算
void Bias_Calculate(uint8_t Bias_Down,uint8_t Bias_Up);     //误差计算
void find_inflection_point(void);                           //找拐点函数
void lost_line(void);                                       //计算丢线数
void Cal_width(void);                                       //计算宽度
void find_ring_points(uint8_t Dir);                          //找Stop_point
void Block_Range_Seek(uint8_t* Start, uint8_t* End);         //找横断左右点
float variance(uint16_t x[], uint8_t start,  uint8_t end);  //计算方差
float GetCurve(uint8_t end, uint8_t start, uint8_t ref);          //算曲率（二阶差分近似）
boolean Linear_Regression(uint16_t* y, uint16_t* x,uint8_t n, float* Slope_Up, float* Slope_Down, float* R2); //线性回归
boolean Change_Exposure(uint16_t Exp_Time);                 //改变曝光时间


#endif
