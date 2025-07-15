#include "Image_Adding.h"

typedef enum
{
    normal = 0,               //无元素
    leftround,                //左圆环
    rightround,               //右圆环                 
    normal_cross,             //正十字
    left_bias_cross ,         //左斜十
    right_bias_cross,         //右斜十
    internal_cross,           //十字中
    left_internal_cross,        //左十字中
    right_internal_cross,       //右十字中
    Long_straight,            //长直道
    continuous_curve,         //连续弯道
    curve,                     //弯道
    singlebridge              //单边桥
} element_type;

float K_leftside = 0, K_rightside = 0;

void SingleSide_Adding(uint8_t Start_Row, uint8_t End_Row, uint8_t Ref_Dir , uint8_t diff)             //单边补线，不是单边桥补线
{
    switch(Ref_Dir)
    {
        case 0:
            for(uint8_t i = Start_Row; i > End_Row; i --)
            {
                if(diff == 0)
                {
                    rightside[i] = (leftside[i] + Standard_Width[i]) < MT9V03X_W ? (leftside[i] + Standard_Width[i]) : MT9V03X_W - 1;
                }
                else if(diff == 1)
                {
                    rightside[i] = (leftside[i] + 0.9 * Standard_Width[i]) < MT9V03X_W ? (leftside[i] + 0.9 * Standard_Width[i]) : MT9V03X_W - 1;
                }
                else
                {
                    rightside[i] = (leftside[i] + 1.1 * Standard_Width[i]) < MT9V03X_W ? (leftside[i] + 1.1 * Standard_Width[i]) : MT9V03X_W - 1;
                }
            }
            break;
        case 1:
            for(uint8_t i = Start_Row; i > End_Row; i --)
            {
                if(diff == 0)
                {
                    leftside[i] = rightside[i] > Standard_Width[i] ? rightside[i] - Standard_Width[i] : 0;
                }
                else if(diff == 1)
                {
                    leftside[i] = rightside[i] > 0.9 * Standard_Width[i] ? rightside[i] - 0.9 * Standard_Width[i] : 0;
                }
                else
                {
                    leftside[i] = rightside[i] > 1.1 * Standard_Width[i] ? rightside[i] - 1.1 * Standard_Width[i] : 0;
                }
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
                leftside[i] = leftside[i] == 0 ? left_turn_down[1] - K_leftside * (i - left_turn_down[0]) : leftside[i]; //补线
                rightside[i] = rightside[i] == MT9V03X_W - 1 ? right_turn_down[1] - K_rightside * (i - right_turn_down[0]) : rightside[i]; //补线
            }
            break;

        case left_bias_cross:
            if(leftside[left_turn_down[0] + 10] != 0)           //拐点下面十个点且不丢线
                K_leftside = (float) - (leftside[left_turn_down[0] + 10] - left_turn_down[1]) / 10;
            else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                K_leftside = (float) - (leftside[MT9V03X_H - 1] - left_turn_down[1]) / (MT9V03X_H - 1 - left_turn_down[0]);

            for(uint8_t i = left_turn_down[0]; i >= longest_white_col[1]; i--)//补左边界
            {
                leftside[i] = leftside[i] == 0 ? left_turn_down[1] - fabs(K_leftside) * (i - left_turn_down[0]) : leftside[i];
            }
            SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 0, 0);
            break;

        case right_bias_cross:
            if(rightside[right_turn_down[0] + 10] != MT9V03X_W - 1)           //拐点下面十个点且不丢线
                K_rightside = (float) - (rightside[right_turn_down[0] + 10] - right_turn_down[1]) / 10;
            else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                K_rightside = (float) - (rightside[MT9V03X_H - 1] - right_turn_down[1]) / (MT9V03X_H - 1 - right_turn_down[0]);

            for(uint8_t i = right_turn_down[0]; i >= longest_white_col[1]; i--)//补右边界
            {
                rightside[i] = rightside[i] == MT9V03X_W - 1 ? right_turn_down[1] + fabs(K_rightside) * (i - right_turn_down[0]) : rightside[i];
            }
            SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 1, 0);
            break;

        case internal_cross:
            K_leftside = (float) (left_turn_up[1] - 0) / (left_turn_up[0] - MT9V03X_H + 1);
            K_rightside = (float) (right_turn_up[1] - MT9V03X_W + 1) / (right_turn_up[0] - MT9V03X_H + 1);

            for(uint8_t i = MT9V03X_H - 1; i >= longest_white_col[1]; i--)//补右边界
            {
                leftside[i] = leftside[i] == 0 ? K_leftside * (i - MT9V03X_H + 1) : leftside[i];
                rightside[i] = rightside[i] == MT9V03X_W - 1 ? K_rightside * (i - MT9V03X_H + 1) + MT9V03X_W - 1 : rightside[i];
            }
            break;
        case left_internal_cross:
            K_leftside = (float) (left_turn_up[1] - 0) / (left_turn_up[0] - MT9V03X_H + 1);
            for(uint8_t i = MT9V03X_H - 1; i >= longest_white_col[1]; i--)//补右边界
            {
                leftside[i] = leftside[i] == 0 ? K_leftside * (i - MT9V03X_H + 1) : leftside[i];
            }
            break;
        case right_internal_cross:
            K_rightside = (float) (right_turn_up[1] - MT9V03X_W + 1) / (right_turn_up[0] - MT9V03X_H + 1);
            for(uint8_t i = MT9V03X_H - 1; i >= longest_white_col[1]; i--)//补右边界
            {
                rightside[i] = rightside[i] == MT9V03X_W - 1 ? K_rightside * (i - MT9V03X_H + 1) + MT9V03X_W - 1 : rightside[i];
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
                        if(leftside[left_turn_down[0] + 8] != 0)           //拐点下面十个点且不丢线
                            K_leftside = (float) - (leftside[left_turn_down[0] + 8] - left_turn_down[1]) / 8;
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
                    if(leftup_point_flag)
                    {
                        K_rightside=(float)-(rightside[95]-left_turn_up[1])/(95-left_turn_up[0]);//  X/Y
                        for(int i=95;i>=longest_white_col[1];i--)//补左边界
                        {
                            rightside[i] = (rightside[95]-K_rightside*(i-95));
                        }
                        break;
                    }
                    else
                        SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 0, 0);
                    break;
//                case 3:
//                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 0, 0);
//                    break;
                case 4:
                    if(rightdown_point_flag)
                    {
                        K_rightside=(float)(right_turn_down[1] - rightside[right_turn_down[0] + 9]) / 9;//  X/Y
                        for(int i = right_turn_down[0];i >= longest_white_col[1];i--)//补右边界
                        {
                            rightside[i] = rightside[i] == MT9V03X_W - 1 ? (rightside[right_turn_down[0]]-K_rightside*(i-right_turn_down[0])) : rightside[i];
                        }
                        break;
                    }
                    else
                        SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 0, 0);
                    break;
                case 5:
                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 1, 2);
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
                        if(rightside[right_turn_down[0] + 8] != MT9V03X_W - 1)           //拐点下面十个点且不丢线
                            K_rightside = (float) - (rightside[right_turn_down[0] + 8] - right_turn_down[1]) / 8;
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
                    if(rightup_point_flag)
                    {
                        K_leftside=(float)-(leftside[95]-right_turn_up[1])/(95-right_turn_up[0]);//  X/Y
                        for(int i=95;i>=longest_white_col[1];i--)//补左边界
                        {
                            leftside[i] = (leftside[95]-K_leftside*(i-95));
                        }
                        break;
                    }
                    else
                        SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 1, 0);
                    break;
//                case 3:
//                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 1, 1);
//                    break;
                case 4:
                    if(leftdown_point_flag)
                    {
                        K_leftside=(float)(left_turn_down[1] - leftside[left_turn_down[0] + 9]) / 9;//  X/Y
                        for(int i = left_turn_down[0];i >= longest_white_col[1];i--)//补左边界
                        {
                            leftside[i] = leftside[i] == 0 ? (leftside[left_turn_down[0]]-K_leftside*(i - left_turn_down[0])) : leftside[i];
                        }
                        break;
                    }
                    else
                        SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 1, 0);
                    break;
                case 5:
                    SingleSide_Adding(MT9V03X_H - 5, longest_white_col[1], 0, 2);
                    break;
                default:
                    break;
            }
        }
}

void Single_Adding()
{
    uint8_t L_S = 0,R_S = 0;

    L_S = decide_straight_line(MT9V03X_H - lost_leftline, longest_white_col[1], 0, NULL);
    R_S = decide_straight_line(MT9V03X_H - lost_rightline, longest_white_col[1], 1, NULL);

    for(uint8_t i = MT9V03X_H - 5; i > longest_white_col[1]; i --)
    {
        if(rightside[i] - leftside[i] < Standard_Width[i] * 0.8 && leftside[i] != 0 && rightside[i] != MT9V03X_W - 1)
        {
            if((L_S && R_S) || (!L_S && !R_S))
            {
                if(leftside[i] < MT9V03X_W - rightside[i])                  //靠近左边则补右边
                    rightside[i] = leftside[i] + Standard_Width[i];
                else
                    leftside[i] = rightside[i] - Standard_Width[i];         //靠近右边则补左边
            }
            else if(L_S)
            {
                rightside[i] = leftside[i] + Standard_Width[i];
            }
            else if(R_S)
            {
                leftside[i] = rightside[i] - Standard_Width[i];
            }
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
