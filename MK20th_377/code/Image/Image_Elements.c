#include "Image_Elements.h"


//直道判断
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：判断直道
//  参数：从row开始向上判断，dir为0时是左边界，1是右边界
//  返回值：1为直道
//------------------------
uint8_t decide_straight_line(uint8_t Start_row,uint8_t End_Row, uint8_t dir,float* K)
{
    uint8_t i = 0;
    uint8_t zcount = 0;
    uint8_t ycount = 0;

    Start_row = Start_row < longest_white_col[1] + 5 ? longest_white_col[1] + 5 : Start_row;
    Start_row = Start_row > MT9V03X_H - 5 ? MT9V03X_H - 5 : Start_row;                                //限制row范围，防止取到最下方和白列之上

    End_Row = End_Row > MT9V03X_H - 40 ? MT9V03X_H - 40 : End_Row;
//--------------------------------------------------------------------------------------------左直线
    if(!dir)
    {
        for(i = Start_row; i >= End_Row; i--)
        {
            if(abs(leftside[i - 1] - 2 * leftside[i] + leftside[i + 1]) <= 2
                    && abs(leftside[i - 3] - 2 * leftside[i] + leftside[i + 3]) <= 7
                    && leftside[i] != 0 && leftside[i - 1] >= leftside[i]
                    && leftside[i] >= leftside[i + 1])
                zcount++;
        }

        if(zcount > (Start_row - End_Row) * 0.85
                && abs((leftside[End_Row + 2] - leftside[End_Row + 12]) - (leftside[End_Row + 12] - leftside[End_Row + 22])) <= 4
                && abs((leftside[End_Row + 12] - leftside[End_Row + 22]) - (leftside[End_Row + 22] - leftside[End_Row + 32])) <= 4)
        {
            if((longest_white_col[1] + 5 - Start_row) != 0 && K != NULL)
                *K = (leftside[longest_white_col[1] + 5] - leftside[Start_row])
                    / (1.0*(longest_white_col[1] + 5 - Start_row));           //计算最长白列到不丢线处的斜率
            else if(K != NULL)
                *K = (leftside[longest_white_col[1]] - leftside[Start_row])
                    / (1.0*(longest_white_col[1] - Start_row));           //防止除零
            return 1;
        }
        else return 0;

    }
//----------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------右直线
    else
    {
        for(i = Start_row; i >= End_Row; i--)
        {
            if(abs(rightside[i - 1] - 2 *  rightside[i] + rightside[i + 1]) <= 2
                    && abs(rightside[i -3] - 2 * rightside[i] + rightside[i + 3]) <= 7
                    && rightside[i] != MT9V03X_W - 1 && rightside[i - 1] <= rightside[i]
                    && rightside[i] <= rightside[i + 1])
                ycount++;
        }

        if(ycount > (Start_row - End_Row) * 0.85
                && abs((rightside[End_Row + 12] - rightside[End_Row + 2]) - (rightside[End_Row + 22] - rightside[End_Row + 12])) <= 4      //计算不同段斜率
                && abs((rightside[End_Row + 22] - rightside[End_Row + 12]) - (rightside[End_Row + 32] - rightside[End_Row + 22])) <= 4)
        {
            if((longest_white_col[1] + 5 - Start_row) != 0 && K != NULL)
                *K = (rightside[longest_white_col[1] + 5] - rightside[Start_row])
                        / (1.0*(longest_white_col[1] + 5 - Start_row));           //计算最长白列到不丢线处的斜率
            else if(K != NULL)
                *K = (rightside[longest_white_col[1]] - rightside[Start_row])
                        / (1.0*(longest_white_col[1] - Start_row));           //防止除零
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
            && leftdown_point_flag
            && lost_rightline >= 60
            && longest_white_col[1] < 30)
    {
        crossflag = 2;//左斜十
    }
    else if(!left_ring && !right_ring && !singleflag
            && rightdown_point_flag
            && lost_leftline >= 60
            && longest_white_col[1] < 30)
    {
        crossflag = 3;//右斜十
    }
    else if(!left_ring && !right_ring && !singleflag
            && rightup_point_flag
            && leftup_point_flag == 1
            && longest_white_col[1] < 20
            && lost_leftline > 50
            && lost_rightline > 50)
    {
        crossflag = 4;  //十字中
    }
    else if(!left_ring && !right_ring && !singleflag
            && leftup_point_flag
            && longest_white_col[1] < 20
            && ((lost_leftline > 60 && lost_rightline > 60) || (lost_leftline + lost_rightline > 110)))
    {
        crossflag = 5;  //左斜十字中
    }
    else if(!left_ring && !right_ring && !singleflag
            && rightup_point_flag
            && longest_white_col[1] < 20
            && ((lost_leftline > 60 && lost_rightline > 60) || (lost_leftline + lost_rightline > 110)))
    {
        crossflag = 6;  //右斜十字中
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
    uint8_t Straight_Line_L = 0, Straight_Line_R = 0;
    float dt = 0;

    if(singleflag != 0 && singleflag != 5)
    {
        left_ring = 0;
        right_ring = 0;                         //互斥圆环
    }
////
//    ips200_show_uint(170,120,left_ring,1);
//    ips200_show_uint(170,136,right_ring,1);
//
//    ips200_show_uint(180,120,ring_left_point,3);
//    ips200_show_uint(180,136,ring_right_point,3);
//    ips200_show_uint(210,120,decide_straight_line(MT9V03X_H - lost_leftline, longest_white_col[1], 0, NULL),1);
//    ips200_show_uint(210,136,decide_straight_line(MT9V03X_H - lost_rightline, longest_white_col[1],  1, NULL),1);
//    ips200_show_uint(230,120,lost_leftline, 3);
//    ips200_show_uint(230,136,lost_rightline, 3);
//    ips200_show_float(280,120,Now_Yaw,2,1);

    switch(left_ring)
        {
            case 0 :
                if(!crossflag && !right_ring && !blockflag && !singleflag
                    && leftdown_point_flag &&!rightdown_point_flag
                    && lost_leftline > 20 && lost_leftline < 80                //圆环侧丢线较多，不统计另一侧是因为弯接圆环可能靠近出口导致另一侧丢线数量更多
                    && longest_white_col[1] <= 8)
                {
                    Straight_Line_L = decide_straight_line(MT9V03X_H - lost_leftline, longest_white_col[1], 0, NULL);
                    Straight_Line_R = decide_straight_line(MT9V03X_H - lost_rightline, longest_white_col[1],  1, NULL);

                    if(Straight_Line_L == 0 && Straight_Line_R == 1
                        && leftside[left_turn_down[0] - 2] == 0
                        && leftside[left_turn_down[0] - 5] == 0)                //拐点上面几个点肯定丢线
                        left_ring += 1;                                         //左边不是直线，右边是直线

                }
                break;
            case 1:
                if(ring_left_point > 50 && ring_left_point < 70
                        && !leftdown_point_flag)                                   //到达入口
                {
                    Now_Yaw = 0;
                    system_start();                 //为下个状态开始计时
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

                if((Now_Yaw > 100 && rightdown_point_flag) || Now_Yaw > 220)
                {
                    system_getval();                //停止计时
                    Now_Yaw = 0;                    //积分清零
                    system_start();                 //开始计时
                    left_ring += 1;                 //转了180度并且右下出现拐点
                }
                break;
            case 4:
                dt = system_getval_ms();            //再次进入的时间
                Now_Yaw += icm_data.gyro_z * dt * 0.057;    //偏航角积分获得
                system_start();

                if((Now_Yaw > 60 && decide_straight_line(MT9V03X_H - lost_rightline, longest_white_col[1], 1, NULL))
                 || Now_Yaw > 80)
                {
                    system_getval();                //停止计时
                    Now_Yaw = 0;                    //积分清零
                    left_ring += 1;
                }
                break;
            case 5:
                if( leftup_point_flag == 0
                        &&decide_straight_line(MT9V03X_H - lost_leftline, longest_white_col[1], 0, NULL)
                        &&decide_straight_line(MT9V03X_H - lost_rightline, longest_white_col[1], 1, NULL)
                )         //抽样几行不丢线
                {
//                    Target = Target_Origin;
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
                        && lost_rightline > 20 && lost_rightline < 80               //圆环侧丢线较多，不统计另一侧是因为弯接圆环可能靠近出口导致另一侧丢线数量更多
                        && longest_white_col[1] <= 8)

                    {
                        Straight_Line_L = decide_straight_line(MT9V03X_H - lost_leftline, longest_white_col[1], 0, NULL);
                        Straight_Line_R = decide_straight_line(MT9V03X_H - lost_rightline, longest_white_col[1], 1, NULL);

                        if(Straight_Line_R == 0 && Straight_Line_L == 1
                            && rightside[right_turn_down[0] - 2] == MT9V03X_W - 1
                            && rightside[right_turn_down[0] - 5] == MT9V03X_W  - 1)     //拐点上面几个点肯定丢线
                            right_ring += 1;                                         //外侧是直线
                    }
                    break;
                case 1:
                    if(ring_right_point > 50 && ring_right_point < 70
                            && !rightdown_point_flag)                                   //到达入口
                    {
                        Now_Yaw = 0;
                        system_start();                 //为下个状态开始计时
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
                    if((Now_Yaw > 100 && leftdown_point_flag) || Now_Yaw > 220)
                    {
                        system_getval();                //停止计时
                        Now_Yaw = 0;                    //积分清零
                        system_start();                 //开始计时
                        right_ring += 1;                 //转了180度并且左下出现拐点
                    }
                    break;
                case 4:
                    dt = system_getval_ms();            //再次进入的时间
                    Now_Yaw -= icm_data.gyro_z * dt * 0.057;    //偏航角积分获得
                    system_start();

                    if((Now_Yaw > 60 && decide_straight_line(MT9V03X_H - lost_leftline, longest_white_col[1], 0, NULL))
                     || Now_Yaw > 80)
                    {
                        system_getval();                //停止计时
                        Now_Yaw = 0;                    //积分清零
                        right_ring += 1;
                    }
                    break;
                case 5:
                    if( rightup_point_flag == 0
                            &&decide_straight_line(MT9V03X_H - lost_leftline, longest_white_col[1], 0, NULL)
                            &&decide_straight_line(MT9V03X_H - lost_rightline, longest_white_col[1], 1, NULL)
                    )         //抽样几行不丢线
                    {
                        right_ring = 0;
                    }
                    break;
                default:
                    right_ring = 0;
                    break;
            }
}

void Barrier_Recognize()
{
    Barrier_Flag = 0;
    if(!left_ring && !right_ring && !singleflag && !blockflag && !crossflag)
    {
        for(uint8_t i = MT9V03X_H * 2 / 3; i > longest_white_col[1]; i --)
        {
            if((rightside[i] - leftside[i]) < 0.85 * Standard_Width[i] &&
                    (rightside[i - 3] - leftside[i - 3]) < 0.85 * Standard_Width[i - 3] &&
                    (rightside[i - 5] - leftside[i - 5]) < 0.85 * Standard_Width[i - 5] &&
                    leftside[i] != 0 && rightside[i] != MT9V03X_W - 1 &&
                    leftside[i - 3] != 0 && rightside[i - 5] != MT9V03X_W - 1 &&
                    leftside[i - 5] != 0 && rightside[i - 5] != MT9V03X_W - 1 &&
                    lost_leftline + lost_rightline < 30 &&
                    longest_white_col[1] < 6)
            {
                Barrier_Flag = 1;
                break;
            }
        }
    }
//    ips200_show_uint(170, 152, Barrier_Flag, 1);
}

//-------------------------------------------------------------------------------------------------------------------
//  函数功能：单边桥判断
//  参数：无
//  返回值：无
//------------------------
void single_bridge_recognize()
{
    static float Target_Origin = 0, KdG_Origin = 0, Kp1_Origin = 0, Kp0_Origin = 0;
    static uint16_t Cnt = 0;
    uint8_t Count = 0,Count_Sin = 0;                      //不满足赛宽的点数量
    static float Speed = 0;      //总速度


    if((left_ring != 0 && left_ring != 5) || (right_ring != 0 && right_ring != 5))
        singleflag = 0;                                 //互斥单边桥
//    ips200_show_float(170,120, GetCurve(MT9V03X_W - 1, longest_white_col[1], 0),2,2);
//    ips200_show_float(170,136, GetCurve(MT9V03X_H - 1, longest_white_col[1], 1),2,2);
//    ips200_show_float(170,152, longest_white_col[1],2,2);
//    ips200_show_uint(170, 152, singleflag, 2);
//    ips200_show_uint(180,120,lost_leftline,3);
//    ips200_show_uint(180,136,lost_rightline,3);
//    ips200_show_uint(250,120,decide_straight_line(MT9V03X_H - lost_leftline, longest_white_col[1], 0 , NULL), 1);
//    ips200_show_uint(250,136,decide_straight_line(MT9V03X_H - lost_rightline, longest_white_col[1], 1 , NULL), 1);

//    if(Start_Flag == 2) Cnt += 1;
//    if(Cnt > 150 && Target != 0)
//    {
//        Target = -240;
//        singleflag = 1;
//        s_Kp0 = 0.8;
//        s_Kp1 = 30;
////        s_KdG = 0.2;
//        singleflag = 2;
//        Cnt = 0;
//    }
//    Get_Average_Speed(&Speed, 5);
//    if(Speed <= 20 * 100 && Target == -240)
//    {
//        singleflag = 3;
//        s_Kp3 = 7.2;
//        s_Kp0 = 0.5;
//        s_Kp1 = 60;
//        Target = 0;
//    }
    switch(singleflag)
    {
        case 0:
            if(!blockflag && !zebra_flag && !crossflag && Start_Flag == 2)
            {
                for(uint8_t i = MT9V03X_H / 4; i > longest_white_col[1] && i > 6; i --)
                {
                    if(leftside[i] != 0 && rightside[i] != MT9V03X_W - 1
                            && leftside[i - 1] != 0 && rightside[i - 1] != MT9V03X_W - 1
                            && leftside[i - 3] != 0 && rightside[i - 3] != MT9V03X_W - 1
                            && leftside[i - 5] != 0 && rightside[i - 5] != MT9V03X_W - 1

                            && rightside[i] - leftside[i] < 0.8 * Standard_Width[i]
//                            && rightside[i] - leftside[i] > 0.3 * Standard_Width[i]

                            && rightside[i + 1] - leftside[i + 1] > 0.8 * Standard_Width[i + 1]
                            && rightside[i + 3] - leftside[i + 3] > 0.8 * Standard_Width[i + 3]
                            && rightside[i + 5] - leftside[i + 5] > 0.8 * Standard_Width[i + 5]

                            && rightside[i - 1] - leftside[i - 1] < 0.8 * Standard_Width[i - 1]
                            && rightside[i - 3] - leftside[i - 3] < 0.8 * Standard_Width[i - 3]
                            && rightside[i - 5] - leftside[i - 5] < 0.8 * Standard_Width[i - 5]

//                            && abs((rightside[i] - leftside[i]) -  (rightside[i -3] - leftside[i - 3])) < 5 * Basic_gap

                            && ((abs(leftside[i - 1] - 2 * leftside[i] + leftside[i + 1]) >= 5 && abs(rightside[i - 1] - 2 * rightside[i] + rightside[i + 1]) <= 2)
                             || (abs(leftside[i - 1] - 2 * leftside[i] + leftside[i + 1]) <= 2 && abs(rightside[i - 1] - 2 * rightside[i] + rightside[i + 1]) >= 5))
                            && lost_leftline + lost_rightline < 30
                            && longest_white_col[1] > Single_Dis)                //寻找突变点
                    {
                        left_ring = 0;
                        right_ring = 0;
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
            KdG_Origin = s_KdG;                     //陀螺仪阻尼
            Kp0_Origin = s_Kp0;
            Kp1_Origin = s_Kp1;
            s_KdG = 0.2;
            s_Kp0 = 0.8;
            s_Kp1 = 30;
            Target = -240;                          //直接刹停下来
            system_start();
            singleflag += 1;
            break;
        case 2:
            Cnt += system_getval_ms();
            system_start();
            Get_Average_Speed(&Speed, 5);            //获取当前速度
            if((Cnt > 200 && Speed < 140 * 20) || Cnt > 600 )
            {
                system_getval();                    //停止计时
                system_start();
                s_Kp0 = Kp0_Origin;
                s_Kp1 = Kp1_Origin;
                Target = single_Velocity;
                singleflag += 1;
                Cnt = 0;
                break;
            }
            break;
        case 3:
            Cnt += system_getval_ms();
            system_start();
            if(fabs(eulerAngle.roll) > 5 || Cnt > 500)
            {
                system_getval();
                Cnt = 0;
                singleflag += 1;
            }
            break;
        case 4:
            if(//longest_white_col[1] < 10 //&& decide_straight_line(100, 0, NULL) && decide_straight_line(100, 1, NULL)
                    fabs(eulerAngle.roll) < 5)
            {
                for(uint8_t i = MT9V03X_H - 5; i > longest_white_col[1]; i -= 5)
                {
                    Count ++;
                    if((rightside[i] - leftside[i]) < 0.7 * Standard_Width[i])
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
            Target = Target_Origin;
            Cnt += system_getval_ms();
            system_start();
            if(Cnt > 360)
            {
                s_KdG = KdG_Origin;
                singleflag = 0;
                system_getval();
                Cnt = 0;
            }
            break;
        default:
            break;
    }
//    ips200_show_uint(270,120,X, 3);
//    ips200_show_uint(270,136,Y, 3);

}
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：横断判断
//  参数：无
//  返回值：无
//------------------------
void block_recognize()
{
    uint8_t Start = 0, End = 0, Cmp_Row = longest_white_col[1] + 10 , n = 0;
    float K_Up = 0, K_Down = 0 ,R2 = 0;
    uint16_t x[38], y[38];
    static uint8_t Jump_Times = 0;
    static float Speed_Jump = 0;

    switch(blockflag)
    {
        case 0:
            Get_Average_Speed(&Speed_Jump, 5);
            Jump_Dis = 105 - Block_Gain * Speed_Jump / 100;              //跳跃增益默认为2，越大跳的越早

            Jump_Dis > MT9V03X_H / 2 ? MT9V03X_H / 2 : Jump_Dis;
            Jump_Dis < 5 ? 5 : Jump_Dis;

            if(longest_white_col[1] > Jump_Dis && Jump_Times < Max_Jump_Times && Start_Flag == 2    //最长白列满足起跳距离
                    && leftside[Cmp_Row] != 0 && rightside[Cmp_Row] != MT9V03X_W - 1                //比较行左右不丢线
                    && rightside[Cmp_Row] - leftside[Cmp_Row] < 1.2 * Standard_Width[Cmp_Row]
                    && rightside[Cmp_Row + 10] - leftside[Cmp_Row + 10] < 1.2 * Standard_Width[Cmp_Row + 10]       //赛道宽度不是特别大
                    && rightside[Cmp_Row] - leftside[Cmp_Row] > 0.8 * Standard_Width[Cmp_Row]
                    && rightside[Cmp_Row + 10] - leftside[Cmp_Row + 10] > 0.8 * Standard_Width[Cmp_Row + 10]        //赛道宽度不是特别小
                    && !crossflag && !singleflag)
            {
                Block_Range_Seek(&Start, &End);
                for(uint8_t i = Start; i <= End; i++)
                {
                    if(every_longest_white_col[i] != 0)
                    {
                        y[n] = every_longest_white_col[i];
                        x[n] = i * 5;
                        n++;
                    }
                }
                Linear_Regression(y, x, n, &K_Up, &K_Down, &R2);

                if(fabs(K_Up) < 0.1 && fabs(K_Down) < 0.1 && End - Start > 10)
                    blockflag += 1;
            }
            break;
        case 1:
            if(Jump_Flag)
            {
                Jump_Times += 1;
                blockflag += 1;   //已经起跳
            }
            break;
        case 2:
            if(!Jump_Flag) blockflag = 0;    //跳跃结束
            break;
        default:
            break;


    }

//    ips200_show_uint(132, 136, blockflag, 1);
////
//    ips200_show_float(132, 152, K_Up, 4, 2);
//    ips200_show_float(132, 170, K_Down, 4, 2);
//    ips200_show_float(132, 190, K_Up - K_Down, 4, 2);       //满足置信区间的K范围
//
//    ips200_show_uint(200, 152, Start, 3);
//    ips200_show_uint(200, 170, End, 3);
//    ips200_show_uint(200, 190, End - Start, 3);
//
//    ips200_draw_line(132 + Start * 5, 0, 132 + Start * 5, 120, RGB565_YELLOW);
//    ips200_draw_line(132 + End * 5, 0, 132 + End * 5, 120, RGB565_PINK);
}

void zebra_line_recognize(const uint8_t Row_Start, const uint8_t Row_End)
{
    uint16_t Zebra_Num = 0;
    static uint8_t Round = 0,Status_Flag = 0;
    static uint16_t Time = 0;
//    ips200_show_uint(132, 152, Status_Flag, 1);
//    ips200_show_uint(170, 180, zebra_flag, 1);
    switch(Status_Flag)
    {
        case 0:
            if (longest_white_col[1] < 10 && Bias < 10 && !singleflag)           //最长白列小，误差小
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
