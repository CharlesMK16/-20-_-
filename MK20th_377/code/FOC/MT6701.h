#ifndef MT6701_H
#define MT6701_H
#include "zf_driver_spi.h"
#include "Fliter.h"

#define ENCODERA_SPI    SPI_4
#define ENCODERB_SPI    SPI_1

#define ENCODER_BAUD    15*1000*1000

#define ENCODERA_SCL    SPI4_SCLK_P33_11
#define ENCODERA_MOSI   SPI4_MOSI_33_12         //不用，但初始化需要有，小心和其他引脚冲突
#define ENCODERA_MISO   SPI4_MISO_P33_13
#define ENCODERA_CS     SPI4_CS7_P33_7

#define ENCODERB_SCL    SPI1_SCLK_P11_6
#define ENCODERB_MOSI   SPI1_MOSI_P10_1         //不用，但初始化需要有，小心和其他引脚冲突
#define ENCODERB_MISO   SPI1_MISO_P11_3
#define ENCODERB_CS     SPI1_CS5_P11_2
extern float Temp_Angle;

void MT6701_init(void);
void MT6701_Get_Absolute_Angle(float* Angle,uint8_t Dir);
void MT6701_Get_ORIGIN_Angle(uint16_t* Angle,uint8_t Dir);
void MT6701_Get_Sum_Angle(float* Angle,uint8_t Dir);
float MT6701_Get_Velocity(uint16 dt_reciprocal,uint8_t Dir);
float MT6701_Get_Vel(float Now_Angle,uint16_t dt_reciprocal,uint8_t Dir);
#endif
