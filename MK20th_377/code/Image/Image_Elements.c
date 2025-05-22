#include "Image_Elements.h"


//直道判断
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：判断直道
//  参数：无
//  返回值：无
//------------------------
//void decide_straight_line(void)
//{
//    uint8_t maxh = longest_white_col[1];
//    uint8_t i = 0;
//    uint8_t zcount = 0;
//    uint8_t ycount = 0;
//    uint8_t zdiucount2 = 0;
//    uint8_t ydiucount2 = 0;
//    uint8_t maxweight = 187;
//    uint8_t minweight = 0;
//    right_straight_line = 0;
//    left_straight_line = 0;
//
////--------------------------------------------------------------------------------------------右直线
//    for(i = 105; i >= maxh; i--)
//    {
//        maxweight = rightside[i] <= maxweight ? rightside[i] : maxweight;           //获得最右点
//        if(rightside[i] == MT9V03X_W - 1) ydiucount2++;          //右边丢线数
//        if(((rightside[i + 1] - rightside[i]) >= -2) && (rightside[i + 1] - rightside[i]) <= 4) ycount++;
//    }
//
//    if(ycount > (105 - maxh - ydiucount2) * 0.95
//        && maxh < 20
//        && abs(rightside[maxh + 12] - rightside[maxh + 2]) - (rightside[65] - rightside[55]) <= 2      //计算不同段斜率
//        && abs(rightside[maxh + 22] - rightside[maxh + 12]) - (rightside[75] - rightside[65]) <= 2
////                &&abs(rightside[maxh+32]-rightside[maxh+22])-(rightside[85]-rightside[75])<=2
////                &&abs(rightside[maxh+42]-rightside[maxh+32])-(rightside[95]-rightside[85])<=2
////                &&abs(rightside[maxh+52]-rightside[maxh+42])-(rightside[105]-rightside[95])<=2
////                &&abs(rightside[maxh+62]-rightside[maxh+52])-(rightside[115]-rightside[105])<=2
//        )right_straight_line = 1;
//    if(ydiucount2 > 10) right_straight_line = 0;
////----------------------------------------------------------------------------------------------------
//
////-----------------------------------------------------------------------------------------------------左直线
//    for(i = 105; i >= maxh; i--)
//    {
//        minweight = leftside[i] >= minweight ? leftside[i] : minweight;         //获得最左点
//        if(leftside[i] == 0) zdiucount2++;
//        if(((leftside[i + 1] - leftside[i]) >= -2) && (leftside[i + 1] - leftside[i]) <= 2) zcount++;
//    }
//
//    if(zcount > (105 - maxh - zdiucount2) * 0.95
//        && maxh < 20
//        && abs(leftside[maxh + 2] - leftside[maxh + 12]) - (leftside[55] - leftside[65]) <= 2
//        && abs(leftside[maxh + 12] - leftside[maxh + 22]) - (leftside[65] - leftside[75]) <= 2
////                        &&abs(leftside[maxh+22]-leftside[maxh+32])-(leftside[75]-leftside[85])<=2
////                        &&abs(leftside[maxh+32]-leftside[maxh+42])-(leftside[85]-leftside[95])<=2
////                        &&abs(leftside[maxh+42]-leftside[maxh+52])-(leftside[95]-leftside[105])<=2
////                        &&abs(leftside[maxh+52]-leftside[maxh+62])-(leftside[105]-leftside[115])<=2
//        ) left_straight_line = 1;
//    if(zdiucount2 > 10) left_straight_line = 0;
//
//}

//左1 右2
uint8_t decide_straight_line(uint8_t row,uint8_t dir)
{
    uint8_t maxh = longest_white_col[1];
    uint8_t i = 0;
    uint8_t zcount = 0;
    uint8_t ycount = 0;
    uint8_t zdiucount2 = 0;
    uint8_t ydiucount2 = 0;
    uint8_t maxweight = MT9V03X_H - 1;
    uint8_t minweight = 0;
    right_straight_line = 0;
    left_straight_line = 0;
   // uint8_t Left_down_poing_x = row;
    row = row > 105 ? 105 : row;

//--------------------------------------------------------------------------------------------左直线
    if(!dir)
    {
        for(i = row; i >= maxh; i--)
        {
            minweight = leftside[i] >= minweight ? leftside[i] : minweight;         //获得最左点
            if(leftside[i] == 0) zdiucount2++;
            if(((leftside[i] - leftside[i + 1]) <= 2) && (leftside[i + 1] - leftside[i]) <= 4) zcount++;
        }

        if(zcount > (row - maxh - zdiucount2) * 0.9
                && maxh < 20
                && abs(leftside[maxh + 2] - leftside[maxh + 12]) - (leftside[maxh + 12] - leftside[maxh + 22]) <= 2
                && abs(leftside[maxh + 12] - leftside[maxh + 22]) - (leftside[maxh + 22] - leftside[maxh + 32]) <= 2
        ) return 1;
        else return 0;
    }
//----------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------右直线
    else
    {
        for(i = row; i >= maxh; i--)
        {
            maxweight = rightside[i] <= maxweight ? rightside[i] : maxweight;           //获得最右点
            if(rightside[i] == MT9V03X_W - 1) ydiucount2++;          //右边丢线数
            if(((rightside[i] - rightside[i + 1]) <= 2) && (rightside[i + 1] - rightside[i]) <= 4) ycount++;
        }

        if(ycount > (row - maxh - ydiucount2) * 0.9
                && maxh < 20
                && abs(rightside[maxh + 12] - rightside[maxh + 2]) - (rightside[maxh + 22] - rightside[maxh + 12]) <= 2      //计算不同段斜率
                && abs(rightside[maxh + 22] - rightside[maxh + 12]) - (rightside[maxh + 32] - rightside[maxh + 22]) <= 2
        )return 1;
        else return 0;
    }

}

//-------------------------------------------------------------------------------------------------------------------
//  函数功能：十字判断
//  参数：无
//  返回值：无
//------------------------
void cross_recognize(void)
{
    if((left_ring == 0 && right_ring == 0)
            && rightdown_point_flag == 1
            && leftdown_point_flag == 1
            && longest_white_col[1] < 40
            && lost_leftline >= 20
            && lost_rightline >= 20)
    {
        crossflag = 1;//正十字
    }
    else if((left_ring == 0 && right_ring == 0)
            && leftdown_point_flag == 1
            && lost_rightline >= 60
            && longest_white_col[1] < 30)
    {
        crossflag = 2;//左斜十
    }
    else if((left_ring == 0 && right_ring == 0)
            && rightdown_point_flag==1
            && lost_leftline >= 60
            && longest_white_col[1] < 30)
    {
        crossflag = 3;//右斜十
    }
    else
    {
        crossflag = 0;
    }
//    ips200_show_int(200,120,crossflag,3);

}
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：圆环判断
//  参数：无
//  返回值：无
//------------------------
void ring_recognize()
{
    static float Now_Yaw = 0;
    uint8_t Straght_Line = 0;
    float dt = 0;
    ips200_show_int(170,120,left_ring,1);
    ips200_show_int(170,136,right_ring,1);

    ips200_show_int(200,120,lost_leftline,3);
    ips200_show_int(240,120,lost_rightline,3);
    ips200_show_float(280,120,Now_Yaw,2,1);

    ips200_show_int(200,136,leftdown_point_flag,1);
    ips200_show_int(240,136,rightdown_point_flag,1);
    switch(left_ring)
    {
        case 0 :
            if(!crossflag && !right_ring && !blockflag && !singleflag
                && leftdown_point_flag
                && lost_leftline > 20 &&!rightdown_point_flag               //圆环侧丢线较多，不统计另一侧是因为弯接圆环可能靠近出口导致另一侧丢线数量更多
                && longest_white_col[1] <= 8)

            {
                Straght_Line = decide_straight_line(MT9V03X_H - lost_rightline, 1);
                if(Straght_Line) left_ring += 1;//判断右侧除开下方丢线后是否为直线
            }
            break;
        case 1:
            if(leftup_point_flag == 1
                && (leftside[left_turn_up[0] + 2] == 0)
                && (leftside[left_turn_up[0] + 4] == 0)
                && (leftside[left_turn_up[0] + 6] == 0)
                && (leftside[left_turn_up[0] + 8] == 0)

                && (leftside[left_turn_up[0] - 2] != 0)
                && (leftside[left_turn_up[0] - 4] != 0)
                && (leftside[left_turn_up[0] - 6] != 0)
                && (leftside[left_turn_up[0] - 8] != 0))
                                                //左上找到拐点，拐点下面丢线上面不丢线，判断为到达入口
            {
                Now_Yaw = 0;
                system_start();                 //为下个状态开始计时
                left_ring += 1;
            }
            break;
        case 2:
            dt = system_getval_ms();            //再次进入的时间
            Now_Yaw += icm_data.gyro_z * dt;         //偏航角积分获得
            system_start();
            if(Now_Yaw >= 55 && Bias < 0)  //积分到一定值 并且满足左转误差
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
            Now_Yaw += icm_data.gyro_z * dt;    //偏航角积分获得
            system_start();
            if(Now_Yaw > 150 && rightdown_point_flag == 1)
            {
                system_getval();                //停止计时
                Now_Yaw = 0;                    //积分清零
                system_start();                 //开始计时
                left_ring += 1;                 //转了180度并且右下出现拐点
            }
            break;
        case 4:
            dt = system_getval_ms();            //再次进入的时间
            Now_Yaw += icm_data.gyro_z * dt;    //偏航角积分获得
            system_start();
            if(Now_Yaw > 20 //leftup_point_flag == 1 &&
                && (leftside[left_turn_up[0] + 4] == 0)
                && (lost_rightline + lost_leftline) > 50
                && decide_straight_line(MT9V03X_H - lost_rightline, 1)
                )
            {
                system_getval();                //停止计时
                Now_Yaw = 0;                    //积分清零
                left_ring += 1;
            }
            break;
        case 5:
            if( leftup_point_flag == 0
                && lost_leftline < 20
                && lost_rightline < 20
            )         //抽样几行不丢线
                left_ring = 0;
            break;
        default:
            left_ring = 0;
            break;
    }

    switch(right_ring)
        {
            case 0 :
                if(!crossflag && !left_ring && !blockflag && !singleflag
                    && rightdown_point_flag
                    && lost_rightline > 20 &&!leftdown_point_flag               //圆环侧丢线较多，不统计另一侧是因为弯接圆环可能靠近出口导致另一侧丢线数量更多
                    && longest_white_col[1] <= 8)

                {
                    Straght_Line = decide_straight_line(MT9V03X_H - lost_leftline, 0);
                    if(Straght_Line) right_ring += 1;//判断右侧除开下方丢线后是否为直线
                }
                break;
            case 1:
                if(rightup_point_flag == 1
                    && (rightside[right_turn_up[0] + 2] == MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] + 4] == MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] + 6] == MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] + 8] == MT9V03X_W - 1)

                    && (rightside[right_turn_up[0] - 2] != MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] - 4] != MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] - 6] != MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] - 8] != MT9V03X_W - 1))
                                                    //左上找到拐点，拐点下面丢线上面不丢线，判断为到达入口
                {
                    Now_Yaw = 0;
                    system_start();                 //为下个状态开始计时
                    right_ring += 1;
                }
                break;
            case 2:
                dt = system_getval_ms();            //再次进入的时间
                Now_Yaw -= icm_data.gyro_z * dt;         //偏航角积分获得
                system_start();
                if(Now_Yaw >= 55 && Bias > 0)  //积分到一定值 并且满足右转误差
                {
                    system_getval();                //停止计数
                    Now_Yaw = 0;                    //积分清零
                    system_start();                 //为下个状态开始计时
                    right_ring += 1;                 //进入路口并转了角度，停止补线并进入圆环中循迹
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
                Now_Yaw -= icm_data.gyro_z * dt;    //偏航角积分获得
                system_start();
                if(Now_Yaw > 150 && leftdown_point_flag == 1)
                {
                    system_getval();                //停止计时
                    Now_Yaw = 0;                    //积分清零
                    system_start();                 //开始计时
                    right_ring += 1;                 //转了180度并且右下出现拐点
                }
                break;
            case 4:
                dt = system_getval_ms();            //再次进入的时间
                Now_Yaw -= icm_data.gyro_z * dt;    //偏航角积分获得
                system_start();
                if(Now_Yaw > 20
                    && (rightside[right_turn_up[0] + 4] == MT9V03X_W - 1)
                    && (lost_rightline + lost_leftline) > 50
                    && decide_straight_line(MT9V03X_H - lost_rightline, 0))
                {
                    system_getval();                //停止计时
                    Now_Yaw = 0;                    //积分清零
                    right_ring += 1;
                }
                break;
            case 5:
                if( rightup_point_flag == 0
                    && lost_leftline < 20
                    && lost_rightline < 20
                )         //抽样几行不丢线
                    right_ring = 0;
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
    uint8_t L_Cnt = 0, R_Cnt = 0;
    uint8_t X_Left = 0, X_Right = 0;                 //搜索列开始结束
    uint8_t Y_Up = 0, Y_Down = 0;                 //搜索行开始结束
    float L_W = 0;
    static float Target_Origin = 0;
    static uint16_t Cnt = 0;
    ips200_show_uint(170, 152, singleflag, 2);
    switch(singleflag)
    {
        case 0:
            if(!left_ring && !right_ring && !crossflag && !blockflag && !zebra_flag
                    &&longest_white_col[1] > 20)
            {
                for(uint8_t i = longest_white_col[1] + 5; i < MT9V03X_H - 5; i ++)
                {
                    if(abs(leftside[i] - leftside[i - 5]) < 10
                            && abs(leftside[i + 10] - leftside[i + 5]) < 10
                            && abs(leftside[i] - leftside[i + 5]) > 15 && !R_Cnt)                //寻找突变点
                    {
                        L_Cnt += 1;
                        if(L_Cnt == 1)
                        {
                            X_Left = leftside[i];
                            Y_Up = i;
                        }
                        else if(L_Cnt == 2)
                        {
                            X_Right = leftside[i];         //记录两点列
                            Y_Down = i;
                        }
                        i += 5;                             //记录到后就直接跳转5行接着搜索
                    }
                    if(abs(rightside[i] - rightside[i - 5]) < 10
                            && abs(rightside[i + 10] - rightside[i + 5]) < 10
                            && abs(rightside[i] - rightside[i + 5]) > 15 && !L_Cnt)
                    {
                        R_Cnt += 1;
                        if(R_Cnt == 1)
                        {
                            X_Right = rightside[i];
                            Y_Up = i;
                        }
                        else if(R_Cnt == 2)
                        {
                            X_Left = rightside[i];         //记录两点列
                            Y_Down = i;
                        }
                        i += 5;
                    }
                    if(L_Cnt >= 2 || R_Cnt >= 2)
                    {
                        ips200_draw_line(132, Y_Up, 239, Y_Up, RGB565_PINK);
                        ips200_draw_line(132 + X_Left, 0, 132 + X_Left, MT9V03X_H, RGB565_PINK);
                        ips200_draw_line(132, Y_Down, 239, Y_Down, RGB565_PINK);
                        ips200_draw_line(132 + X_Right, 0, 132 + X_Right, MT9V03X_H, RGB565_PINK);

                        L_W = (X_Right - X_Left)/((Y_Down - Y_Up) * 1.0);
                        ips200_show_float(200, 152, L_W, 3, 3);
                        if(L_W > 0 && L_W < 3)singleflag += 1;
                        break;
                    }
                }
            }
            break;
        case 1:
            Target_Origin = Target;                 //记录原始值
            Target *= 0.5;                          //减速慢行
            singleflag += 1;
            break;
        case 2:
            if(longest_white_col[1] < 10 && decide_straight_line(100, 0) && decide_straight_line(100, 1)
                    && fabs(eulerAngle.roll) < 3)
            {
                for(uint8_t i = 40; i < MT9V03X_H - 5; i ++)
                {
                    if((leftside[i + 1] - leftside[i + 2]) < 5 && (leftside[i + 2] - leftside[i + 3]) < 5
                            && (leftside[i] - leftside[i + 1]) > 10)                //寻找突变点
                    {
                        L_Cnt += 1;
                    }
                    if((rightside[i + 2] - rightside[i + 1]) < 5 && (rightside[i + 3] - rightside[i + 2]) < 5
                            && (rightside[i + 1] - rightside[i]) > 10)
                    {
                        R_Cnt += 1;
                    }
                    if(L_Cnt == 0 && R_Cnt == 0)        //左右都没有突变点
                    {
                        singleflag += 1;
                        system_start();
                        break;
                    }
                }
            }
            break;
        case 3:
            Cnt += system_getval_ms();
            system_start();
            if(Cnt > 400)
            {
                singleflag += 1;
                Cnt += system_getval_ms();
                Cnt = 0;
            }
            break;
        case 4:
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

//    ips200_show_int(170,152,blockflag,1);
//    ips200_show_int(200,152,lost_leftline + lost_rightline,3);
//    ips200_show_int(270,152,longest_white_col[1],3);

    switch (blockflag)
    {
        case 0:
            if( //!crossflag && !left_ring && !right_ring && !singleflag && !ramp_flag &&
//                    Start_Flag == 2       //元素互斥
                lost_leftline + lost_rightline > 40              //丢线在一定区间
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
                for(uint8_t i = every_longest_white_col[Mid_X] - 3; i > 0; i --)                            //从中心X对应最长白列向上遍历，寻找黑白跳变
                {
                    temp1 = mt9v03x_image[i][Mid_X * 5];
                    temp2 = mt9v03x_image[i - 5][Mid_X * 5];
                    temp3 = ((temp1 - temp2) << 8) / (temp1 + temp2);

                    if((temp3 < -CBH_Threshold || temp2 > white_max_point))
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

                if(fabs(K) < 0.4 && L_W > 3.5 && L_W < 8)                                                 //计算长宽比和最长白列斜率
                    blockflag += 1;          //满足起跳距离的最长白列超过总数量的0.8 &&  Count_Satis > 0.8 * Count_All && Path_Width > 70
            }
        break;
        case 1:
            Bias /= 8;
            Jump_Times += 1;
            if(Jump_Flag) blockflag += 1;   //已经起跳
            break;
        case 2:
            Bias /= 8;
            if(!Jump_Flag)blockflag = 0;    //跳跃结束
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

uint8_t zebra_line_recognize(uint8_t Row_Start, uint8_t Row_End, uint8_t Cmp_Width)
{
    uint8_t Row_Num = Row_Start - Row_End + 1;
    uint16_t Path_Width = 0;
    static uint8_t Round = 0;
    static uint16_t Cnt = 0,Cnt_Flag = 1;
    if (longest_white_col[1] < 10 && Bias < 10 && Cnt_Flag)           //左右不丢线，最长白列小，误差小
    {
        for(uint8_t i = Row_Start; i > Row_End; i--)
        {
            if(leftside[i] == 0 || rightside[i] == MT9V03X_W - 1)
            {
                zebra_flag = 0;
                return 0;
            }
            Path_Width += rightside[i] - leftside[i];
        }
        //判断赛道宽度是否突变（斑马线区域变窄）
        if(Path_Width < Cmp_Width * Row_Num)
        {
            Round += 1;
            Cnt_Flag = 0;
            zebra_flag = 1;
        }
        else zebra_flag = 0;
    }
    else zebra_flag = 0;

    if(!Cnt_Flag && Round < Round_Times + 1)
    {
        Cnt ++;
        if(Cnt > 600)
        {
            Cnt = 0;
            Cnt_Flag = 1;
        }
    }

    if(Round >= Round_Times + 1)
    {
        Target = 0;
        Cnt_Flag = 0;
        Cnt += 1;
        if(Cnt > 100) Start_Flag = 0;
    }

//    ips200_show_uint(132, 136, Round, 3);
    return 0;
}
