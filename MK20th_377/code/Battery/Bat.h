#ifndef BAT
#define BAT
#include "MyDevice.h"

#define ADC_12          122         //12v对应的adc值
#define Max_Bat         13.6
#define Min_Bat         11.1
#define Warning_Bat     11.6

extern float Bat_Voltage;

void Bat_Get(void);
void Bat_InfoShow(uint16_t x,uint16_t y,const uint16_t PenColor,const uint16_t BackColor);
void Bat_init(adc_channel_enum Bat_Channel);

#endif
