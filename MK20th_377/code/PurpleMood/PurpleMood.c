#include "PurpleMood.h"

void Purple_Control(void)
{
    Target=(fifo_get_data[0]-48)*10+(fifo_get_data[1]-48);
    Angle=fifo_get_data[3]-48;

    if((uint8)(Target+Angle)!=(fifo_get_data[4]-48)*100+(fifo_get_data[5]-48)*10+fifo_get_data[6]-48)//Ð£ÑéºÍ
    {
        Target=50;
        Angle=5;
    }

    printf("%lf%lf",Target,Angle);
    Wireless_Flag=0;
}
