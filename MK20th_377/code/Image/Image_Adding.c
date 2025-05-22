#include "Image_Adding.h"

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
float K_leftside = 0, K_rightside = 0;

//-------------------------------------------------------------------------------------------------------------------
//  函数功能：补线
//  参数：uint8_t element_type  元素类型
//  返回值：无
//------------------------
void adding_line(uint8_t element_type)
{
    uint16_t z, y;
    uint16_t i = 0;
    uint8_t Stop_Point = 0;
    switch(element_type)
    {
        case normal_cross:
            for(i = left_turn_down[0] + 9; i > left_turn_down[0] + 1; i--)
            {
                if(leftside[i] == 0)
                {
                    i--;
                }
                else
                {
                    z = i;
                    break;
                }
            }
            K_leftside = (float)-(leftside[z] - left_turn_down[1]) / (z - left_turn_down[0]);//  X/Y
            for(i = right_turn_down[0] + 9; i > right_turn_down[0] + 1; i--)                 //找到离拐点最近的下一点求斜率
            {
                if(rightside[i] == MT9V03X_W - 1)
                {
                    i--;
                }
                else
                {
                    y = i;
                    break;
                }
            }
            K_rightside = (float)-(rightside[y] - right_turn_down[1]) / (y - right_turn_down[0]);
            for(i = z; i >= longest_white_col[1]; i--)//补左边界
            {
                uint8_t a;
                a = (int)(leftside[z] - K_leftside * (i - z));
                leftside[i] = a;
            }
            for(i = y; i >= longest_white_col[1]; i--)//补右边界
            {
                uint8_t b;
                b = (int)(rightside[y] - K_rightside * (i - y));
                rightside[i] = b;
            }
            break;
        case left_bias_cross:
            K_leftside = (float)-(leftside[left_turn_down[0] + 10] - left_turn_down[1]) / 10;//  X/Y
            for(i = left_turn_down[0]; i >= longest_white_col[1]; i--)//补左边界
            {
                uint8_t a;
                a = (int)(left_turn_down[1] - fabs(K_leftside) * (i - left_turn_down[0]));
                leftside[i] = a;
            }
            break;
        case right_bias_cross:

            K_rightside = (float)-(rightside[right_turn_down[0] + 10] - right_turn_down[1]) / 10;    //仅有在有有效斜率时才更新
            for(i = right_turn_down[0]; i >= longest_white_col[1]; i--)//补右边界
            {
                uint8_t b;
                b = (int)(right_turn_down[1] + fabs(K_rightside) * (i - right_turn_down[0]));
                rightside[i] = b;
            }
            break;
        case right_in_roundabout:
            switch(right_ring)
            {
                case 1:
                    if(rightdown_point_flag)             //左下有拐点就是拐点和下方斜率补线
                    {
                        for(uint8_t i = right_turn_down[0] - 5; i > longest_white_col[1] && i > 5; i -= 5)
                        {
                            Stop_Point = (rightside[i] <= rightside[Stop_Point] || !Stop_Point) ? i : Stop_Point;  //计算补线截止点
                        }
                        if(rightside[right_turn_down[0] + 10] != MT9V03X_W - 1)           //拐点下面十个点且不丢线
                            K_rightside = (float) - (rightside[right_turn_down[0] + 10] - right_turn_down[1]) / 10;
                        else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                            K_rightside = (float) - (rightside[MT9V03X_H - 1] - right_turn_down[1]) / (MT9V03X_H - 1 - right_turn_down[0]);

                        if(Stop_Point == 0)Stop_Point = longest_white_col[1];                       //没有找到截至点就补到最长白列
                        for(uint8_t i = right_turn_down[0] ; i > Stop_Point ; i --)
                        {
                            rightside[i] = right_turn_down[1] - K_rightside * (i - right_turn_down[0]); //补线
                        }
                    }
                    else                                //右下无拐点就是右下边界和圆环外切点补线
                    {
                        for(uint8_t i = MT9V03X_H - 1; i > longest_white_col[1] && i > 5; i -= 5)
                        {
                            Stop_Point = (rightside[i] <= rightside[Stop_Point] || !Stop_Point) ? i : Stop_Point;  //计算补线截止点
                        }
                        K_rightside = (float) - (rightside[MT9V03X_H - 1] - rightside[Stop_Point]) / (MT9V03X_H - 1 - Stop_Point);

                        for(uint8_t i = MT9V03X_H - 1; i > Stop_Point ; i --)
                        {
                            rightside[i] = rightside[MT9V03X_H - 1] - K_rightside * (i - MT9V03X_H + 1);//补线
                        }
                    }
//                    ips200_draw_line(132, Stop_Point, 239, Stop_Point, RGB565_PINK);
                    break;
                case 2:
                    K_leftside=(float)-(leftside[MT9V03X_H - 1] - right_turn_up[1])/(MT9V03X_H - 1 - right_turn_up[0]);//  X/Y
                    for(int i = MT9V03X_H - 1; i>=longest_white_col[1]; i--)//补左边界
                    {
                        uint8_t z;
                        if(rightup_point_flag)
                        {
                            z = (int)(leftside[MT9V03X_H - 1]-K_leftside*(i- MT9V03X_H + 1));
                            leftside[i]=z;
                        }
                        else leftside[i] = rightside[i] - Standard_Width[i];
                    }
                    break;
            }
            break;
        case left_in_roundabout:
            switch(left_ring)
            {
                case 1:
                    if(leftdown_point_flag)             //左下有拐点就是拐点和下方斜率补线
                    {
                        for(uint8_t i = left_turn_down[0] - 5; i > longest_white_col[1] && i > 5; i -= 5)
                        {
                            Stop_Point = (leftside[i] >= leftside[Stop_Point] || !Stop_Point) ? i : Stop_Point;  //计算补线截止点
                        }
                        if(leftside[left_turn_down[0] + 10] != 0)           //拐点下面十个点且不丢线
                            K_leftside = (float) - (leftside[left_turn_down[0] + 10] - left_turn_down[1]) / 10;
                        else                                                //拐点下十个点有丢线，说明非常靠边，直接算角落到拐点的斜率
                            K_leftside = (float) - (leftside[MT9V03X_H - 1] - left_turn_down[1]) / (MT9V03X_H - 1 - left_turn_down[0]);

                        if(Stop_Point == 0)Stop_Point = longest_white_col[1];                       //没有找到截至点就补到最长白列
                        for(uint8_t i = left_turn_down[0] ; i > Stop_Point ; i --)
                        {
                            leftside[i] = left_turn_down[1] - K_leftside * (i - left_turn_down[0]); //补线
                        }
                    }
                    else                                //左下无拐点就是左下边界和圆环外切点补线
                    {
                        for(uint8_t i = MT9V03X_H - 1; i > longest_white_col[1] && i > 5; i -= 5)
                        {
                            Stop_Point = (leftside[i] >= leftside[Stop_Point] || !Stop_Point) ? i : Stop_Point;  //计算补线截止点
                        }
                        K_leftside = (float) - (leftside[MT9V03X_H - 1] - leftside[Stop_Point]) / (MT9V03X_H - 1 - Stop_Point);

                        for(uint8_t i = MT9V03X_H - 1; i > Stop_Point ; i --)
                        {
                            leftside[i] = leftside[MT9V03X_H - 1] - K_leftside * (i - MT9V03X_H + 1);//补线
                        }
                    }
//                    ips200_draw_line(132, Stop_Point, 239, Stop_Point, RGB565_PINK);
                    break;
                case 2:
                    K_rightside=(float)-(rightside[MT9V03X_H - 1]-left_turn_up[1])/(MT9V03X_H - 1 - left_turn_up[0]);//  X/Y
                    for(int i = MT9V03X_H - 1; i >= longest_white_col[1]; i--)//补左边界
                    {
                        uint8_t z;
                        if(leftup_point_flag)
                        {
                            z = (int)(rightside[MT9V03X_H - 1]-K_rightside*(i - MT9V03X_H + 1));
                            rightside[i]=z;
                        }
                        else rightside[i] = leftside[i] + Standard_Width[i];
                    }
                    break;
            }
            break;
        case right_out_roundabout:
            switch(right_ring)
            {
                case 4:
                    K_leftside=(float)(left_turn_down[1] - leftside[left_turn_down[0] + 9]) / 9;//  X/Y
                    for(int i = left_turn_down[0];i >= longest_white_col[1];i--)//补左边界
                    {
                        uint8_t z;
                        z = (int)(left_turn_down[1] - K_leftside*(i - left_turn_down[0]));
                        if(leftside[i] == 0)leftside[i]=z;
                    }
                    break;
                case 5:
                    if(rightup_point_flag)
                    {
                        K_rightside = (float)-(rightside[MT9V03X_H - 1] - right_turn_up[1]) / (MT9V03X_H - 1 - right_turn_up[0]);
                        for(int i = right_turn_up[0]; i < MT9V03X_H - 1; i ++)//补右边界
                        {
                            uint8_t z;
                            z = (int)(rightside[MT9V03X_H - 1] - K_rightside*(i - MT9V03X_H + 1));
                            rightside[i] = z;
                        }
                    }
                    else
                    {
                        for(int i = right_turn_up[0]; i < MT9V03X_H - 1; i ++)//补右边界
                        {
                            if(leftside[i] != 0)
                                rightside[i] = leftside[i] + Standard_Width[i];
                            else rightside[i] = 0;
                        }
                    }
                    break;
            }
            break;
        case left_out_roundabout:
            switch(left_ring)
            {
                case 4:
                    K_rightside=(float)(right_turn_down[1] - rightside[right_turn_down[0] + 9]) / 9;//  X/Y
                    for(int i = right_turn_down[0];i >= longest_white_col[1];i--)//补右边界
                    {
                        uint8_t z;
                        z = (int)(right_turn_down[1] - K_rightside*(i-right_turn_down[0]));
                        if(rightside[i] == MT9V03X_W - 1)rightside[i]=z;
                    }
                    break;
                case 5:
                    if(leftup_point_flag)
                    {
                        K_leftside = (float)-(leftside[MT9V03X_H - 1] - left_turn_up[1]) / (MT9V03X_H - 1 - left_turn_up[0]);
                        for(int i = left_turn_up[0]; i < MT9V03X_H - 1; i ++)//补左边界
                        {
                            uint8_t z;
                            z = (int)(leftside[MT9V03X_H - 1] - K_leftside*(i - MT9V03X_H + 1));
                            leftside[i] = z;
                        }
                    }
                    else
                    {
                        for(int i = left_turn_up[0]; i < MT9V03X_H - 1; i ++)//补左边界
                        {
                            if(rightside[i] != MT9V03X_W - 1)
                                leftside[i] = rightside[i] - Standard_Width[i];
                            else leftside[i] = 0;
                        }
                    }
                    break;
            }
            break;
        default:
            break;
    }
}

void adding_line_process(void)
{
    switch(crossflag)
    {
        case 1:
            adding_line(normal_cross);
            break;
        case 2:
            adding_line(left_bias_cross);
            break;
        case 3:
            adding_line(right_bias_cross);
            break;
        default:
            break;
    }
    switch(left_ring)
    {
        case 1:
        case 2:             //左下找到拐点进入
            adding_line(left_in_roundabout);
            break;
        case 4:             //右下找到拐点出来
        case 5:             //路过出口继续补线
            adding_line(left_out_roundabout);
            break;
        default:
            break;
    }
    switch(right_ring)
    {
        case 1:
        case 2:             //右下找到拐点进入
            adding_line(right_in_roundabout);
            break;
        case 4:             //左下找到拐点出来
        case 5:             //右上拐点补线
            adding_line(right_out_roundabout);
            break;
        default:
            break;
    }
}
