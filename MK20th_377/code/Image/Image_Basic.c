#include "Image_Basic.h"

boolean Image_Flag = 0;

int16_t Bias = 0;
float Bias_Up=0,Bias_Down=0,Exposure=0,Special_Up = 0,Special_Down = 0;
float Exp_Time = 50 ;
float Basic_gap;

uint8_t Standard_Width[MT9V03X_H] = {0};                                    //标准赛道宽度

uint8_t reference_point;                                                     //白色像素平均参考值
uint8_t every_longest_white_col[38];                                         //最长白列
uint8_t every_longest_white_col_flag[38];
uint8_t longest_white_col[2];                                                //最长白列数组  0位置  1哪一行
uint8_t white_max_point = 0;                                                 //白色像素最大值
uint8_t white_min_point = 0;                                                 //白色像素最小值

uint8_t L_first_point;                                                       //左搜线起始点
uint8_t R_first_point;                                                       //右搜线起始点
uint16_t leftside[SEARCH_IMAGE_H];                                            //左右边界数组
uint16_t rightside[SEARCH_IMAGE_H];
uint16_t centerline[SEARCH_IMAGE_H];                                          //中线数组
uint8_t lost_leftline;//左边界丢失数
uint8_t lost_rightline;//右边界丢失数

uint8_t search_count;                                                        //搜线次数标志位
int16 Offset = 0;
int16 last_offset = 0;
int16 Sight_point;                                                         //预瞄点
float offset_point_coefficient = 0.85;

uint8_t right_turn_down[2];                                                  //存放四个拐点坐标，[0]存放纵坐标y，[1]存放横坐标x
uint8_t left_turn_down[2];
uint8_t left_turn_up[2];
uint8_t right_turn_up[2];

uint8_t rightdown_point_flag;//四个拐点检测，1检测到，0未检测到
uint8_t leftdown_point_flag;
uint8_t rightup_point_flag;
uint8_t leftup_point_flag;

uint8_t ring_left_point = 0;
uint8_t ring_right_point = 0;

void CBH_Threshold_Search()
{
    int16_t temp1 = 0,temp2 = 0;
    int16_t temp3[MT9V03X_W] = {0};
    int16_t Max_Th = 0, Max_X = 0;

    for(uint8_t i = 30; i < MT9V03X_H - 30; i += 30)
    {
        for(uint8_t j = MT9V03X_W - CONTRASTOFFSET - 1; j > STOPROW; j -= 1)
        {
            temp1 = mt9v03x_image[i][j];
            temp2 = mt9v03x_image[i][j - CONTRASTOFFSET];
            temp3[j] = abs(((temp1 - temp2) << 8) / (temp1 + temp2));//起始点搜索细致不采取优化

            if(temp3[j] > Max_Th)
            {
                Max_Th =temp3[j];          //记录最大阈值
                Max_X = j;                 //记录最大差比和坐标
            }
        }
        ips200_show_uint(132, 136 + ((i - 30) / 30) * 16 , temp3[Max_X - 6] , 3);
        ips200_show_uint(162, 136 + ((i - 30) / 30) * 16, temp3[Max_X]     , 3);
        ips200_show_uint(192, 136 + ((i - 30) / 30) * 16, temp3[Max_X + 6] , 3);
        ips200_draw_line(Max_X + 132, 0, Max_X + 132, MT9V03X_H - 1, RGB565_PINK);
    }
}

void find_ring_points(uint8_t Dir)
{
    ring_left_point = 0;
    ring_right_point = 0;

    if(!Dir)
    {
        for(uint8_t i = leftdown_point_flag ? left_turn_down[0] - 10 : MT9V03X_H - 10
            ; i > longest_white_col[1] && i > 20; i -= 1)
        {
            if(abs(leftside[i] - leftside[i - 1]) < 5 && abs(leftside[i] - leftside[i + 1]) < 5
                    && leftside[i - 1] != 0 && leftside[i + 1] != 0
                    && leftside[i - 2] != 0 && leftside[i + 2] != 0
                    && leftside[i - 3] != 0 && leftside[i + 3] != 0
                    && leftside[i - 4] != 0 && leftside[i + 4] != 0)
                ring_left_point = (leftside[i] >= leftside[ring_left_point] || ring_left_point == 0) ? i : ring_left_point;
        }
    }
    else
    {
        for(uint8_t i = rightdown_point_flag ? right_turn_down[0] - 10 : MT9V03X_H - 10
            ; i > longest_white_col[1] && i > 20; i -= 1)
        {
            if(abs(rightside[i] - rightside[i - 1]) < 5 && abs(rightside[i] - rightside[i + 1]) < 5
                    && rightside[i - 1] != MT9V03X_W - 1 && rightside[i + 1] != MT9V03X_W - 1
                    && rightside[i - 2] != MT9V03X_W - 1 && rightside[i + 2] != MT9V03X_W - 1
                    && rightside[i - 3] != MT9V03X_W - 1 && rightside[i + 3] != MT9V03X_W - 1
                    && rightside[i - 4] != MT9V03X_W - 1 && rightside[i + 4] != MT9V03X_W - 1)
                ring_right_point = (rightside[i] <= rightside[ring_right_point] || ring_right_point == 0) ? i : ring_right_point;
        }
    }
    // Draw
//     ips200_draw_line(132, ring_left_point, 239, ring_left_point, RGB565_GREEN);
//     ips200_draw_line(132, ring_right_point, 239, ring_right_point, RGB565_BLUE);
}

void Cal_width(void)
{
    float Height = LY > RY ? LY : RY;
    float max_width = -1.72 * eulerAngle.pitch  + 130.45 - 0.31 * Height;
    float min_width = -2.44 * eulerAngle.pitch + 55.27 - 0.13 * Height;

    Basic_gap = (max_width - min_width) / 60.0;
    for(uint8_t i = 0; i < MT9V03X_H; i++)
    {
        Standard_Width[i] = min_width + Basic_gap * (i - 20);
        Standard_Width[i] = Standard_Width[i] > 187 ? 187 : Standard_Width[i];
    }
//          ips200_show_int(200,120,rightside[MT9V03X_H - 40] - leftside[MT9V03X_H - 40],3);
//          ips200_show_int(240,120,rightside[20] - leftside[20],3);
}


void get_white_reference_value(void)
{
    uint16 temp= 0;
    uint32 temp1= 0;
    reference_point  = 0;
    temp = REFRENCEROW * 127;                      //计算统计点总数量
    for(int i = SEARCH_IMAGE_H - 1; i > SEARCH_IMAGE_H - REFRENCEROW; i --) 
    {
        for(int j = 30; j < MT9V03X_W - 30; j ++)
        {
            temp1 += mt9v03x_image[i][j];
        }
    }
    reference_point = (uint8_t)(temp1 / temp);
    white_max_point = (uint8_t)func_limit_ab((int32)reference_point * WHITEMAXVALUE / 10, BLACKPOINT, 255);
    white_min_point = (uint8_t)func_limit_ab((int32)reference_point * WHITEMINVALUE / 10, BLACKPOINT, 255);
//    ips200_show_int(180, 180, motor.desire, 5);
}

uint8_t findExtremeValue(uint8_t arr[], uint8_t Start, uint8_t End, uint8_t mode)
{
    uint8_t extremeValue = arr[Start];
    uint8_t x = Start;
    // 初始化极端值，对于最大值模式，我们使用数组的第一个元素；
    // 对于最小值模式，我们也使用数组的第一个元素。
    // 这种方法假设数组至少有一个元素。

    for (uint8_t i = Start; i < End; i++)
    {
        if (mode)
        {
            // 找最大值
            if (arr[i] > extremeValue)
            {
                extremeValue = arr[i];
                x = i;
            }
        }
        else
        {
            // 找最小值
            if (arr[i] < extremeValue)
            {
                extremeValue = arr[i];
                x = i;
            }
        }
    }

    return x;
}

//120*188图像大小
//每隔10个像素选取一列寻找最长白列，共是19列
//0  5  10  15  20  25  30  35  40  45  50  55  60  65  70  75  80  85  90  95  100  105  110  115  120  125  130  135  140  145  150  155  160  165  170  175 180  185
void find_longest_white_col(void)
{
    int16 temp1 = 0, temp2 = 0, temp3 = 0;

    // 初始化数组
    for (uint8_t i = 0; i < 38; i++)
    {
        every_longest_white_col[i] = SEARCH_IMAGE_H - 1;
        every_longest_white_col_flag[i] = 0;
    }

    // 遍历每一列
    for (uint8_t i = 0; i < 38; i++)
    {
        if (every_longest_white_col_flag[i] == 1) continue; // 如果已经处理过，则跳过

        // 从底部向上遍历
        for (uint8_t j = SEARCH_IMAGE_H - 1; j >= STOPROW; j--)
        {
            temp1 = mt9v03x_image[j][i * 5]; //被比较点像素值
            temp2 = mt9v03x_image[j - CONTRASTOFFSET][i * 5]; // 比较点像素值

            //如果比较点位像素值大于白色最大值，直接进行下一循环
            if (temp2 > white_max_point)
            {
                continue;
            }

            //如果比较点位像素值小于白色最小值，直接赋值后跳出这一级循环
            if (temp2 < white_min_point)
            {
                if(j == SEARCH_IMAGE_H - 1)
                {
                    every_longest_white_col[i] = (uint8_t)j;
                    every_longest_white_col_flag[i] = 1;
                    break;
                }
                every_longest_white_col[i] = (uint8_t)(j - STOPROW + 1);
                every_longest_white_col_flag[i] = 1;
                break;
            }

            // 计算对比度
            temp3 = ((temp1 - temp2) << 8) / (temp1 + temp2);

            // 如果对比度超过阈值或到达停止行，则记录并退出循环
            if (temp3 > CBH_Threshold || j == STOPROW)
            {
                if(j == SEARCH_IMAGE_H - 1)
                {
                    every_longest_white_col[i] = (uint8_t)j;
                    every_longest_white_col_flag[i] = 1;
                    break;
                }
                every_longest_white_col[i] = (uint8_t)(j - STOPROW + 1);
                every_longest_white_col_flag[i] = 1;
                break;
            }
        }
    }

    // 找到最长白色区域的列（这里假设是找最小值，即最上面的行）
    if(left_ring == 2 || left_ring == 4)
    {
        longest_white_col[0] = findExtremeValue(every_longest_white_col, 0, 18, 0); //左圆环入环找左边最长
        longest_white_col[1] = every_longest_white_col[longest_white_col[0]];
        longest_white_col[0] *= 5;
    }
    else if(right_ring == 2 || right_ring == 4)
    {
        longest_white_col[0] = findExtremeValue(every_longest_white_col, 19, 38, 0); //左圆环入环找右边最长
        longest_white_col[1] = every_longest_white_col[longest_white_col[0]];
        longest_white_col[0] *= 5;
    }
    else
    {
        longest_white_col[0] = findExtremeValue(every_longest_white_col, 0, 38, 0); // 正常情况找到最长白列的值Y轴
        longest_white_col[1] = every_longest_white_col[longest_white_col[0]];
        longest_white_col[0] *= 5;
    }
}


void find_first_point(void)
{
    int16 temp1 = 0, temp2 = 0, temp3 = 0;                //存放比较点和被比较点像素值
    L_first_point = 0;
    R_first_point = SEARCH_IMAGE_W - 1;

    for(uint8_t i = longest_white_col[0]; i >= CONTRASTOFFSET; i --)
    {
        temp1 = mt9v03x_image[SEARCH_IMAGE_H - 1][i];
        temp2 = mt9v03x_image[SEARCH_IMAGE_H - 1][i - CONTRASTOFFSET];
        temp3 = ((temp1 - temp2) << 8) / (temp1 + temp2);//起始点搜索细致不采取优化

        if (temp3 > CBH_Threshold || i == STOPROW)
        {
            L_first_point = i - CONTRASTOFFSET;
            break;
        }

    }
    for(uint8_t j = longest_white_col[0]; j <= SEARCH_IMAGE_W - 1 - CONTRASTOFFSET; j ++)
    {
        temp1 = mt9v03x_image[SEARCH_IMAGE_H - 1][j];
        temp2 = mt9v03x_image[SEARCH_IMAGE_H - 1][j + CONTRASTOFFSET];
        temp3 = ((temp1 - temp2) << 8) / (temp1 + temp2);//起始点搜索细致不采取优化

        if (temp3 > CBH_Threshold || j == SEARCH_IMAGE_W - 1 - STOPROW)
        {
            R_first_point = j + CONTRASTOFFSET;
            break;
        }
    }
    leftside[SEARCH_IMAGE_H - 1] = L_first_point;
    rightside[SEARCH_IMAGE_H - 1] = R_first_point;

}

//-------------------------------------------------------------------------------------------------------------------
//  函数功能：边界限制
//  参数：void
//  返回值：无
//------------------------
void Boundary_Limit()
{
    for(int i = SEARCH_IMAGE_H - 1; i > 0; i --)
    {
        leftside[i] = leftside[i] > 0 ? leftside[i] : 0;
        leftside[i] = leftside[i] > 255 ? 0 : leftside[i];              //防止unsigned类型相减出现负数

        rightside[i] = rightside[i] < MT9V03X_W ? rightside[i] : MT9V03X_W-1;

        if(leftside[i] > rightside[i])
        {
            leftside[i] = 0;
            rightside[i] = MT9V03X_W - 1;                                               //防止左边界大于右边界
        }

        Image_Flag = 1;
    }
}

void search_boundary(void)
{
    int16 temp1 = 0,temp2 = 0, temp3 = 0;               //存放比较点和被比较点像素值以及两点差比和值
    uint8_t stop_raw =  longest_white_col[1];//停止行
    uint8_t start_raw =  SEARCH_IMAGE_H - 1;//从第最底行开始
    uint8_t L_start =  L_first_point;//开始列
    uint8_t R_start =  R_first_point;//开始列
    uint8_t L_stop =  STOPROW;//停止行
    uint8_t R_stop =  SEARCH_IMAGE_W - STOPROW - 1;//停止行
    uint8_t search_flag;

    for(uint8_t i = 119; i > 0; i --)//数据清零
    {
        leftside[i] = 0;
        rightside[i] = MT9V03X_W - 1;
    }

    for(uint8_t i = start_raw; i > stop_raw; i --)
    {
        search_flag = 2;
        do
        {
            L_start = leftside[i] + SEARCHRANGE;          //从上一行边线开始搜线
            if(search_flag == 1)
            {
                L_start = longest_white_col[0];          //未搜到线从最长白列开始
            }
             search_flag --;
             for(uint8_t j = L_start; j >= L_stop; j --)
             {
                 temp1 = mt9v03x_image[i][j];
                 temp2 = mt9v03x_image[i][j - CONTRASTOFFSET];

                 //如果比较点位像素值大于白色最大值，直接进行下一循环
                 if (temp2 > white_max_point)
                 {
                     continue;
                 }

                 //如果比较点位像素值小于白色最小值，直接赋值后跳出这一级循环
                 if (temp2 < white_min_point)
                 {
                     leftside[i] = j - CONTRASTOFFSET;
                     break;
                 }
                 //差比和
                 temp3 = ((temp1 - temp2) << 8) / (temp1 + temp2);

                 // 如果对比度超过阈值或到达停止行，则记录并退出循环
                 if (temp3 > CBH_Threshold || j == L_stop)
                 {
                     leftside[i] = j - CONTRASTOFFSET;//
                     if(leftside[i] != L_stop)
                     {                   //如果未丢线，则不进行第二次搜线
                         break;
                     }
                 }
             }
        } while (search_flag);

    }

    for(uint8_t i = start_raw; i > stop_raw; i --)
    {
        search_flag = 2;
        do {
            R_start = rightside[i] - SEARCHRANGE;
            if(search_flag == 1)
            {
                R_start = longest_white_col[0];
             }
             search_flag --;
             for(uint8_t j = R_start; j <= R_stop + STOPROW; j ++)
             {
                 temp1 = mt9v03x_image[i][j];
                 temp2 = mt9v03x_image[i][j + CONTRASTOFFSET];

                 //如果比较点位像素值大于白色最大值，直接进行下一循环
                 if (temp2 > white_max_point)
                 {
                     continue;
                 }

                 //如果比较点位像素值小于白色最小值，直接赋值后跳出这一级循环
                 if (temp2 < white_min_point)
                 {
                     rightside[i] = j + CONTRASTOFFSET;
                     break;
                 }
                 //差比和
                 temp3 = ((temp1 - temp2) << 8) / (temp1 + temp2);

                 // 如果对比度超过阈值或到达停止行，则记录并退出循环
                 if (temp3 > CBH_Threshold || j == R_stop)
                 {
                     rightside[i] = j + CONTRASTOFFSET;//
                     if(rightside[i] != R_stop)
                     {                   //如果未丢线，则不进行第二次搜线
                         break;
                     }
                 }
             }
        } while (search_flag);
    }
}

void Width_Identify()
{
    uint8_t shortest_white = 0, longest_white = longest_white_col[1] + 5, i = 0;          //从最长白列往下搜索
    uint8_t Min = 0,Max = 0;
    double K = 0;
    for(i = longest_white ; i < MT9V03X_H - 1; i ++)
    {
        if(leftside[i] == 0 || rightside[i] == MT9V03X_W - 1)break;     //搜索到左右有一边丢线则停止
    }
    shortest_white = i - 1 == longest_white - 1 ? MT9V03X_H : i - 1;                                         //获取最靠下的不丢线

    Min = rightside[longest_white] - leftside[longest_white];
    Max = rightside[shortest_white] - leftside[shortest_white];

    K = (Max - Min) / ((shortest_white - longest_white + 1) * 1.0);
    if(fabs((int8_t)(eulerAngle.pitch * 10) % 10) < 1 && fabs(eulerAngle.pitch) < 40)
    {
        ips200_show_uint(170, 120, Min, 3);                     //最上宽度
        ips200_show_uint(170, 136, Max, 3);                    //最下宽度
        ips200_show_uint(200, 120, longest_white, 3);
        ips200_show_uint(200, 136, shortest_white, 3);                                                          //最上最下y轴

        ips200_show_uint(230, 120, Max - Min, 3);
        ips200_show_uint(230, 136, shortest_white - longest_white, 3);                                   //长宽差

        ips200_show_float(230, 152, K, 2, 6);
        ips200_show_float(170, 152, eulerAngle.pitch, 3, 2);                                                    //当前俯仰角
    }

}

//点集三角滤波
void blur_points(uint16_t pts_in[], int num, uint16_t pts_out[])
{
#define Blue_Size (9)
    zf_assert(Blue_Size&1);
    int half=Blue_Size>>1;
    for (int i = 0; i < num; i++)
    {
        float temp = 0;
        for (int j = -half; j <= half; j++)
        {
            temp += (float)pts_in[func_limit_ab(MT9V03X_H - i - 1 + j,MT9V03X_H - num - 1, MT9V03X_H - 1)] * (half + 1 - abs(j));
        }
        pts_out[MT9V03X_H - i - 1] = (uint16_t)func_limit_ab((temp / ((half + 1) * (half + 1))),0,MT9V03X_W - 1);
    }
#undef Blue_Size
}

void CenterLine_Calculate()
{
//    uint16_t Temp[MT9V03X_H];

    Boundary_Limit();
    for(uint8_t i = MT9V03X_H - 1; i > longest_white_col[1]; i --)
    {
        centerline[i] = (leftside[i] + rightside[i]) / 2;
        if(abs(centerline[i] - centerline[i + 1]) > 4 && i < MT9V03X_H - 1)
        {
            centerline[i] = centerline[i] * 0.2 + centerline[i + 1] * 0.8;
        }
    }
//    blur_points(Temp, MT9V03X_H - 1 - longest_white_col[1], centerline);

    for(uint8_t i = longest_white_col[1] - 1; i > 0; i --)
    {
        centerline[i] = mid_line;
    }
}

void Bias_Stable(uint8_t* Bias_Up)
{
    int8_t Pitch = (int8_t)eulerAngle.pitch;      //获取俯仰角整数
    int8_t Temp_Up = *Bias_Up;

    Temp_Up += Pitch > -50 && Pitch <50 ? 1.1 *Pitch : 0;

    Temp_Up = Temp_Up < longest_white_col[1] ? longest_white_col[1] : Temp_Up;
    Temp_Up = Temp_Up > MT9V03X_H - 20 ? MT9V03X_H - 20 : Temp_Up;

    *Bias_Up = Temp_Up;

//    ips200_draw_line(132, *Bias_Up, 319, *Bias_Up, RGB565_PURPLE);
//    ips200_draw_line(132, *Bias_Down, 319, *Bias_Down, RGB565_YELLOW);
}

void offset_process(void)
{
    int16_t i;
    int16 Temp = 0;
    static int16_t Offset_Last = 0;
    float offset_sum = 0;
    float weight_sum = 0;

    int16_t offset_si;        //计算偏差值的起始行i值
    int16_t offset_ei;        //计算偏差值的终止行i值，注意i从大到小为从下到上

    offset_si = Bias_Down;
    offset_ei = longest_white_col[1] < offset_si ? longest_white_col[1] : offset_si - 1 ;       //最长白列的最上面的点,保证终止行大于

    offset_point_coefficient = offset_point_coefficient > 1 ? 1 : offset_point_coefficient;

    Sight_point=offset_si - (offset_si - longest_white_col[1]) * offset_point_coefficient;      //计算当前预瞄点
                                                                                                //维持预瞄点稳定

//    ips200_draw_line(132, Sight_point, 319, Sight_point, RGB565_PINK);

    for(i = offset_si; i > offset_ei; i -= 1)
    {
        offset_sum += (float)(centerline[i] - mid_line) * (1 - abs(i - Sight_point)/(offset_si + 1 - Sight_point));
        weight_sum += 1;
    }

    Temp = (int16)(offset_sum/weight_sum);

    Offset = Temp * 0.8 + Offset_Last * 0.2;
    Offset_Last = Offset;                                               //误差一阶互补滤波
}

void Special_Bias()
{
    static int16_t Bias_Last = 0;
    if(left_ring)
    {
        Bias = Bias * 0.8 + Bias_Last * 0.2;
        if(left_ring == 2 || left_ring == 3 || left_ring == 4)
        {
            Bias = Bias < 0 ? Bias : 0;
        }
    }
    else if(right_ring)
    {
        Bias = Bias * 0.8 + Bias_Last * 0.2;
        if(right_ring == 2 || right_ring == 3 || right_ring == 4)
        {
            Bias = Bias > 0 ? Bias : 0;
        }
    }                                                 //嘻嘻，想不到我的特殊圆环吧

    if(blockflag && Jump_Flag != 4) Bias = 0;

//    if(singleflag == 1 ||singleflag == 2 || singleflag == 3) Bias = 0;
    Bias_Last = Bias;
}

void Circle_Bias(uint8_t Dir)
{
    uint8_t Special_Dis = Special_Down - Special_Up;
    uint8_t i = 0;

    for(i = Special_Up; i < MT9V03X_H - 1; i ++)
    {
        if((centerline[i] - MT9V03X_W / 2) < -15
            && (centerline[i + Special_Dis] - MT9V03X_W / 2) < -15
            && !Dir)break;
        else if((centerline[i] - MT9V03X_W / 2) > 15
                && (centerline[i + Special_Dis] - MT9V03X_W / 2) > 15
                && Dir)break;
    }

    Special_Up = i;
    Special_Down = i + Special_Dis;
}

void Bias_Calculate(uint8_t Bias_Down,uint8_t Bias_Up)
{
    static uint8_t Up_Last = 0;
    uint8_t Bias_Dis = 0;
    int32_t Temp = 0;

    Bias_Dis = Bias_Down - Bias_Up;

    for(uint8_t i = MT9V03X_H / 2; i > longest_white_col[1] + 6; i --)  //老铁666
    {
        if(abs(centerline[i - 5] - centerline[i]) > 12
                && abs(centerline[i - 3] - centerline[i + 2]) > 12
                && abs(centerline[i - 1] - centerline[i + 4]) > 12
                && !left_ring && !right_ring)
        {
            Bias_Up = Bias_Up > i + 5 ? Bias_Up : i + 5;
            break;
        }
    }

    Bias_Stable(&Bias_Up);

    Bias_Up = Bias_Up * 0.1 + Up_Last * 0.9;
    Up_Last = Bias_Up;

    Bias_Up = Bias_Up < longest_white_col[1] ? longest_white_col[1] : Bias_Up;
    Bias_Down = Bias_Up + Bias_Dis > MT9V03X_H - 1 ? MT9V03X_H - 1 : Bias_Up + Bias_Dis;    //限制不超过最长白列和赛道最下面

//    ips200_draw_line(132, Bias_Up, 319, Bias_Up, RGB565_PINK);

    for(uint8_t i = Bias_Up; i < Bias_Down; i++)
    {
        Temp += centerline[i] - mid_line;
    }

    Bias = Temp / (Bias_Down - Bias_Up + 1);

    Special_Bias();                         //特殊处理
}

//拐点
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：寻找左上；左下；右上；右下四个拐点
//  参数：uint8_t start_point（扫描起始行）；uint8_t end_point（扫描截止行）
//  返回值：无
//------------------------
void find_rightdown_point(int start_point, int end_point)
{
    int j;

    end_point = end_point < longest_white_col[1] + 5 ? longest_white_col[1] + 5 : end_point;
    for (j = start_point; j > end_point; j--)
    {
        //找右边突变(下拐点)
        if (
//                rightside[j + 2] - rightside[j + 1] <= 1.5 * (rightside[j + 1] - rightside[j])
//                && rightside[j - 2] - rightside[j] >= 2 * ((rightside[j + 2] - rightside[j]))
                rightside[j + 4] - rightside[j + 2] < 6 && rightside[j + 4] - rightside[j + 2] >= 0
                && rightside[j + 2] - rightside[j] < 6 && rightside[j + 2] - rightside[j] >= 0
                && rightside[j - 2] - rightside[j] > 6)//此三点找到，[j-1]应该为未扫到线
        {
            right_turn_down[0] = (uint8_t)j ;//用一维数组两个值来记录拐点坐标，为y=j，x=rightline[j]
            right_turn_down[1] = (uint8_t)rightside[j];
//            ips200_draw_line(132, right_turn_down[0], 239, right_turn_down[0], RGB565_PINK);
//            ips200_draw_line(132 + right_turn_down[1], 0, 132 + right_turn_down[1], MT9V03X_H, RGB565_PINK);
            rightdown_point_flag = 1;
            break;
        }
        else
        {
            rightdown_point_flag = 0;
        }
    }
}
    //找左下拐点函数
void find_leftdown_point(int start_point, int end_point)
{
    int j;
    //找十字左下拐点
    end_point = end_point < longest_white_col[1] + 5 ? longest_white_col[1] + 5 : end_point;
    for (j = start_point; j > end_point; j--)
    {
        //找左边突变(下拐点)
        if (
//                    leftside[j + 1] - leftside[j + 2] <=  1.5 * (leftside[j] - leftside[j + 1])
//                    && leftside[j] - leftside[j - 2] >= 2 * (leftside[j] - leftside[j + 2])
                leftside[j + 2] - leftside[j + 4] < 6 && leftside[j + 2] - leftside[j + 4] >= 0
                && leftside[j] - leftside[j + 2] < 6 && leftside[j] - leftside[j + 2] >= 0
                && leftside[j] - leftside[j - 2] > 6)
        {
            left_turn_down[0] = (uint8_t)j;//同上
            left_turn_down[1] = (uint8_t)leftside[j];
//            ips200_draw_line(132, left_turn_down[0], 239, left_turn_down[0], RGB565_YELLOW);
//            ips200_draw_line(132 + left_turn_down[1], 0, 132 + left_turn_down[1], MT9V03X_H, RGB565_YELLOW);
            leftdown_point_flag = 1;
            break;
        }
        else
        {
            leftdown_point_flag = 0;
        }
    }
}
//找左上拐点函数
void find_leftup_point(int start_point, int end_point)
{
    int j;
    for (j = start_point; j<= end_point; j++)
    {
        //左上拐点
        if ((leftside[j] - leftside[j +1]) > 6
                && leftside[j-1] - leftside[j] >= 0 && leftside[j-1] - leftside[j] < 6
                && leftside[j-2] - leftside[j-1] >= 0 && leftside[j-2] - leftside[j-1] < 6)
        {
            left_turn_up[0] = (uint8_t)j;
            left_turn_up[1] = (uint8_t)leftside[j];
//            ips200_draw_line(132, left_turn_up[0], 239, left_turn_up[0], RGB565_YELLOW);
//            ips200_draw_line(132 + left_turn_up[1], 0, 132 + left_turn_up[1], MT9V03X_H, RGB565_YELLOW);
            leftup_point_flag = 1;
            break;
        }
        else
        {
            leftup_point_flag = 0;
        }
    }
}
//找右上拐点
void find_rightup_point(int start_point, int end_point)
{
    int j;
    for (j = start_point; j <= end_point; j++)
    {
        //右上拐点
        if (rightside[j+1] - rightside[j] > 6
                && rightside[j] - rightside[j - 1] >= 0 && rightside[j] - rightside[j - 1] < 6
                && rightside[j -1] - rightside[j-2] >= 0 && rightside[j -1] - rightside[j-2] < 6)
        {
            right_turn_up[0] = (uint8_t)j;
            right_turn_up[1] = (uint8_t)rightside[j];
//                ips200_draw_line(132, right_turn_up[0], 239, right_turn_up[0], RGB565_PINK);
//                ips200_draw_line(132 + right_turn_up[1], 0, 132 + right_turn_up[1], MT9V03X_H, RGB565_PINK);
            rightup_point_flag = 1;
            break;
        }
        else
        {
            rightup_point_flag = 0;
        }
    }
}


//拐点函数封装
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：寻找左上；左下；右上；右下四个拐点
//  参数：uint8_t start_point（扫描起始行）；uint8_t end_point（扫描截止行）
//  返回值：无
//------------------------
void find_inflection_point(void)
{
    find_rightdown_point(110, 30);
    find_leftdown_point(110, 30);
    find_leftup_point(10,60);
    find_rightup_point(10, 60);
}

//跳变点函数
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：寻找跳变点
//  参数：uint8_t start_point（扫描起始行）；uint8_t end_point（扫描截止行）
//  返回值：跳变点数量
//------------------------
uint8_t find_jump_point(uint8_t start_point,uint8_t end_point)
{
    uint8_t Left_Jump_Cnt = 0, Right_Jump_Cnt = 0;

    for(uint8_t i = start_point; i > end_point; i--)
    {
        if(abs(leftside[i] - leftside[i-1]) > 5)Left_Jump_Cnt ++;
        else if(abs(rightside[i] - rightside[i - 1]) > 5) Right_Jump_Cnt ++;            //统计左右跳变点
    }

    return Left_Jump_Cnt + Right_Jump_Cnt;
}

//-------------------------------------------------------------------------------------------------------------------
//  函数功能：计算左右丢线数
//  参数：无
//  返回值：无
//------------------------
void lost_line(void)
{
    lost_leftline=0;
    lost_rightline=0;
    for (uint8_t i = 5; i <= SEARCH_IMAGE_H - 1; i ++)
    {
        if(leftside[i] == 0)
        {
            lost_leftline ++;
        }
        if(rightside[i] == MT9V03X_W - 1)
        {
            lost_rightline ++;
        }
    }
}

void Block_Range_Seek(uint8_t* Start, uint8_t* End)
{
    for(uint8_t i = longest_white_col[0] / 5; i > 0; i --)
    {
        if(abs(every_longest_white_col[i] - longest_white_col[1]) > 10)
        {
            *Start = i + 1;
            break;
        }
    }
    for(uint8_t i = longest_white_col[0] / 5; i < 38; i ++)
    {
        if(abs(every_longest_white_col[i] - longest_white_col[1]) > 10)
        {
            *End = i - 1;
            break;
        }
    }
}

float variance(uint16_t x[], uint8_t start,  uint8_t end)
{

    uint8_t n = end - start + 1;
    float sum = 0;
    for (uint8_t i = start; i <= end; i++)
    {
        sum += x[i];
    }
    float mean = sum / n;

    float variance_sum = 0.0;
    for (uint8_t i = start; i <= end; i++)
    {
        float diff = x[i] - mean;
        variance_sum += diff * diff;
    }

    return variance_sum / n;
}

//起始行 终止行 左/右
float GetCurve(uint8_t end, uint8_t start, uint8_t ref)
{
    int16_t Curve_sum = 0;
    uint8_t cnt = 0;
    for (uint8_t i = start + 1; i < end - 1; i++)
    {
        //算左右二阶差分
        Curve_sum += ref ? rightside[i + 1] - 2 * rightside[i] + rightside[i - 1] : leftside[i + 1] - 2 * leftside[i] + leftside[i - 1];
        cnt++;
    }

    cnt = !cnt ? 1 : cnt;

    return 1.0 * Curve_sum / cnt;
}

boolean Linear_Regression(uint16_t* y, uint16_t* x,uint8_t n, float* Slope_Up, float* Slope_Down, float* R2)
{
    if(n < 3) return 0;
    int64_t  sum_x = 0, sum_y = 0, sum_xy = 0, sum_x2 = 0, sum_y2 = 0;

    const static float t_table[] =
    {
            12.706, 4.303, 3.182, 2.776, 2.571, 2.447, 2.365, 2.306, 2.262, 2.228,  // df=1-10
            2.201, 2.179, 2.160, 2.145, 2.131, 2.120, 2.110, 2.101, 2.093, 2.086,  // df=11-20
            2.080, 2.074, 2.069, 2.064, 2.060, 2.056, 2.052, 2.048, 2.045, 2.042,  // df=21-30
            2.040, 2.037, 2.035, 2.032, 2.030, 2.028  // df=31-36
    };

    for (uint8_t i = 0; i < n; i++)
    {
        sum_x += x[i];
        sum_y += y[i];
        sum_xy += x[i] * y[i];
        sum_x2 += x[i] * x[i];
        sum_y2 += y[i] * y[i];
    }

    // 计算斜率 (b) 和截距 (a)
    float denom = (float)n * sum_x2 - sum_x * sum_x;
    if (fabs(denom) < 1e-4)
    {
        return false;
    }

    float slope = (n * sum_xy - sum_x * sum_y) / denom;
    float intercept = (sum_y - slope * sum_x) / n;

    float sse = 0.0;
    float s_xx = 0.0;
    float x_mean = 1.0 * sum_x / n;
    float y_mean = 1.0 * sum_y / n;

    for (uint8_t i = 0; i < n; i++)
    {
        float y_pred = intercept + slope * x[i];
        float residual = y[i] - y_pred;
        sse += residual * residual;
        s_xx += (x[i] - x_mean) * (x[i] - x_mean);
    }

    float sst = 0.0;
    for (uint8_t i = 0; i < n; i++)
    {
        sst += (y[i] - y_mean) * (y[i] - y_mean);
    }

//    *R2 = (sst > 1e-10) ? (1.0f - sse/sst) : 1.0f;
//    *R2 = sqrt(sst / n);
    *R2 = sqrt(s_xx / n);

    float mse = sse / (n - 2);
    float se_b = sqrt(mse / s_xx);

    int df = n - 2;
    float t_value;

    if (df >= 1 && df <= 36)
    {
        t_value = t_table[df - 1];
    }
    else if (df > 36)
    {
        t_value = 1.96; // 大样本使用正态分布近似
    }

    *Slope_Up = slope - t_value * se_b;
    *Slope_Down = slope + t_value * se_b;

    return 1;
}

//
//boolean Linear_Regression(uint8_t* Data, uint8_t Start, uint8_t End, uint8_t gain, float* Slope_Up, float* Slope_Down, float* SSE)
//{
//    int64_t sum_x = 0, sum_y = 0, sum_xy = 0, sum_x2 = 0;
//    uint8_t n = End - Start;
//
//    if(n < 3) return 0;
//
//    const static float t_table[] =
//    {
//        12.706, 4.303, 3.182, 2.776, 2.571, 2.447, 2.365, 2.306, 2.262, 2.228,  // df=1-10
//        2.201, 2.179, 2.160, 2.145, 2.131, 2.120, 2.110, 2.101, 2.093, 2.086,  // df=11-20
//        2.080, 2.074, 2.069, 2.064, 2.060, 2.056, 2.052, 2.048, 2.045, 2.042,  // df=21-30
//        2.040, 2.037, 2.035, 2.032, 2.030, 2.028  // df=31-36
//    };
//
//    // 计算基本统计量
//    for (uint8_t i = Start; i < End; i++)
//    {
//        sum_x += i * gain;
//        sum_y += Data[i];
//        sum_xy += i * gain * Data[i];
//        sum_x2 += i * i * gain^2;
//    }
//
//    // 计算斜率 (b) 和截距 (a)
//    float denom = (float)n * sum_x2 - sum_x * sum_x;
//    float slope = (n * sum_xy - sum_x * sum_y) / denom;
//    float intercept = (sum_y - slope * sum_x) / n;
//
//    // 计算残差平方和 (SSE) 和 S_xx
//    float sse = 0;
//    float s_xx = 0;
//    float x_mean = 1.0 * sum_x / n;
//
//    for (int i = Start; i < End; i++)
//    {
//        float y_pred = intercept + slope * i * gain;
//        float residual = Data[i] - y_pred;
//        sse += residual * residual;
//        s_xx += (i * gain - x_mean) * (i * gain - x_mean);
//    }
//
//    // 计算斜率的标准误差 (SE_b)
//    float mse = sse / (n - 2); // 均方误差
//    float se_b = sqrtf(mse / s_xx);
//
//    *SSE = sqrt(mse);
//
//    int df = n - 2;
//    float t_value;
//
//    if (df >= 1 && df <= 36)
//    {
//        t_value = t_table[df - 1];
//    }
//    else if (df > 36)
//    {
//        t_value = 1.96; // 大样本使用正态分布近似
//    }
//
//    // 计算置信区间
//    *Slope_Up = slope - t_value * se_b;
//    *Slope_Down = slope + t_value * se_b;
//
//    return 1;
//}

boolean Change_Exposure(uint16_t Exp_Time)
{
    static uint16_t Exp_Last = 0;

    Exp_Time = Exp_Time > 1000 ? 1000 : Exp_Time;           //限制曝光时间
    if(Exp_Time == Exp_Last)return 0;                       //若没变化直接退出

    mt9v03x_set_exposure_time(Exp_Time);                    //设置曝光时间
    Exp_Last = Exp_Time;                                    //更新上次曝光值
    return 1;
}
