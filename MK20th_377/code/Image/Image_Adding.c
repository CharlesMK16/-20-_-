#include "Image_Adding.h"

typedef enum
{
    normal = 0,               //无元素
    leftround,                //左圆环
    rightround,               //右圆环                 
    normal_cross,             //正十字
    left_bias_cross ,         //左斜十
    right_bias_cross,         //右斜十
    Long_straight,            //长直道
    continuous_curve,         //连续弯道
    curve,                     //弯道
    singlebridge              //单边桥
} element_type;

float K_leftside = 0, K_rightside = 0;

void SingleSide_Adding(uint8_t Start_Row, uint8_t End_Row, uint8_t Ref_Dir)             //单边补线，不是单边桥补线
{
    switch(Ref_Dir)
    {
        case 0:
            for(uint8_t i = Start_Row; i > End_Row; i --)
            {
                rightside[i] = leftside[i] + Standard_Width[i] < MT9V03X_W - 1 ? leftside[i] + Standard_Width[i] : MT9V03X_W - 1;
            }
            break;
        case 1:
            for(uint8_t i = Start_Row; i > End_Row; i --)
            {
                leftside[i] = rightside[i] > Standard_Width[i] ? rightside[i] - Standard_Width[i] : 0;
            }
            break;
        default:
            break;
    }
}

void Cross_Adding(uint8_t Cross_Type)
{
    switch (Cross_Type)
    {
        case normal:    //快速退出
            break;
        case normal_cross:
            if(leftside[left_turn_down[0] + 10] != 0)           //拐点下面十个点且不丢线
                K_leftside = (float) - (leftside[left_turn_down[0] + 10] - left_turn_down[1]) / 10;
            else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                K_leftside = (float) - (leftside[MT9V03X_H - 1] - left_turn_down[1]) / (MT9V03X_H - 1 - left_turn_down[0]);

            if(rightside[right_turn_down[0] + 10] != MT9V03X_W - 1)           //拐点下面十个点且不丢线
                K_rightside = (float) - (rightside[right_turn_down[0] + 10] - right_turn_down[1]) / 10;
            else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                K_rightside = (float) - (rightside[MT9V03X_H - 1] - right_turn_down[1]) / (MT9V03X_H - 1 - right_turn_down[0]);

            for(uint8_t i = left_turn_down[0] > right_turn_down[0] ? left_turn_down[0] : right_turn_down[0] ; i > longest_white_col[1] ; i --)
            {
                leftside[i] = left_turn_down[1] - K_leftside * (i - left_turn_down[0]); //补线
                rightside[i] = right_turn_down[1] - K_rightside * (i - right_turn_down[0]); //补线
            }
            break;
        case left_bias_cross:
            if(leftside[left_turn_down[0] + 10] != 0)           //拐点下面十个点且不丢线
                K_leftside = (float) - (leftside[left_turn_down[0] + 10] - left_turn_down[1]) / 10;
            else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                K_leftside = (float) - (leftside[MT9V03X_H - 1] - left_turn_down[1]) / (MT9V03X_H - 1 - left_turn_down[0]);

            for(uint8_t i = left_turn_down[0]; i >= longest_white_col[1]; i--)//补左边界
            {
                uint8_t a;
                a = left_turn_down[1] - fabs(K_leftside) * (i - left_turn_down[0]);
                leftside[i] = a;
            }
            break;
        case right_bias_cross:
            if(rightside[right_turn_down[0] + 10] != MT9V03X_W - 1)           //拐点下面十个点且不丢线
                K_rightside = (float) - (rightside[right_turn_down[0] + 10] - right_turn_down[1]) / 10;
            else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                K_rightside = (float) - (rightside[MT9V03X_H - 1] - right_turn_down[1]) / (MT9V03X_H - 1 - right_turn_down[0]);

            for(uint8_t i = right_turn_down[0]; i >= longest_white_col[1]; i--)//补右边界
            {
                uint8_t b;
                b = right_turn_down[1] + fabs(K_rightside) * (i - right_turn_down[0]);
                rightside[i] = b;
            }
            break;
        default:
            break;
    }
}

void Circle_Adding(uint8_t Circle_Type)
{
    uint8_t Stop_Point = 0;
    switch (Circle_Type)
    {
        case normal:    //快速退出
            break;
        case leftround:
            switch (left_ring)
            {
                case 1:
                    find_ring_points(0);                     //寻找圆环切点，决定补线距离及下一状态
                    Stop_Point = ring_left_point == 0 ? longest_white_col[1] : ring_left_point;                       //拉线截至行，没有找到截至行就补到最长白列

                    if(leftdown_point_flag)             //左下有拐点就是拐点和下方斜率补线
                    {
                        if(leftside[left_turn_down[0] + 10] != 0)           //拐点下面十个点且不丢线
                            K_leftside = (float) - (leftside[left_turn_down[0] + 10] - left_turn_down[1]) / 10;
                        else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                            K_leftside = (float) - (leftside[MT9V03X_H - 1] - left_turn_down[1]) / (MT9V03X_H - 1 - left_turn_down[0]);

                        for(uint8_t i = left_turn_down[0] ; i > Stop_Point ; i --)
                        {
                            leftside[i] = left_turn_down[1] - K_leftside * (i - left_turn_down[0]); //补线
                        }
                    }
                    else                                //左下无拐点就是左下边界和圆环外切点补线
                    {
                        K_leftside = (float) - (leftside[MT9V03X_H - 1] - leftside[Stop_Point]) / (MT9V03X_H - 1 - Stop_Point);
                        
                        for(uint8_t i = MT9V03X_H - 5; i > Stop_Point ; i --)
                        {
                            leftside[i] = leftside[MT9V03X_H - 1] - K_leftside * (i - MT9V03X_H + 1);//补线
                        }
                    }
                    break;
                case 2:
                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 0);
                    break;
                case 4:
                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 0);
                    break;
                case 5:
                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 1);
                    break;
                default:
                    break;
            }
            break;
        case rightround:
            switch (right_ring)
            {
                case 1:
                    find_ring_points(1);                     //寻找圆环切点，决定补线距离及下一状态
                    Stop_Point = ring_right_point == 0 ? longest_white_col[1] : ring_right_point;                       //拉线截至行，没有找到截至行就补到最长白列

                    if(rightdown_point_flag)             //右下有拐点就是拐点和下方斜率补线
                    {
                        if(rightside[right_turn_down[0] + 10] != MT9V03X_W - 1)           //拐点下面十个点且不丢线
                            K_rightside = (float) - (rightside[right_turn_down[0] + 10] - right_turn_down[1]) / 10;
                        else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                            K_rightside = (float) - (rightside[MT9V03X_H - 1] - right_turn_down[1]) / (MT9V03X_H - 1 - right_turn_down[0]);

                        for(uint8_t i = right_turn_down[0] ; i > Stop_Point ; i --)
                        {
                            rightside[i] = right_turn_down[1] - K_rightside * (i - right_turn_down[0]); //补线
                        }
                    }
                    else                                //右下无拐点就是右下边界和圆环外切点补线
                    {
                        K_rightside = (float) - (rightside[MT9V03X_H - 1] - rightside[Stop_Point]) / (MT9V03X_H - 1 - Stop_Point);
                        
                        for(uint8_t i = MT9V03X_H - 5; i > Stop_Point ; i --)
                        {
                            rightside[i] = rightside[MT9V03X_H - 1] - K_rightside * (i - MT9V03X_H + 1);//补线
                        }
                    }
                    break;
                case 2:
                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 1);
                    break;
                case 4:
                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 1);
                    break;
                case 5:
                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 0);
                    break;
                default:
                    break;
            }
        }
}

void Single_Adding()
{
    for(uint8_t i = MT9V03X_H - 5; i > longest_white_col[1]; i --)
    {
        if(rightside[i] - leftside[i] < Standard_Width[i] * 3 / 4)
        {
            if(leftside[i] < MT9V03X_W - rightside[i])                  //靠近左边则补右边
                rightside[i] = leftside[i] + Standard_Width[i];
            else
                leftside[i] = rightside[i] - Standard_Width[i];         //靠近右边则补左边
        }
    }
}

void adding_line_process(void)
{
    if(crossflag)
        Cross_Adding(normal_cross + crossflag - 1);
    else if(left_ring)
        Circle_Adding(leftround);
    else if(right_ring)
        Circle_Adding(rightround);
    else if(singleflag)
        Single_Adding();
}
