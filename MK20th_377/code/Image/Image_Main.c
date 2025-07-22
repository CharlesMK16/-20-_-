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
uint8_t Barrier_Flag = 0;

float Barrier_Gain = 1.5, Block_Gain = 2;
float Single_Dis = 5, Jump_Dis = 20;

void Elements_Process()
{
    static uint8_t Status = 0;
    static uint16_t Tim = 0;

    switch(Status)
    {
        case 0:
            if(Start_Flag == 2)
            {
                Status += 1;
                system_start();                 //起跑，开始计时
            }
            break;

        case 1:
            Tim += system_getval_ms();          //计算当前状态持续时间
            system_start();

            if(Tim < 800)
            {
                zebra_line_recognize(60, 55);   //0.8s内识别斑马线
                if(zebra_flag)
                {
                    system_getval();            //结束计时
                    Status += 1;
                    Tim = 0;
                    break;
                }
            }
            else
            {
                system_getval();                //停止计时
                Status += 1;                  //超过0.8s直接退出
                Tim = 0;
                break;
            }
            break;

        case 2:
            block_recognize();                    //横断判断
            ring_recognize();                     //圆环判断
            cross_recognize();                    //十字判断
            single_bridge_recognize();            //单边桥判断

            if(singleflag)
            {
                singleflag = gpio_get_level(P21_5) ? 1 : 0;
                system_start();
                Status += 1;
            }
            break;

        case 4:
            block_recognize();                    //横断判断
            ring_recognize();                     //圆环判断
            cross_recognize();                    //十字判断
            single_bridge_recognize();            //单边桥判断

            if(singleflag)
            {
                singleflag = !gpio_get_level(P21_5) ? 1 : 0;
                system_start();
                Status += 1;
            }
            break;

        case 6:
            block_recognize();                    //横断判断
            ring_recognize();                     //圆环判断
            cross_recognize();                    //十字判断
            break;

        default:
            block_recognize();                    //横断判断
            ring_recognize();                     //圆环判断
            cross_recognize();                    //十字判断
            Tim += system_getval_ms();              //计时
            if(Tim > 1000)
            {
                Status += 1;
                system_getval();
            }
            break;
    }
}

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

//    zebra_line_recognize(60, 55);          //斑马线判断
    block_recognize();                    //横断判断
    ring_recognize();                     //圆环判断
    cross_recognize();                    //十字判断
    single_bridge_recognize();            //单边桥判断
    Barrier_Recognize();                //小路障判断

    adding_line_process();                //补线处理
    CenterLine_Calculate();                 //计算中线
    Bias_Calculate(Bias_Down, Bias_Up);   //简单求几行误差
    Change_Exposure(Exp_Time);            //更改曝光
}

