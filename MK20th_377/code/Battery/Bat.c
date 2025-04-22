#include "Bat.h"

float Bat_Voltage = 12, Bat_Bias = 0;

void Bat_Limit()
{
    Bat_Voltage=Bat_Voltage>Max_Bat?Max_Bat:Bat_Voltage;
    Bat_Voltage=Bat_Voltage<Min_Bat?Min_Bat:Bat_Voltage;
}

void Bat_Get()
{
    Bat_Voltage=(adc_mean_filter_convert(ADC0_CH5_A5,10)-Bat_Bias)*0.1;
    Bat_Limit();
}

void Bat_InfoShow(uint16_t x,uint16_t y,const uint16_t PenColor,const uint16_t BackColor)
{
    if(Bat_Voltage>Warning_Bat)
        ips200_show_float(x,y,Bat_Voltage,5,2);
    else if(Bat_Voltage<=Warning_Bat)
    {
        ips200_set_color(PenColor, BackColor);
        ips200_show_string(240, 224, "UVLO!");
        ips200_set_color(RGB565_BLACK, RGB565_WHITE);
    }
}
void Bat_init(adc_channel_enum Bat_Channel)
{
    Bat_Bias = ADC_12 - 120;
    adc_init(Bat_Channel, ADC_8BIT);
    Bat_Get();
}
