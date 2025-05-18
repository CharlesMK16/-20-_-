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
                    K_rightside= (float)-(rightside[MT9V03X_H - 1] - right_turn_down[1]) /  (MT9V03X_H - 1 - right_turn_down[0]);
                    for(uint8_t i = right_turn_down[0] ; i > longest_white_col[1] ; i --)
                    {
                        if(rightside[i] == MT9V03X_W - 1)
                            rightside[i] = rightside[i] - K_rightside * (i - MT9V03X_H);
                    }
                    break;
                case 2:
                    K_leftside=(float)-(leftside[95]-right_turn_up[1])/(95-right_turn_up[0]);//  X/Y
                    for(int i=95;i>=longest_white_col[1];i--)//补左边界
                    {
                        uint8_t z;
                        z = (int)(leftside[95]-K_leftside*(i-95));
                        leftside[i]=z;
                    }
                    break;
            }
            break;
        case left_in_roundabout:
            switch(left_ring)
            {
                case 1:
                    K_leftside= (float)-(leftside[MT9V03X_H - 1] - left_turn_down[1]) /  (MT9V03X_H - 1 - left_turn_down[0]);
                    for(uint8_t i = left_turn_down[0] ; i > longest_white_col[1] ; i --)
                    {
                        if(leftside[i] == 0)
                            leftside[i] = leftside[i] - K_leftside * (i - MT9V03X_H);
                    }
                    break;
                case 2:
                    K_rightside=(float)-(rightside[95]-left_turn_up[1])/(95-left_turn_up[0]);//  X/Y
                    for(int i=95;i>=longest_white_col[1];i--)//补左边界
                    {
                        uint8_t z;
                        z = (int)(rightside[95]-K_rightside*(i-95));
                        rightside[i]=z;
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
                        z = (int)(leftside[left_turn_down[0]]-K_leftside*(i - left_turn_down[0]));
                        if(leftside[i] == 0)leftside[i]=z;
                    }
                    break;
                case 5:
                    K_rightside=(float)(rightside[right_turn_up[0] - 5]-right_turn_up[1]) / 5;
                    for(int i = right_turn_up[0]; rightside[i - 1] < MT9V03X_W; i ++)//补右边界
                    {
                        uint8_t z;
                        z = (int)(rightside[right_turn_up[0]] - K_rightside*(i - right_turn_up[0]));
                        if(rightside[i] == MT9V03X_W - 1)rightside[i]=z;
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
                        z = (int)(rightside[right_turn_down[0]]-K_rightside*(i-right_turn_down[0]));
                        if(rightside[i] == MT9V03X_W - 1)rightside[i]=z;
                    }
                    break;
                case 5:
                    K_leftside=(float)(leftside[left_turn_up[0] - 5]-left_turn_up[1]) / 5;
                    for(int i = left_turn_up[0]; leftside[i - 1] > 0; i ++)//补左边界
                    {
                        uint8_t z;
                        z = (int)(leftside[left_turn_up[0]] - K_leftside*(i - left_turn_up[0]));
                        if(leftside[i] == 0)leftside[i]=z;
                    }
                    break;
            }
            break;
        case singlebridge:
//            if(Lsingleflag == 1)
//            {
//                K_leftside=(float)-(leftside[Left_Jump[0]] - leftside[Left_Jump[1]]) / (Left_Jump[0] - Left_Jump[1]);//  X/Y
//                for(int i = Left_Jump[0];i >= longest_white_col[1];i--)//补左边界
//                {
//                    uint8_t z;
//                    z = (int)(leftside[Left_Jump[0]] - K_leftside*(i - Left_Jump[0]));
//                    leftside[i]=z;
//                }
//            }
//            else if(Lsingleflag == 2)
//            {
//                K_leftside=(float)-(leftside[Left_Jump[0]] - leftside[Left_Jump[0] - 5]) / 5;//  X/Y
//                for(int i = Left_Jump[0]; i < MT9V03X_H - 1; i++)//补右边界
//                {
//                    uint8_t z;
//                    z = (int)(leftside[Left_Jump[0]] - K_leftside*(i - Left_Jump[0]));
//                    leftside[i]=z;
//                }
//            }
//            if(Rsingleflag == 1)
//            {
//                K_rightside=(float)-(rightside[Right_Jump[0]] - rightside[Right_Jump[1]]) / (Right_Jump[0] - Right_Jump[1]);//  X/Y
//                for(int i = Right_Jump[0];i >= longest_white_col[1];i--)//补右边界
//                {
//                    uint8_t z;
//                    z = (int)(rightside[Right_Jump[0]] - K_rightside*(i - Right_Jump[0]));
//                    rightside[i]=z;
//                }
//            }
//            else if(Rsingleflag == 2)
//            {
//                K_rightside=(float)-(rightside[Right_Jump[0]] - rightside[Right_Jump[0] - 5]) / 5;//  X/Y
//                for(int i = Right_Jump[0]; i < MT9V03X_H - 1; i++)//补右边界
//                {
//                    uint8_t z;
//                    z = (int)(rightside[Right_Jump[0]] - K_rightside*(i - Right_Jump[0]));
//                    rightside[i]=z;
//                }
//            }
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
    if(singlebridge)adding_line(singlebridge);
}
