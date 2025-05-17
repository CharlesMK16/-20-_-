/*
 * image.h
 *
 *  Created on: 2024年11月23日
 *      Author: Bruce
 */

#ifndef CODE_IMAGE_H_
#define CODE_IMAGE_H_

#include "MyDevice.h"

#define IMG_GREY_RUN_CORE           1
#define IMG_GREY_SHOW_RUN_CORE           1

#define SEARCH_IMAGE_W               MT9V03X_W              //搜线宽度
#define SEARCH_IMAGE_H               MT9V03X_H              //搜线高度
#define BLACKPOINT                   50                     //黑点值
#define CBH_Threshold                40                     //差比和阈值
#define WHITEMAXVALUE                15                     //白点最大参考值的放大倍数  10为不放大
#define WHITEMINVALUE                3                      //白点最大参考值的放大倍数  10为不放大

#define Min_Width                    25                     //最窄边界（图像最上面）
#define Max_Width                    180                    //最宽边界（图像最下面）
#define K_Pitch                      0.007f                 //斜率变化率
#define K_Zero                       1.33f                  //斜率截距

#define Bias_Max                     110
#define Bias_Min                     10                      //误差边界范围

#define REFRENCEROW                  10                     //参考点选取范围
#define SEARCHRANGE                  15                     //搜线半径
#define STOPROW                      3                      //搜线停止行
#define CONTRASTOFFSET               3                      //搜线对比距离
#define longset_white_interval       10                     //长白列间隔距离
#define mid_line                     94                     //理想中线

#define Show_X                      132             //图像显示X偏移量
#define Show_Y                      0               //图像显示Y偏移量

extern uint8 reference_point;
extern uint8 every_longest_white_col[38];
extern uint8 longest_white_col[2];
extern uint8 white_max_point;
extern uint8 white_min_point;
extern uint8 reference_col_line[SEARCH_IMAGE_H];                            //参考列绘制
extern uint8 leftside[SEARCH_IMAGE_H];                                      //左右边界数组
extern uint8 rightside[SEARCH_IMAGE_H];
extern uint8 centerline[SEARCH_IMAGE_H];
extern uint8 lost_leftline;//左边界丢失数
extern uint8 lost_rightline;//右边界丢失数
extern uint32 if_count;
extern int16 Offset;
extern int16_t Bias;
extern float Bias_Up,Bias_Down,Exposure,Inf_Up,Inf_Down;
extern float offset_point_coefficient;
extern float Exp_Time;

extern char rightdown_point_flag;//四个拐点检测，1检测到，0未检测到
extern char leftdown_point_flag;
extern char rightup_point_flag;
extern char leftup_point_flag;

extern char left_straight_line;
extern char right_straight_line;

extern char left_ring;
extern char right_ring;

extern char crossflag;
extern char blockflag;
extern char ramp_flag;
extern char singleflag;
extern char zebra_flag;

extern float Jump_Dis;           //跳跃宽度

typedef enum
{
    normal = 0,               //无元素
    left_in_roundabout,       //左入圆环
    left_out_roundabout,      //左出圆环
    right_in_roundabout,      //右入圆环
    right_out_roundabout,     //右出圆环
    normal_cross,             //正十字
    left_bias_cross ,         //左斜十
    right_bias_cross,         //右斜十
    Long_straight,            //长直道
    continuous_curve,         //连续弯道
    curve,                     //弯道
    singlebridge              //单边桥
} element_type;
extern element_type element;

void imageGrey_process(void);
void image_init(void);

#endif /* CODE_IMAGE_H_ */
