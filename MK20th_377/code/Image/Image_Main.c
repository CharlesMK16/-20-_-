#include "Image_Main.h"

/*元素标志位*/
uint8_t left_straight_line = 0;
uint8_t right_straight_line = 0;

uint8_t left_ring = 0;
uint8_t right_ring = 0;

uint8_t crossflag = 0;
uint8_t blockflag = 0;
uint8_t ramp_flag = 0;
uint8_t zebra_flag = 0;
uint8_t singleflag = 0;

float Jump_Dis = 0;

void imageGrey_process(void)
{
//    CBH_Threshold_Search();
    get_white_reference_value();          //计算白点参考范围
    find_longest_white_col();             //寻找最长白列
    find_first_point();                   //搜索左右边界搜线起始点
    search_boundary();                    //最长白列边线跟踪差比和搜线
    find_inflection_point();              //寻找拐点
    lost_line();                          //丢线计算
    Cal_width();                          //计算宽度

    zebra_line_recognize(60, 55);          //斑马线判断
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
//    float K = 0;
//    K = (Max_Width - Min_Width) / ((MT9V03X_H - 5) * 1.0);            //算出边线变化斜率
//
//    for(uint8_t i = 0; i < MT9V03X_H - 1; i ++)
//    {
//        Standard_Width[i] = K * (i - 5) + Min_Width;                  //更新到标准赛道宽度
//    }
}
