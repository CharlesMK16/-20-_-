/*
 * image.c
 *
 *  Created on: 2024年11月23日
 *      Author: Bruce
 */
#include "image_Grey.h"

boolean Image_Flag = 0;

int16_t Bias = 0;
float Bias_Up=0,Bias_Down=0,Exposure=0,Inf_Up=0,Inf_Down=0;
float Exp_Time = 50 ;

uint8_t Standard_Width[MT9V03X_H] = {0};                                    //标准赛道宽度

uint8 reference_point;                                                     //白色像素平均参考值
uint8 every_longest_white_col[38];                                         //最长白列
uint8 every_longest_white_col_flag[38];
uint8 longest_white_col[2];                                                //最长白列数组  0位置  1哪一行
uint8 white_max_point = 0;                                                 //白色像素最大值
uint8 white_min_point = 0;                                                 //白色像素最小值

uint8 L_first_point;                                                       //左搜线起始点
uint8 R_first_point;                                                       //右搜线起始点
uint8 leftside[SEARCH_IMAGE_H];                                            //左右边界数组
uint8 rightside[SEARCH_IMAGE_H];
uint8 centerline[SEARCH_IMAGE_H];                                          //中线数组
uint8 lost_leftline;//左边界丢失数
uint8 lost_rightline;//右边界丢失数

uint8 search_count;                                                        //搜线次数标志位
int16 Offset = 0;
int16 last_offset = 0;
int16 Sight_point;                                                         //预瞄点
float offset_point_coefficient = 0.85;

uint8 right_turn_down[2];                                                  //存放四个拐点坐标，[0]存放纵坐标y，[1]存放横坐标x
uint8 left_turn_down[2];
uint8 left_turn_up[2];
uint8 right_turn_up[2];

char rightdown_point_flag;//四个拐点检测，1检测到，0未检测到
char leftdown_point_flag;
char rightup_point_flag;
char leftup_point_flag;

element_type element;//元素枚举

float K_leftside,K_rightside;//补线左右边界斜率

/*元素标志位*/
char left_straight_line = 0;
char right_straight_line = 0;

char left_ring = 0;
char right_ring = 0;

char crossflag = 0;
char blockflag = 0;
char ramp_flag = 0;
char zebra_flag = 0;
char Lsingleflag = 0,Rsingleflag = 0,singleflag = 0;
/*元素标志位*/

/*特殊元素参数*/
float Jump_Dis = 60;
/*特殊元素参数*/

uint8 count;

void get_white_reference_value(void)
{
    uint16 temp= 0;
    uint32 temp1= 0;
    reference_point  = 0;
    temp = REFRENCEROW * 127;                      //计算统计点总数量
    for(int i = SEARCH_IMAGE_H - 1; i > SEARCH_IMAGE_H - REFRENCEROW; i --) {
        for(int j = 30; j < 157; j ++) {
            temp1 += mt9v03x_image[i][j];
//            count++;
        }
    }
    reference_point = (uint8)(temp1 / temp);
    white_max_point = (uint8)func_limit_ab((int32)reference_point * WHITEMAXVALUE / 10, BLACKPOINT, 255);
    white_min_point = (uint8)func_limit_ab((int32)reference_point * WHITEMINVALUE / 10, BLACKPOINT, 255);
//    ips200_show_int(180, 180, motor.desire, 5);
}


uint8 findExtremeValue(uint8 arr[], int size, int mode)
{
    uint8 extremeValue;

    // 初始化极端值，对于最大值模式，我们使用数组的第一个元素；
    // 对于最小值模式，我们也使用数组的第一个元素。
    // 这种方法假设数组至少有一个元素。
    extremeValue = arr[0];

    for (uint8 i = 1; i < size; i++) {
        if (mode) {
            // 找最大值
            if (arr[i] > extremeValue) {
                extremeValue = arr[i];
            }
        } else {
            // 找最小值
            if (arr[i] < extremeValue) {
                extremeValue = arr[i];
            }
        }
    }

    return extremeValue;
}

//120*188图像大小
//每隔10个像素选取一列寻找最长白列，共是19列
//0  5  10  15  20  25  30  35  40  45  50  55  60  65  70  75  80  85  90  95  100  105  110  115  120  125  130  135  140  145  150  155  160  165  170  175 180  185
void find_longest_white_col(void)
{
    int16 temp1 = 0, temp2 = 0, temp3 = 0;

    // 初始化数组
    for (uint8 i = 0; i < 38; i++)
    {
        every_longest_white_col[i] = SEARCH_IMAGE_H - 1;
        every_longest_white_col_flag[i] = 0;
    }

    // 遍历每一列
    for (uint8 i = 0; i < 38; i++)
    {
        if (every_longest_white_col_flag[i] == 1) continue; // 如果已经处理过，则跳过

        // 从底部向上遍历
        for (uint8 j = SEARCH_IMAGE_H - 1; j >= STOPROW; j--) {
            temp1 = mt9v03x_image[j][i * 5]; //被比较点像素值
            temp2 = mt9v03x_image[j - CONTRASTOFFSET][i * 5]; // 比较点像素值

            //如果比较点位像素值大于白色最大值，直接进行下一循环
            if (temp2 > white_max_point) {
                continue;
            }

            //如果比较点位像素值小于白色最小值，直接赋值后跳出这一级循环
            if (temp2 < white_min_point) {
                if(j == SEARCH_IMAGE_H - 1) {
                    every_longest_white_col[i] = (uint8)j;
                    every_longest_white_col_flag[i] = 1;
                    break;
                }
                every_longest_white_col[i] = (uint8)(j - 2);
                every_longest_white_col_flag[i] = 1;
                break;
            }

            // 计算对比度
            temp3 = ((temp1 - temp2) << 8) / (temp1 + temp2);

            // 如果对比度超过阈值或到达停止行，则记录并退出循环
            if (temp3 > CBH_Threshold || j == STOPROW) {
                if(j == SEARCH_IMAGE_H - 1) {
                    every_longest_white_col[i] = (uint8)j;
                    every_longest_white_col_flag[i] = 1;
                    break;
                }
                every_longest_white_col[i] = (uint8)(j - 2);
                every_longest_white_col_flag[i] = 1;
                break;
            }
        }
    }

    // 找到最长白色区域的列（这里假设是找最小值，即最上面的行）
    longest_white_col[1] = findExtremeValue(every_longest_white_col, 38, 0); // 找到最长白列的值Y轴
    for(uint8 i = 0; i < 38; i ++) {                                                          //找到最长白列所在列
        if(every_longest_white_col[i] == longest_white_col[1]) {
            longest_white_col[0] = i * 5;//X轴
            break;
        }
    }
}


void find_first_point(void)
{
    int16 temp1 = 0, temp2 = 0, temp3 = 0;                //存放比较点和被比较点像素值
    L_first_point = 0;
    R_first_point = SEARCH_IMAGE_W - 1;

    for(uint8 i = longest_white_col[0]; i >= CONTRASTOFFSET; i --)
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
    for(uint8 j = longest_white_col[0]; j <= SEARCH_IMAGE_W - 1 - CONTRASTOFFSET; j ++)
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
        rightside[i] = rightside[i] < MT9V03X_W ? rightside[i] : MT9V03X_W-1;
        centerline[i] = centerline[i] > 0 ? centerline[i] : 0;//边线限幅，防止超出边界
        centerline[i] = centerline[i] < MT9V03X_W ? centerline[i] : MT9V03X_W - 1;

        if(leftside[i] > rightside[i])
        {
            leftside[i] = 0;
            rightside[i] = MT9V03X_W - 1;                                               //防止左边界大于右边界
        }

//        centerline[i] = (leftside[i] + rightside[i]) / 2;                               //计算中线
        Image_Flag = 1;
    }
}

void search_boundary(void)
{
    int16 temp1 = 0,temp2 = 0, temp3 = 0;               //存放比较点和被比较点像素值以及两点差比和值
    uint8 stop_raw =  longest_white_col[1];//停止行
    uint8 start_raw =  SEARCH_IMAGE_H - 1;//从第最底行开始
    uint8 L_start =  L_first_point;//开始列
    uint8 R_start =  R_first_point;//开始列
    uint8 L_stop =  STOPROW;//停止行
    uint8 R_stop =  SEARCH_IMAGE_W - STOPROW - 1;//停止行
    uint8 search_flag;

    for(uint8 i = 119; i > 0; i --)//数据清零
    {
        leftside[i] = 0;
        rightside[i] = MT9V03X_W - 1;
    }

    for(uint8 i = start_raw; i > stop_raw; i --)
    {
        search_flag=2;
        do
        {
            L_start = leftside[i] + SEARCHRANGE;          //从上一行边线开始搜线
            if(search_flag == 1)
            {
                L_start = longest_white_col[0];          //未搜到线从最长白列开始
            }
             search_flag --;
             for(uint8 j = L_start; j >= L_stop; j --)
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

    for(uint8 i = start_raw; i > stop_raw; i --)
    {
        search_flag=2;
        do {
            R_start = rightside[i] - SEARCHRANGE;
            if(search_flag == 1)
            {
                R_start = longest_white_col[0];
             }
             search_flag --;
             for(uint8 j = R_start; j <= R_stop + STOPROW; j ++)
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

void CenterLine_Calculate()
{
//    static uint8_t Last_Center = 0,Last2_Center = 0;
//    uint8_t Width = 0;
    for(uint8_t i = MT9V03X_H - 1; i > longest_white_col[1]; i --)
    {
//        Width = (Standard_Width[i] - Min_Width) * (K_Pitch * eulerAngle.pitch + K_Zero) + Min_Width;  //俯仰角拟合
//
//        if(leftside[i] == 0 && rightside[i] != MT9V03X_W - 1)      //左丢线，右边不丢线，从右边线进行单边循迹
//        {
//            centerline[i] = (rightside[i] - Standard_Width[i] / 2) * 0.5 + Last_Center * 0.3 + Last2_Center * 0.2;
//        }
//        else
//            if(leftside[i] != 0 && rightside[i] == MT9V03X_W - 1)      //右丢线，左不丢线
//        {
//            centerline[i] = (leftside[i] + Standard_Width[i] / 2) * 0.5 + Last_Center * 0.3 + Last2_Center * 0.2;
//        }
//        else //都不丢线就正常计算，都丢线就听天由命
//        {
            centerline[i] = (leftside[i] + rightside[i]) / 2;
//        }
//
//Last2_Center = Last_Center;
//        Last_Center = centerline[i];
    }
    for(uint8_t i = longest_white_col[1] - 1; i > 0; i --)
    {
        centerline[i] = mid_line;
    }
    Boundary_Limit();
}

void Bias_Stable(uint8_t* Bias_Up, uint8_t* Bias_Down)
{
    int8_t Pitch = (int8_t)eulerAngle.pitch;      //获取俯仰角整数
    int8_t Temp_Up=*Bias_Up,Temp_Down=*Bias_Down,Delta=*Bias_Down - *Bias_Up;

    Temp_Up += Pitch > -50 && Pitch <50 ? 1.4*Pitch : 0;
    Temp_Down += Pitch > -50 && Pitch <50 ? 1.4*Pitch : 0;

    Temp_Up = Temp_Up < longest_white_col[1] ? longest_white_col[1] : Temp_Up;
    Temp_Down = Temp_Down > Bias_Max ? Bias_Max : Temp_Down;
    Temp_Up = Temp_Down >= Bias_Max ? Bias_Max - Delta : Temp_Up;
    Temp_Down = Temp_Up <= longest_white_col[1] ? longest_white_col[1] + Delta : Temp_Down;

    *Bias_Up = Temp_Up;
    *Bias_Down = Temp_Down;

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

void Bias_Calculate(uint8_t Bias_Down,uint8_t Bias_Up)
{
    static int32_t Temp_Last = 0;
    uint8_t Bias_Dis = 0;
    int32_t Temp = 0;

    Bias_Dis = Bias_Down - Bias_Up;

    for(uint8_t i = MT9V03X_H / 2; i > 5; i --)
    {
        if(i < longest_white_col[1])break;                  //超过最长白列，直接退出
        if(abs(centerline[i - 5] - centerline[i]) > 10
                && abs(centerline[i - 3] - centerline[i + 2]) > 10
                && abs(centerline[i - 1] - centerline[i + 4]) > 10)
        {
//            ips200_draw_line(132, i, 319, i, RGB565_PINK);
            Bias_Up = Bias_Up > i ? Bias_Up : i;
            Bias_Down = Bias_Up + Bias_Dis;                 //中线跳变，更改前瞻距离
            break;
        }
    }

    Bias_Up = Bias_Up < longest_white_col[1] ? longest_white_col[1] : Bias_Up;
    Bias_Down = Bias_Up + Bias_Dis > MT9V03X_H - 1 ? MT9V03X_H - 1 : Bias_Up + Bias_Dis;    //限制不超过最长白列和赛道最下面

    Bias_Stable(&Bias_Up, &Bias_Down);
    for(uint8_t i = Bias_Up; i < Bias_Down; i++)
    {
        Temp += centerline[i] - mid_line;
    }
    Temp = Temp * 0.8 + Temp_Last * 0.2;
    Temp_Last = Temp;                                               //误差一阶互补滤波

    Bias = Temp / (Bias_Down - Bias_Up + 1);

}

//拐点
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：寻找左上；左下；右上；右下四个拐点
//  参数：uint8 start_point（扫描起始行）；uint8 end_point（扫描截止行）
//  返回值：无
//------------------------
void find_rightdown_point(int start_point, int end_point)
{
    int j;
    for (j = start_point; j > end_point; j--)
    {
        //找右边突变(下拐点)
        if (rightside[j + 2] - rightside[j + 1] <= 1.5 * (rightside[j + 1] - rightside[j])
                && (rightside[j - 2] - rightside[j]) >= 6 * ((rightside[j + 2] - rightside[j]))
                && (rightside[j + 2] - rightside[j + 1]) < 3
                && (rightside[j + 1] - rightside[j + 1]) < 3
                && (rightside[j - 2] - rightside[j]) >= 6)//此三点找到，[j-1]应该为未扫到线
        {
            right_turn_down[0] = (uint8)j ;//用一维数组两个值来记录拐点坐标，为y=j，x=rightline[j]
            right_turn_down[1] = rightside[j];
            rightdown_point_flag = 1;
//            ips200_show_int(200,140,abs(rightside[j + 2] - rightside[j + 1]),2);
//            ips200_show_int(220,140, abs(rightside[j + 1] - rightside[j]),2);
//            ips200_show_int(240,140,abs(rightside[j - 2] - rightside[j]),2);
//            ips200_show_int(260,140,abs(rightside[j + 2] - rightside[j]),2);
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
        for (j = start_point; j >end_point; j--)
        {
            //找左边突变(下拐点)
            if (leftside[j + 1] - leftside[j + 2] <=  1.5 * abs(leftside[j ] - leftside[j + 1])
                    && leftside[j] - leftside[j - 2] >= 6 * (leftside[j] - leftside[j + 2])
                    && (leftside[j + 1] - leftside[j + 2]) < 3
                    && (leftside[j] - leftside[j + 1]) < 3
                    && (leftside[j] - leftside[j - 2]) >= 6)
            {
                left_turn_down[0] = (uint8)j;//同上
                left_turn_down[1] = leftside[j];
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
            if ((leftside[j] - leftside[j +1]) > 6 && leftside[j-1] - leftside[j] <= 3
                    && leftside[j-1] - leftside[j] >= 0 && leftside[j-2] - leftside[j-1] <= 3
                    && leftside[j-2] - leftside[j-1] >= 0)
            {
                left_turn_up[0] = (uint8)j;
                left_turn_up[1] = leftside[j];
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
            if (rightside[j+1] - rightside[j] > 6 && rightside[j] - rightside[j - 1] <= 3
                    && rightside[j] - rightside[j - 1] >= 0 && rightside[j -1] - rightside[j-2] <= 3
                    && rightside[j -1] - rightside[j-2] >= 0)
            {
                right_turn_up[0] = (uint8)j;
                right_turn_up[1] = rightside[j];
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
//  参数：uint8 start_point（扫描起始行）；uint8 end_point（扫描截止行）
//  返回值：无
//------------------------
void find_inflection_point(void)
{
    find_rightdown_point(110, 40);
    find_leftdown_point(110, 40);
    find_leftup_point(10,60);
    find_rightup_point(10, 60);
}

//跳变点函数
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：寻找跳变点
//  参数：uint8 start_point（扫描起始行）；uint8 end_point（扫描截止行）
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
    for (uint8 i = 5; i <= SEARCH_IMAGE_H - 1; i ++)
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

//直道判断
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：判断直道
//  参数：无
//  返回值：无
//------------------------
//void decide_straight_line(void)
//{
//    uint8 maxh = longest_white_col[1];
//    uint8 i = 0;
//    uint8 zcount = 0;
//    uint8 ycount = 0;
//    uint8 zdiucount2 = 0;
//    uint8 ydiucount2 = 0;
//    uint8 maxweight = 187;
//    uint8 minweight = 0;
//    right_straight_line = 0;
//    left_straight_line = 0;
//
////--------------------------------------------------------------------------------------------右直线
//    for(i = 105; i >= maxh; i--)
//    {
//        maxweight = rightside[i] <= maxweight ? rightside[i] : maxweight;           //获得最右点
<<<<<<< HEAD
//        if(rightside[i] == MT9V03X_W - 1) ydiucount2++;          //右边丢线数
=======
//        if(lost_line_flag[i] == 3 || lost_line_flag[i] == 4) ydiucount2++;          //右边丢线数
>>>>>>> f206bbc2a8c27399f4cdc582540b285b03bd6a14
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
<<<<<<< HEAD
//        if(leftside[i] == 0) zdiucount2++;
=======
//        if(lost_line_flag[i] == 2 || lost_line_flag[i] == 4) zdiucount2++;
>>>>>>> f206bbc2a8c27399f4cdc582540b285b03bd6a14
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
<<<<<<< HEAD

=======
>>>>>>> f206bbc2a8c27399f4cdc582540b285b03bd6a14
//左1 右2
char decide_straight_line(uint8_t row,char dir)
{
    uint8 maxh = longest_white_col[1];
    uint8 i = 0;
    uint8 zcount = 0;
    uint8 ycount = 0;
    uint8 zdiucount2 = 0;
    uint8 ydiucount2 = 0;
    uint8 maxweight = 187;
    uint8 minweight = 0;
    right_straight_line = 0;
    left_straight_line = 0;
   // uint8 Left_down_poing_x = row;
    row = row > 105?105:row;

//--------------------------------------------------------------------------------------------右直线
    if(dir == 2)
    {
        for(i = row; i >= maxh; i--)
        {
            maxweight = rightside[i] <= maxweight ? rightside[i] : maxweight;           //获得最右点
<<<<<<< HEAD
            if(rightside[i] == MT9V03X_W - 1) ydiucount2++;          //右边丢线数
=======
            if(lost_line_flag[i] == 3 || lost_line_flag[i] == 4) ydiucount2++;          //右边丢线数
>>>>>>> f206bbc2a8c27399f4cdc582540b285b03bd6a14
            if(((rightside[i + 1] - rightside[i]) >= -2) && (rightside[i + 1] - rightside[i]) <= 4) ycount++;
        }

        if(ycount > (row - maxh - ydiucount2) * 0.95
                && maxh < 20
                && abs(rightside[maxh + 12] - rightside[maxh + 2]) - (rightside[65] - rightside[55]) <= 2      //计算不同段斜率
                && abs(rightside[maxh + 22] - rightside[maxh + 12]) - (rightside[75] - rightside[65]) <= 2
                //                &&abs(rightside[maxh+32]-rightside[maxh+22])-(rightside[85]-rightside[75])<=2
                //                &&abs(rightside[maxh+42]-rightside[maxh+32])-(rightside[95]-rightside[85])<=2
                //                &&abs(rightside[maxh+52]-rightside[maxh+42])-(rightside[105]-rightside[95])<=2
                //                &&abs(rightside[maxh+62]-rightside[maxh+52])-(rightside[115]-rightside[105])<=2
        )return 1;
        //if(ydiucount2 > 10) return 0;
        else return 0;
    }
//----------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------左直线
    else
    {
        for(i = row; i >= maxh; i--)
        {
            minweight = leftside[i] >= minweight ? leftside[i] : minweight;         //获得最左点
<<<<<<< HEAD
            if(leftside[i] == 0) zdiucount2++;
=======
            if(lost_line_flag[i] == 2 || lost_line_flag[i] == 4) zdiucount2++;
>>>>>>> f206bbc2a8c27399f4cdc582540b285b03bd6a14
            if(((leftside[i + 1] - leftside[i]) >= -2) && (leftside[i + 1] - leftside[i]) <= 2) zcount++;
        }

        if(zcount > (row - maxh - zdiucount2) * 0.95
                && maxh < 20
                && abs(leftside[maxh + 2] - leftside[maxh + 12]) - (leftside[55] - leftside[65]) <= 2
                && abs(leftside[maxh + 12] - leftside[maxh + 22]) - (leftside[65] - leftside[75]) <= 2
                //                        &&abs(leftside[maxh+22]-leftside[maxh+32])-(leftside[75]-leftside[85])<=2
                //                        &&abs(leftside[maxh+32]-leftside[maxh+42])-(leftside[85]-leftside[95])<=2
                //                        &&abs(leftside[maxh+42]-leftside[maxh+52])-(leftside[95]-leftside[105])<=2
                //                        &&abs(leftside[maxh+52]-leftside[maxh+62])-(leftside[105]-leftside[115])<=2
        ) return 1;
//        if(zdiucount2 > 10) return 0;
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
    float dt = 0;
//    ips200_show_int(170,120,left_ring,1);
//    ips200_show_int(170,136,right_ring,1);
//////
//    ips200_show_int(200,120,lost_leftline,3);
//    ips200_show_int(240,120,lost_rightline,3);
////    ips200_show_float(280,120,Now_Yaw,2,1);
//
//    ips200_show_int(200,136,left_turn_down[0],3);
//    ips200_show_int(240,136,left_turn_down[1],3);
    switch(left_ring)
    {
        case 0 :
            if(!crossflag && !right_ring && !blockflag && !singleflag
                && leftdown_point_flag && !decide_straight_line(105,1)
                && lost_leftline > 32 &&!rightdown_point_flag
                && longest_white_col[1] <= 8)

            {
                if((decide_straight_line(right_turn_down[0],2) && lost_rightline < 45 && lost_rightline > 25)||(decide_straight_line(105,2) && lost_rightline < 15))
                  left_ring += 1;                 //不是十字，右边直线，左下找到拐点，左边丢线,判断为识别到圆环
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
            if(leftup_point_flag == 1 && Now_Yaw > 20
                && (leftside[left_turn_up[0] + 2] == 0)
                && (leftside[left_turn_up[0] + 4] == 0)
                && (leftside[left_turn_up[0] + 6] == 0)
                && (leftside[left_turn_up[0] + 8] == 0)

                && (leftside[left_turn_up[0] - 2] != 0)
                && (leftside[left_turn_up[0] - 4] != 0)
                && (leftside[left_turn_up[0] - 6] != 0)
                && (leftside[left_turn_up[0] - 8] != 0))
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
<<<<<<< HEAD
            case 0 :
                if(!crossflag && !left_ring && !blockflag && !singleflag
                        && rightdown_point_flag && !decide_straight_line(105,2)
                        && lost_rightline > 32  && !leftdown_point_flag
                        && longest_white_col[1] <= 8)
                {
                    if((decide_straight_line(left_turn_down[0],1)&& lost_leftline < 45 &&lost_leftline > 25)||(decide_straight_line(105,1) &&  lost_leftline < 15))
                        right_ring += 1;                 //不是十字，右边直线，左下找到拐点，左边丢线判断为识别到圆环
                }
                break;
            case 1:
                if(rightup_point_flag == 1
                    && (rightside[right_turn_up[0] + 2] == MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] + 4] == MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] + 6] == MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] + 8] == MT9V03X_W - 1)

                    && (rightside[right_turn_up[0] - 2] != MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] - 2] != MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] - 2] != MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] - 2] != MT9V03X_W - 1))
                                                    //右上找到拐点，判断为到达入口
=======
        case 0:
            if(!crossflag && !left_ring && !blockflag && !singleflag
                    && rightdown_point_flag && !decide_straight_line(105,2)
                    && lost_rightline > 32  && !leftdown_point_flag
                    && longest_white_col[1] <= 8)
            {
                if((decide_straight_line(left_turn_down[0],1)&& lost_leftline < 45 &&lost_leftline > 25)||(decide_straight_line(105,1) &&  lost_leftline < 15))
                    right_ring += 1;                 //不是十字，右边直线，左下找到拐点，左边丢线判断为识别到圆环
            }
            break;
        case 1:
            if(rightup_point_flag == 1
                    && (lost_line_flag[right_turn_up[0] + 2] == 3 || lost_line_flag[right_turn_up[0] + 2] == 4)
                    && (lost_line_flag[right_turn_up[0] + 4] == 3 || lost_line_flag[right_turn_up[0] + 4] == 4)
                    && (lost_line_flag[right_turn_up[0] + 6] == 3 || lost_line_flag[right_turn_up[0] + 6] == 4)
                    && (lost_line_flag[right_turn_up[0] + 8] == 3 || lost_line_flag[right_turn_up[0] + 8] == 4)

                    && (lost_line_flag[right_turn_up[0] - 2] == 1 || lost_line_flag[right_turn_up[0] - 2] == 2)
                    && (lost_line_flag[right_turn_up[0] - 4] == 1 || lost_line_flag[right_turn_up[0] - 4] == 2)
                    && (lost_line_flag[right_turn_up[0] - 6] == 1 || lost_line_flag[right_turn_up[0] - 6] == 2)
                    && (lost_line_flag[right_turn_up[0] - 8] == 1 || lost_line_flag[right_turn_up[0] - 8] == 2))
                //右上找到拐点，判断为到达入口
>>>>>>> f206bbc2a8c27399f4cdc582540b285b03bd6a14
                {
                Now_Yaw = 0;
                system_start();                 //为下个状态开始计时
                right_ring += 1;
                }
<<<<<<< HEAD
                break;
            case 2:
                dt = system_getval_ms();            //再次进入的时间
                Now_Yaw -= icm_data.gyro_z * dt;         //偏航角积分获得
                system_start();
                if(Now_Yaw > 55 && Bias > 0)
                {
                    system_getval();                //停止计数
                    Now_Yaw = 0;                    //积分清零
                    system_start();                 //为下个状态开始计时
                    right_ring += 1;                 //进入路口并转了一定角度，停止补线并进入圆环中循迹
                }
                else if(Now_Yaw < -20)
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
                if(rightup_point_flag == 1 && Now_Yaw > 20
                    && (rightside[right_turn_up[0] + 2] == MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] + 4] == MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] + 6] == MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] + 8] == MT9V03X_W - 1)

                    && (rightside[right_turn_up[0] - 2] != MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] - 2] != MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] - 2] != MT9V03X_W - 1)
                    && (rightside[right_turn_up[0] - 2] != MT9V03X_W - 1))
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
=======
            break;
        case 2:
            dt = system_getval_ms();            //再次进入的时间
            Now_Yaw -= icm_data.gyro_z * dt;         //偏航角积分获得
            system_start();
            if(Now_Yaw > 55 && Bias > 0)
            {
                system_getval();                //停止计数
                Now_Yaw = 0;                    //积分清零
                system_start();                 //为下个状态开始计时
                right_ring += 1;                 //进入路口并转了一定角度，停止补线并进入圆环中循迹
            }
            else if(Now_Yaw < -20)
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
            if(rightup_point_flag == 1 && Now_Yaw > 20
                    && (lost_line_flag[right_turn_up[0] + 2] == 3 || lost_line_flag[right_turn_up[0] + 2] == 4)
                    && (lost_line_flag[right_turn_up[0] + 4] == 3 || lost_line_flag[right_turn_up[0] + 4] == 4)
                    && (lost_line_flag[right_turn_up[0] + 6] == 3 || lost_line_flag[right_turn_up[0] + 6] == 4)
                    && (lost_line_flag[right_turn_up[0] + 8] == 3 || lost_line_flag[right_turn_up[0] + 8] == 4)

                    && (lost_line_flag[right_turn_up[0] - 2] == 1 || lost_line_flag[right_turn_up[0] - 2] == 2)
                    && (lost_line_flag[right_turn_up[0] - 4] == 1 || lost_line_flag[right_turn_up[0] - 4] == 2)
                    && (lost_line_flag[right_turn_up[0] - 6] == 1 || lost_line_flag[right_turn_up[0] - 6] == 2)
                    && (lost_line_flag[right_turn_up[0] - 8] == 1 || lost_line_flag[right_turn_up[0] - 8] == 2))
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
            break;
>>>>>>> f206bbc2a8c27399f4cdc582540b285b03bd6a14
        }
}
//-------------------------------------------------------------------------------------------------------------------
//  函数功能：单边桥判断
//  参数：无
//  返回值：无
//------------------------
uint8_t Left_Jump[4] = {0},Right_Jump[4] = {0};
void single_bridge_recognize()
{
    float K_Left = 0,K_Right = 0;
    static float K_Last_Left = 0,K_Last_Right = 0;
    uint8_t Left_Point_Num = 0,Right_Point_Num = 0;
    static uint8_t Exit_Count = 0;

    if(!left_ring && !right_ring && !crossflag && !blockflag && longest_white_col[1] > 30)
    {
        for(uint8_t i = MT9V03X_H - 5; i > longest_white_col[1] + 5; i --)
        {
            K_Left = leftside[i] - leftside[i + 1];
            K_Right = rightside[i] - rightside[i + 1];

            if(fabs(K_Left) > fabs(K_Last_Left) + 5 && Left_Point_Num < 2
                && (Left_Jump[Left_Point_Num - 1] - i > 5 || Left_Point_Num == 0))
            {
                Left_Jump[Left_Point_Num] = leftside[i - 1] < leftside[i + 1] ? i - 1 : i + 1 ;
                Left_Point_Num += 1;
                ips200_draw_line(132, i, 319, i, RGB565_PINK);
            }
            K_Last_Left = K_Left;
            if(fabs(K_Right) > fabs(K_Last_Right) + 5 && Right_Point_Num < 2
                && (Right_Jump[Right_Point_Num - 1] - i > 5 || Right_Point_Num == 0))
            {
                Right_Jump[Right_Point_Num] = rightside[i - 1] > rightside[i + 1] ? i - 1 : i + 1 ;
                Right_Point_Num += 1;
                ips200_draw_line(132, i, 319, i, RGB565_RED);
            }
            K_Last_Right = K_Right;
        }
    }

    if(Left_Point_Num == 2)Lsingleflag = 1;
    else if(Left_Point_Num == 1)Lsingleflag = 2;
    if(Right_Point_Num == 2)Rsingleflag = 1;
    else if(Right_Point_Num == 1)Rsingleflag = 2;

    if(Lsingleflag || Rsingleflag)
    {
        Lsingleflag =1;
    }
    else if(Lsingleflag == 0 && Rsingleflag == 0
            && longest_white_col[1] < 10 && eulerAngle.roll < 3)
    {
        Exit_Count ++;
        if(Exit_Count > 10)singleflag = 0;
    }

    ips200_show_uint(132, 160, Left_Point_Num, 1);
    ips200_show_uint(150, 160, Right_Point_Num, 1);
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

//-------------------------------------------------------------------------------------------------------------------
//  函数功能：补线
//  参数：char element_type  元素类型
//  返回值：无
//------------------------
void adding_line(char element_type)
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
                uint8 a;
                a = (int)(leftside[z] - K_leftside * (i - z));
                leftside[i] = a;
            }
            for(i = y; i >= longest_white_col[1]; i--)//补右边界
            {
                uint8 b;
                b = (int)(rightside[y] - K_rightside * (i - y));
                rightside[i] = b;
            }
            break;
        case left_bias_cross:
            K_leftside = (float)-(leftside[left_turn_down[0] + 10] - left_turn_down[1]) / 10;//  X/Y
            for(i = left_turn_down[0]; i >= longest_white_col[1]; i--)//补左边界
            {
                uint8 a;
                a = (int)(left_turn_down[1] - fabs(K_leftside) * (i - left_turn_down[0]));
                leftside[i] = a;
            }
            break;
        case right_bias_cross:

            K_rightside = (float)-(rightside[right_turn_down[0] + 10] - right_turn_down[1]) / 10;    //仅有在有有效斜率时才更新
            for(i = right_turn_down[0]; i >= longest_white_col[1]; i--)//补右边界
            {
                uint8 b;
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
            if(Lsingleflag == 1)
            {
                K_leftside=(float)-(leftside[Left_Jump[0]] - leftside[Left_Jump[1]]) / (Left_Jump[0] - Left_Jump[1]);//  X/Y
                for(int i = Left_Jump[0];i >= longest_white_col[1];i--)//补左边界
                {
                    uint8_t z;
                    z = (int)(leftside[Left_Jump[0]] - K_leftside*(i - Left_Jump[0]));
                    leftside[i]=z;
                }
            }
            else if(Lsingleflag == 2)
            {
                K_leftside=(float)-(leftside[Left_Jump[0]] - leftside[Left_Jump[0] - 5]) / 5;//  X/Y
                for(int i = Left_Jump[0]; i < MT9V03X_H - 1; i++)//补右边界
                {
                    uint8_t z;
                    z = (int)(leftside[Left_Jump[0]] - K_leftside*(i - Left_Jump[0]));
                    leftside[i]=z;
                }
            }
            if(Rsingleflag == 1)
            {
                K_rightside=(float)-(rightside[Right_Jump[0]] - rightside[Right_Jump[1]]) / (Right_Jump[0] - Right_Jump[1]);//  X/Y
                for(int i = Right_Jump[0];i >= longest_white_col[1];i--)//补右边界
                {
                    uint8_t z;
                    z = (int)(rightside[Right_Jump[0]] - K_rightside*(i - Right_Jump[0]));
                    rightside[i]=z;
                }
            }
            else if(Rsingleflag == 2)
            {
                K_rightside=(float)-(rightside[Right_Jump[0]] - rightside[Right_Jump[0] - 5]) / 5;//  X/Y
                for(int i = Right_Jump[0]; i < MT9V03X_H - 1; i++)//补右边界
                {
                    uint8_t z;
                    z = (int)(rightside[Right_Jump[0]] - K_rightside*(i - Right_Jump[0]));
                    rightside[i]=z;
                }
            }
            break;
        default:
            break;
    }
    Boundary_Limit();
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

boolean Change_Exposure(uint16_t Exp_Time)
{
    static uint16_t Exp_Last = 0;

    Exp_Time = Exp_Time > 1000 ? 1000 : Exp_Time;           //限制曝光时间
    if(Exp_Time == Exp_Last)return 0;                       //若没变化直接退出

    mt9v03x_set_exposure_time(Exp_Time);                    //设置曝光时间
    Exp_Last = Exp_Time;                                    //更新上次曝光值
    return 1;
}

void imageGrey_process(void)
{
    get_white_reference_value();          //计算白点参考范围
    find_longest_white_col();             //寻找最长白列
    find_first_point();                   //搜索左右边界搜线起始点
    search_boundary();                    //最长白列边线跟踪差比和搜线
    find_inflection_point();              //寻找拐点
    lost_line();                          //丢线计算

//    decide_straight_line();               //直道判断
<<<<<<< HEAD
    zebra_line_recognize(60, 55, 20);          //斑马线判断
=======
//    zebra_line_recognize(80,60);          //斑马线判断
>>>>>>> f206bbc2a8c27399f4cdc582540b285b03bd6a14
    block_recognize();                    //横断判断
    ring_recognize();                     //圆环判断
    cross_recognize();                    //十字判断
//    single_bridge_recognize();            //单边桥判断

    adding_line_process();                //补线处理
    CenterLine_Calculate();                 //计算中线
    Bias_Calculate(Bias_Down, Bias_Up);   //简单求几行误差
    Change_Exposure(Exp_Time);            //更改曝光
}

void image_init()
{
    float K = 0;
    K = (Max_Width - Min_Width) / ((MT9V03X_H - 5) * 1.0);            //算出边线变化斜率

    for(uint8_t i = 0; i < MT9V03X_H - 1; i ++)
    {
        Standard_Width[i] = K * (i - 5) + Min_Width;                  //更新到标准赛道宽度
    }
}
