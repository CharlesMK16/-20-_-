#include "Image_Elements.h"


//直道判断
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：判断直道
//  参数：从row开始向上判断，dir为0时是左边界，1是右边界
//  返回值：1为直道
//------------------------
uint8_t decide_straight_line(uint8_t row,uint8_t dir,float* K)
{
    uint8_t maxh = longest_white_col[1];
    uint8_t i = 0;
    uint8_t zcount = 0;
    uint8_t ycount = 0;
    uint8_t maxweight = MT9V03X_H - 1;
    uint8_t minweight = 0;
    right_straight_line = 0;
    left_straight_line = 0;

    row = row < longest_white_col[1] + 5 ? longest_white_col[1] + 5 : row;
    row = row > MT9V03X_H - 5 ? MT9V03X_H - 5 : row;                                //限制row范围，防止取到最下方和白列之上
//--------------------------------------------------------------------------------------------左直线
    if(!dir)
    {
        for(i = row; i >= maxh; i--)
        {
            minweight = leftside[i] >= minweight ? leftside[i] : minweight;         //获得最左点
            if(((leftside[i] - leftside[i + 1]) <= 2) && (leftside[i + 1] - leftside[i]) <= 4 && leftside[i] != 0) zcount++;
        }

        if(zcount > (row - maxh) * 0.9
                && maxh < 20
                && abs(leftside[maxh + 2] - leftside[maxh + 12]) - (leftside[maxh + 12] - leftside[maxh + 22]) <= 2
                && abs(leftside[maxh + 12] - leftside[maxh + 22]) - (leftside[maxh + 22] - leftside[maxh + 32]) <= 2)
        {
            if((longest_white_col[1] + 5 - row) != 0 && K != NULL)
                *K = (leftside[longest_white_col[1] + 5] - leftside[row])
                    / (1.0*(longest_white_col[1] + 5 - row));           //计算最长白列到不丢线处的斜率
            else if(K != NULL)
                *K = (leftside[longest_white_col[1]] - leftside[row])
                    / (1.0*(longest_white_col[1] - row));           //防止除零
            return 1;
        }
        else return 0;
    }
//----------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------右直线
    else
    {
        for(i = row; i >= maxh; i--)
        {
            maxweight = rightside[i] <= maxweight ? rightside[i] : maxweight;           //获得最右点
            if(((rightside[i] - rightside[i + 1]) <= 2) && (rightside[i + 1] - rightside[i]) <= 4 && rightside[i] != MT9V03X_W - 1) ycount++;
        }

        if(ycount > (row - maxh) * 0.9
                && maxh < 20
                && abs(rightside[maxh + 12] - rightside[maxh + 2]) - (rightside[maxh + 22] - rightside[maxh + 12]) <= 2      //计算不同段斜率
                && abs(rightside[maxh + 22] - rightside[maxh + 12]) - (rightside[maxh + 32] - rightside[maxh + 22]) <= 2)
        {
            if((longest_white_col[1] + 5 - row) != 0 && K != NULL)
                *K = (rightside[longest_white_col[1] + 5] - rightside[row])
                        / (1.0*(longest_white_col[1] + 5 - row));           //计算最长白列到不丢线处的斜率
            else if(K != NULL)
                *K = (rightside[longest_white_col[1]] - rightside[row])
                        / (1.0*(longest_white_col[1] - row));           //防止除零
            return 1;
        }
        else return 0;
    }

    return 0;
}

//-------------------------------------------------------------------------------------------------------------------
//  函数功能：十字判断
//  参数：无
//  返回值：无
//------------------------
void cross_recognize(void)
{
    if(!left_ring && !right_ring && !singleflag
            && rightdown_point_flag == 1
            && leftdown_point_flag == 1
            && longest_white_col[1] < 20
            && lost_leftline >= 20
            && lost_rightline >= 20)
    {
        crossflag = 1;//正十字
    }
    else if(!left_ring && !right_ring && !singleflag
            && leftdown_point_flag == 1
            && lost_rightline >= 80
            && longest_white_col[1] < 30)
    {
        crossflag = 2;//左斜十
    }
    else if(!left_ring && !right_ring && !singleflag
            && rightdown_point_flag==1
            && lost_leftline >= 80
            && longest_white_col[1] < 30)
    {
        crossflag = 3;//右斜十
    }
    else if(!left_ring && !right_ring && !singleflag
            && rightup_point_flag == 1
            && leftup_point_flag == 1
            && longest_white_col[1] < 20
            && lost_leftline > 50
            && lost_rightline > 50)
    {
        crossflag = 4;  //十字中
    }
    else
    {
        crossflag = 0;
    }
//    ips200_show_int(170,152,crossflag,1);
//    ips200_show_uint(180,120,lost_leftline,3);
//    ips200_show_uint(180,136,lost_rightline,3);
//    ips200_show_uint(230,120,leftup_point_flag, 1);
//    ips200_show_uint(230,136,leftdown_point_flag, 1);
//    ips200_show_uint(270,120,rightup_point_flag, 1);
//    ips200_show_uint(270,136,rightdown_point_flag, 1);

}
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：圆环判断
//  参数：无
//  返回值：无
//------------------------
void ring_recognize()
{
    static float Now_Yaw = 0;
    static float Bias_Up_Ori = 0, Bias_Down_Ori = 0;
    uint8_t Straight_Line_L = 0, Straight_Line_R = 0;
    float dt = 0;
//    float K_Left = 0, K_Right = 0;
//
//    ips200_show_uint(170,120,left_ring,1);
//    ips200_show_uint(170,136,right_ring,1);
//
//    ips200_show_uint(180,120,ring_left_point,3);
//    ips200_show_uint(180,136,ring_right_point,3);
//    ips200_show_uint(210,120,decide_straight_line(MT9V03X_H - lost_leftline, 0, &K_Left),1);
//    ips200_show_uint(210,136,decide_straight_line(MT9V03X_H - lost_rightline, 1, &K_Right),1);
//    ips200_show_uint(230,120,leftdown_point_flag, 1);
//    ips200_show_uint(230,136,rightdown_point_flag, 1);
//    ips200_show_float(280,120,Now_Yaw,2,1);

    switch(left_ring)
        {
            case 0 :
                if(!crossflag && !right_ring && !blockflag && !singleflag
                    && leftdown_point_flag &&!rightdown_point_flag
                    && lost_leftline > 30 && lost_leftline < 100                //圆环侧丢线较多，不统计另一侧是因为弯接圆环可能靠近出口导致另一侧丢线数量更多
                    && longest_white_col[1] <= 8)
                {
                    Straight_Line_L = decide_straight_line(MT9V03X_H - lost_leftline, 0, NULL);
                    Straight_Line_R = decide_straight_line(MT9V03X_H - lost_rightline, 1, NULL);

                    if(Straight_Line_L == 0 && Straight_Line_R == 1
                        && leftside[left_turn_down[0] - 2] == 0
                        && leftside[left_turn_down[0] - 5] == 0)                //拐点上面几个点肯定丢线
                        left_ring += 1;                                         //左边不是直线，右边是直线

                    Bias_Up_Ori = Bias_Up;
                    Bias_Down_Ori = Bias_Down;                                  //进入圆环后把前瞻拉低，防止误差突变
                }
                break;
            case 1:
                Bias_Up = Bias_Up_Ori > ring_left_point ? Bias_Up_Ori : ring_left_point;
                Bias_Down = Bias_Up + Bias_Down_Ori - Bias_Up_Ori;

                if(ring_left_point > 40 && ring_left_point < 65
                        && !leftdown_point_flag)                                   //到达入口
                {
                    Now_Yaw = 0;
                    system_start();                 //为下个状态开始计时
                    Bias_Up = Special_Up;
                    Bias_Down = Special_Down;
                    left_ring += 1;
                }
                break;
            case 2:
                dt = system_getval_ms();            //再次进入的时间
                Now_Yaw += icm_data.gyro_z * dt * 0.057;         //偏航角积分获得,转化为角度和s的系数
                system_start();

                if(Now_Yaw >= 60)  //积分到一定值
                {
                    system_getval();                //停止计数
                    Now_Yaw = 0;                    //积分清零
                    system_start();                 //为下个状态开始计时
                    left_ring += 1;                 //进入路口并转了40度，停止补线并进入圆环中循迹
                }
                else if(Now_Yaw <= -20)
                {
                    system_getval();                //停止计数
                    Now_Yaw = 0;                    //积分清零
                    left_ring = 0;                  //反着拐弯，退出状态机
                }
                break;
            case 3:
                dt = system_getval_ms();            //再次进入的时间
                Now_Yaw += icm_data.gyro_z * dt * 0.057;    //偏航角积分获得
                system_start();

                if(Now_Yaw > 90 && rightdown_point_flag == 1)
                {
                    system_getval();                //停止计时
                    Now_Yaw = 0;                    //积分清零
                    system_start();                 //开始计时
                    left_ring += 1;                 //转了180度并且右下出现拐点
                }
                break;
            case 4:
                dt = system_getval_ms();            //再次进入的时间
                system_start();
                Now_Yaw += icm_data.gyro_z * dt * 0.057;    //偏航角积分获得

                if(Now_Yaw > 60 //leftup_point_flag == 1 &&
    //                && (lost_rightline <= 75 || leftup_point_flag == 1)
    //                && lost_leftline  >= 25
    //                && lost_leftline  <= 50
    //                && decide_straight_line(MT9V03X_H - lost_rightline, 1, NULL)
    //                && !rightdown_point_flag
                )
                {
                    system_getval();                //停止计时
                    Now_Yaw = 0;                    //积分清零
                    left_ring += 1;
                }
                break;
            case 5:
                if( leftup_point_flag == 0
                        &&decide_straight_line(MT9V03X_H - lost_leftline, 0, NULL)
                        &&decide_straight_line(MT9V03X_H - lost_rightline, 1, NULL)
                )         //抽样几行不丢线
                {
                    Bias_Up = Bias_Up_Ori;
                    Bias_Down = Bias_Down_Ori;
                    left_ring = 0;
                }
                break;
            default:
                left_ring = 0;
                break;
        }

        switch(right_ring)
            {
                case 0 :
                    if(!crossflag && !left_ring && !blockflag && !singleflag
                        && rightdown_point_flag &&!leftdown_point_flag
                        && lost_rightline > 30 && lost_rightline < 100               //圆环侧丢线较多，不统计另一侧是因为弯接圆环可能靠近出口导致另一侧丢线数量更多
                        && longest_white_col[1] <= 8)

                    {
                        Straight_Line_L = decide_straight_line(MT9V03X_H - lost_leftline, 0, NULL);
                        Straight_Line_R = decide_straight_line(MT9V03X_H - lost_rightline, 1, NULL);

                        if(Straight_Line_R == 0 && Straight_Line_L == 1
                            && rightside[right_turn_down[0] - 2] == MT9V03X_W - 1
                            && rightside[right_turn_down[0] - 5] == MT9V03X_W  - 1)     //拐点上面几个点肯定丢线
                            right_ring += 1;                                         //外侧是直线

                        Bias_Up_Ori = Bias_Up;
                        Bias_Down_Ori = Bias_Down;                                  //进入圆环后把前瞻拉低，防止误差突变
                    }
                    break;
                case 1:
                    Bias_Up = Bias_Up_Ori > ring_right_point ? Bias_Up_Ori : ring_right_point;
                    Bias_Down = Bias_Up + Bias_Down_Ori - Bias_Up_Ori;

                    if(ring_right_point > 40 && ring_right_point < 65
                            && !rightdown_point_flag)                                   //到达入口
                    {
                        Now_Yaw = 0;
                        system_start();                 //为下个状态开始计时
                        Bias_Up = Special_Up;
                        Bias_Down = Special_Down;
                        right_ring += 1;
                    }
                    break;
                case 2:
                    dt = system_getval_ms();            //再次进入的时间
                    Now_Yaw -= icm_data.gyro_z * dt * 0.057;         //偏航角积分获得
                    system_start();

                    if(Now_Yaw >= 60)  //积分到一定值
                    {
                        system_getval();                //停止计数
                        Now_Yaw = 0;                    //积分清零
                        system_start();                 //为下个状态开始计时
                        right_ring += 1;                 //进入路口并转了40度，停止补线并进入圆环中循迹
                    }
                    else if(Now_Yaw <= -20)
                    {
                        system_getval();                //停止计数
                        Now_Yaw = 0;                    //积分清零
                        right_ring = 0;                  //反着拐弯，退出状态机
                    }
                    break;
                case 3:
                    dt = system_getval_ms();            //再次进入的时间
                    Now_Yaw -= icm_data.gyro_z * dt * 0.057;    //偏航角积分获得
                    system_start();
                    if(Now_Yaw > 90 && leftdown_point_flag == 1)
                    {
                        system_getval();                //停止计时
                        Now_Yaw = 0;                    //积分清零
                        system_start();                 //开始计时
                        right_ring += 1;                 //转了180度并且左下出现拐点
                    }
                    break;
                case 4:
                    dt = system_getval_ms();            //再次进入的时间
                    system_start();
                    Now_Yaw -= icm_data.gyro_z * dt * 0.057;    //偏航角积分获得

                    if(Now_Yaw > 60 //leftup_point_flag == 1 &&
        //                && (lost_rightline <= 75 || leftup_point_flag == 1)
        //                && lost_leftline  >= 25
        //                && lost_leftline  <= 50
        //                && decide_straight_line(MT9V03X_H - lost_rightline, 1, NULL)
        //                && !rightdown_point_flag
                    )
                    {
                        system_getval();                //停止计时
                        Now_Yaw = 0;                    //积分清零
                        right_ring += 1;
                    }
                    break;
                case 5:
                    if( rightup_point_flag == 0
                            &&decide_straight_line(MT9V03X_H - lost_leftline, 0, NULL)
                            &&decide_straight_line(MT9V03X_H - lost_rightline, 1, NULL)
                    )         //抽样几行不丢线
                    {
                        Bias_Up = Bias_Up_Ori;
                        Bias_Down = Bias_Down_Ori;
                        right_ring = 0;
                    }
                    break;
                default:
                    right_ring = 0;
                    break;
            }
}
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：单边桥判断
//  参数：无
//  返回值：无
//------------------------
void single_bridge_recognize()
{
    uint8_t X = 0, Y = 0;                 //找到的跳变点坐标
    static float Target_Origin = 0;
    static uint16_t Cnt = 0;
    uint8_t Count = 0,Count_Sin = 0;                      //不满足赛宽的点数量
    float Speed = - Motor_Speed_L - Motor_Speed_R;      //总速度
//    ips200_show_uint(170, 152, singleflag, 2);
    switch(singleflag)
    {
        case 0:
            if(!left_ring && !right_ring && !crossflag && !blockflag && !zebra_flag && Start_Flag == 2
                    && lost_leftline + lost_rightline < 40 && longest_white_col[1] > 5)
            {
                for(uint8_t i = MT9V03X_H / 2; i > longest_white_col[1] && i > 5; i --)
                {
                    if((leftside[i + 5] - leftside[i + 10]) * 6 < leftside[i] - leftside[i + 5] && rightside[i] - leftside[i] < 0.7 * Standard_Width[i] && decide_straight_line(MT9V03X_H - 1, 1 , NULL))                //寻找突变点
                    {
                        X = (uint8_t)leftside[i];
                        Y = i;
                        singleflag += 1;
                        break;
                    }
                    if((rightside[i + 10] - rightside[i + 5]) * 6 < rightside[i + 5] - rightside[i] && rightside[i] - leftside[i] < 0.7 * Standard_Width[i] && decide_straight_line(MT9V03X_H - 1, 0 , NULL))
                    {
                        X = (uint8_t)rightside[i];
                        Y = i;
                        singleflag += 1;
                        break;
                    }
                }
//                ips200_draw_line(132, Y, 239, Y, RGB565_PINK);
//                ips200_draw_line(132 + X, 0, 132 + X, MT9V03X_H, RGB565_PINK);
            }
            break;
        case 1:
            Target_Origin = Target;                 //记录原始值
            Target = -80;                          //直接刹停下来
            singleflag += 1;
            break;
        case 2:
            if(Speed <= 2 * 800)
            {
                singleflag += 1;
                Target = 80;                    //确认停下来以后再加速到单边桥速度
            }
            break;
        case 3:
            if(fabs(eulerAngle.roll) >= 10)      //已经上了第一个单边桥之后开始判断退出
            {
                singleflag += 1;
                break;
            }
            break;
        case 4:
            if(longest_white_col[1] < 10 //&& decide_straight_line(100, 0, NULL) && decide_straight_line(100, 1, NULL)
                    && lost_leftline < 20 && lost_rightline < 20)
            {
                for(uint8_t i = MT9V03X_H - 5; i > longest_white_col[1]; i -= 5)
                {
                    Count ++;
                    if((rightside[i] - leftside[i]) < 0.6 * Standard_Width[i])
                        Count_Sin ++;
                }
                if((Count_Sin / (Count * 1.0)) < 0.1)
                {
                    singleflag += 1;
                    system_start();
                }
                break;
            }
            break;
        case 5:
            Cnt += system_getval_ms();
            system_start();
            if(Cnt > 400)
            {
                singleflag += 1;
                Cnt += system_getval_ms();
                Cnt = 0;
            }
            break;
        case 6:
            Target = Target_Origin;
            singleflag = 0;
            break;
        default:
            break;
    }

}
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：横断判断
//  参数：无
//  返回值：无
//------------------------
void block_recognize()
{
    uint8_t Search_Y = longest_white_col[1] + 10, Start_X = 0, End_X = 0,Mid_X = 0;
    float K = 0;               //左右最长白列斜率
    uint8_t Count_All = 0,Count_Satis = 0;  //左右边线中采样数及最长白列不突变数
    static uint8_t Jump_Times = 0;
    uint8_t Black_Width = 0,Black_Length = 0;    //黑块宽度 长度
    float L_W = 0;                               //黑块长宽比
    int16_t temp1 = 0,temp2 = 0,temp3 = 0;       //差比和暂存

//    ips200_show_int(170,152,Jump_Flag,1);
//    ips200_show_int(200,152,lost_leftline + lost_rightline,3);
//    ips200_show_int(270,152,longest_white_col[1],3);

    switch (blockflag)
    {
        case 0:
            if( //!crossflag && !left_ring && !right_ring &&  && !ramp_flag &&
                    Start_Flag == 2       //元素互斥
                && lost_leftline + lost_rightline > 2 * Jump_Dis              //丢线在一定区间
                && lost_leftline + lost_rightline < 120
                && longest_white_col[1] > Jump_Dis
//                && find_jump_point(Jump_Dis, Jump_Dis + 20) >= 2       //需要调整，左右跳变点数
                && Jump_Times < Max_Jump_Times)                       //基础条件，判断丢线数在一个区间，最长白列不是一望无际
            {
                Start_X = (leftside[Search_Y] + 5) / 5;
                End_X   = (rightside[Search_Y] - 5) / 5 > Start_X ? (rightside[Search_Y] - 5) / 5 : Start_X + 1;    //最长白列判断范围

                for(uint8_t i = Start_X; i < End_X; i ++)
                {
                    if(abs(every_longest_white_col[i] - longest_white_col[1]) < 10)Count_Satis ++;
                    Count_All ++;
                }

                K = (every_longest_white_col[End_X] - every_longest_white_col[Start_X]) / ((End_X - Start_X) * 1.0);

                Black_Length = rightside[Search_Y] - leftside[Search_Y];                                    //黑块长度

                Mid_X = (Start_X + End_X) / 2;                                                              //求黑块中心X
                for(uint8_t i = every_longest_white_col[Mid_X] - 3; i > 5; i --)                            //从中心X对应最长白列向上遍历，寻找黑白跳变
                {
                    temp1 = mt9v03x_image[i][Mid_X * 5];
                    temp2 = mt9v03x_image[i - 5][Mid_X * 5];
                    temp3 = ((temp1 - temp2) << 8) / (temp1 + temp2);

                    if((temp3 < -CBH_Threshold || temp2 > white_max_point || i == 5))                        //差比和满足跳变，快速搜索到白色，到达最上边
                    {
                        Black_Width = every_longest_white_col[Mid_X] - i;
                        if(Black_Width < 15 && every_longest_white_col[Mid_X] > 20)                         //误差较小，且距离不远，说明扫到了横断的第一个棱
                        {
//                            ips200_draw_line(132, i, 319, i, RGB565_PURPLE);                                    //找到第一个跳变点
                            for(uint8_t j = i - 5; j > 0; j --)
                            {
                                temp1 = mt9v03x_image[j][Mid_X * 5];
                                temp2 = mt9v03x_image[j - 5][Mid_X * 5];
                                temp3 = ((temp1 - temp2) << 8) / (temp1 + temp2);
                                if((temp3 < -CBH_Threshold && temp2 > white_min_point) || temp2 > white_max_point)                               //找到第二个跳变点
                                {
                                    Black_Width = every_longest_white_col[Mid_X] - j;                                                        //找到第二个跳变点，记录宽度
//                                    ips200_draw_line(132, j, 319, j, RGB565_PINK);                              //最后一行
                                    break;
                                }
                            }
                        }
                        else
                        {
//                            ips200_draw_line(132, every_longest_white_col[Mid_X] - 2, 319, every_longest_white_col[Mid_X] - 2, RGB565_PURPLE);                                    //找到第一个跳变点
//                            ips200_draw_line(132, i, 319, i, RGB565_PINK);                              //最后一行
                            break;
                        }
                        break;
                    }                                          //计算长宽比
                }

                L_W = Black_Length / ((Black_Width + 1) * 1.0);

                if(fabs(K) < 0.4 && ((L_W > 3 && L_W < 6) || (L_W > 9 && L_W < 11)))                                                 //计算长宽比和最长白列斜率
                    blockflag += 1;          //满足起跳距离的最长白列超过总数量的0.8 &&  Count_Satis > 0.8 * Count_All && Path_Width > 70
            }
//            ips200_show_float(132, 136, L_W, 3,3);
        break;
        case 1:
            Bias = 0;
            Jump_Times += 1;
            if(Jump_Flag) blockflag += 1;   //已经起跳
            break;
        case 2:
            Bias = 0;
            if(Jump_Flag == 0 || Jump_Flag == 4) blockflag = 0;    //跳跃结束
            break;
//        case 3:
//            Tim = system_getval_ms();
//            system_start();
//            if(Tim > 1000)
//            {
//                Tim = system_getval_ms();
//                Tim = 0;
//                blockflag = 0;
//            }
//            break;
        default:
            break;
    }
//
//    ips200_show_uint(200,170,blockflag,3);
//    ips200_show_uint(270,170,lost_leftline + lost_rightline,3);
//    ips200_show_uint(270,200,longest_white_col[1],3);
//    ips200_show_float(200,200,L_W,2,2);
}

void zebra_line_recognize(const uint8_t Row_Start, const uint8_t Row_End)
{
    uint16_t Zebra_Num = 0;
    static uint8_t Round = 0,Status_Flag = 0;
    static uint16_t Time = 0;
//    ips200_show_uint(132, 152, Status_Flag, 1);
//    ips200_show_uint(158, 152, zebra_flag, 1);
    switch(Status_Flag)
    {
        case 0:
            if (longest_white_col[1] < 10 && Bias < 10)           //最长白列小，误差小
            {
                for(uint8_t i = Row_Start; i > Row_End; i--)
                {
                    if(leftside[i] != 0 && rightside[i] != MT9V03X_W - 1
                            && rightside[i] - leftside[i] < Standard_Width[i] / 3)  //宽度远小于标准宽度的点数
                        Zebra_Num += 1;
                    if(Zebra_Num > 0.8 * (Row_Start - Row_End + 1))                //0.8的行远小于标准宽度
                    {
                        Status_Flag += 1;
                        break;
                    }
                }
            }
            break;
        case 1:
            for(uint8_t i = Row_Start; i > Row_End; i --)
            {
                if(rightside[i] - leftside[i] < Standard_Width[i] / 3)
                    Zebra_Num += 1;
                if(Zebra_Num < 0.2 * (Row_Start - Row_End + 1))
                {
                    Round += 1;                                                     //远小于标准行的行数变少
                    system_start();
                    Status_Flag += 1;
                    break;
                }
            }
            break;
        case 2:
            if(Round >= Round_Times + 1)                                            //判断圈数
            {
                Status_Flag = 0;
                Round = 0;
                zebra_flag = 1;
            }
            else
            {
                Time += system_getval_ms();
                system_start();                                                         //记录准确时间
                if(Time > 2000)
                {
                    system_getval();                                                    //关闭计时器
                    Status_Flag = 0;                                                   //计时完毕
                    Time = 0;                                                           //延时一段时间重新判断
                    break;
                }
            }
            break;
        default:
            break;
    }
}
