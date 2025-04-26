#include "MT6701.h"
const uint8 crc_6[] = {0, 3, 6, 5, 12, 15, 10, 9, 24, 27, 30, 29, 20, 23, 18, 17, 48, 51, 54, 53, 60, 63, 58, 57, 40, 43, 46,
                        45, 36, 39, 34, 33, 35, 32, 37, 38, 47, 44, 41, 42, 59, 56, 61, 62, 55, 52, 49, 50, 19, 16, 21, 22, 31,
                        28, 25, 26, 11, 8, 13, 14, 7, 4, 1, 2};
float Temp_Angle = 0;

void MT6701_Get_Absolute_Angle(float* Angle,uint8_t Dir)
{
    uint8_t back[3]={0},crc=0;
    uint32_t Temp=0,Angle_Temp=0;
    if(!Dir)spi_read_8bit_array(ENCODERA_SPI,back,24);
    else spi_read_8bit_array(ENCODERB_SPI,back,24);
    Temp=(back[0]<<16)|(back[1]<<8)|back[2];

    crc = crc_6[crc ^ (back[0] >> 2)];
    crc = crc_6[crc ^ (((back[0] & 0x03) << 4) | (back[1] >> 4))];
    crc = crc_6[crc ^ (((back[1] & 0x0f) << 2) | (back[2] >> 6))];

    if (crc == back[2])
    {
        Angle_Temp = (Temp>>10) % 16384;                    //防止奇怪值
        if(!Dir)*Angle = 360 - Angle_Temp * 360 / 16383.0;//14bit;
        else *Angle = (Temp>>10)*360/16383.0;               //转一下就卡住就看这个，编码器的增长方向
    }
    else
    {
        if(!Dir)spi_read_8bit_array(ENCODERA_SPI,back,24);
        else spi_read_8bit_array(ENCODERB_SPI,back,24);
        Temp=(back[0]<<16)|(back[1]<<8)|back[2];
        crc = crc_6[crc ^ (back[0] >> 2)];
        crc = crc_6[crc ^ (((back[0] & 0x03) << 4) | (back[1] >> 4))];
        crc = crc_6[crc ^ (((back[1] & 0x0f) << 2) | (back[2] >> 6))];

        if (crc == back[2])
        {
            Angle_Temp = (Temp>>10) % 16384;                    //防止奇怪值
            if(!Dir)*Angle = 360 - Angle_Temp * 360 / 16383.0;//14bit;
            else *Angle = (Temp>>10)*360/16383.0;               //转一下就卡住就看这个，编码器的增长方向
        }
    }
}

void MT6701_Get_ORIGIN_Angle(uint16_t* Angle,uint8_t Dir)
{
    uint8_t back[3]={0},crc=0;
    uint32_t Temp=0;
    if(!Dir)spi_read_8bit_array(ENCODERA_SPI,back,24);
    else spi_read_8bit_array(ENCODERB_SPI,back,24);
    Temp=(back[0]<<16)|(back[1]<<8)|back[2];

    crc = crc_6[crc ^ (back[0] >> 2)];
    crc = crc_6[crc ^ (((back[0] & 0x03) << 4) | (back[1] >> 4))];
    crc = crc_6[crc ^ (((back[1] & 0x0f) << 2) | (back[2] >> 6))];
    if (crc == back[2])*Angle=16384-(Temp>>10);//14bit;
}

void MT6701_Get_Sum_Angle(float* Angle,uint8_t Dir)
{
    float Now_Angle_L=0,Now_Angle_R=0;
    static float Last_Angle_L=0,Last_Angle_R=0;
    if(!Dir)
    {
        Last_Angle_L=Now_Angle_L;

        MT6701_Get_Absolute_Angle(&Now_Angle_L,Dir);

        if(Now_Angle_L-Last_Angle_L<-180)     *Angle+=Now_Angle_L+360-Last_Angle_L;
        else if(Now_Angle_L-Last_Angle_L>180)  *Angle+=Now_Angle_L-360-Last_Angle_L;
        else                                    *Angle+=Now_Angle_L-Last_Angle_L;
    }
    else
    {
        Last_Angle_R=Now_Angle_R;

        MT6701_Get_Absolute_Angle(&Now_Angle_R,Dir);

        if(Now_Angle_R-Last_Angle_R<-180)     *Angle+=Now_Angle_R+360-Last_Angle_R;
        else if(Now_Angle_R-Last_Angle_R>180)  *Angle+=Now_Angle_R-360-Last_Angle_R;
        else                                    *Angle+=Now_Angle_R-Last_Angle_R;
    }
}

float MT6701_Get_Velocity(uint16 dt_reciprocal,uint8_t Dir)//旧的，别几把在这里改了
{
    static float Last_SAngle_L=0,Last_SAngle_R=0,Now_SAngle_L=0,Now_SAngle_R=0;
    static float Last_Velocity_L=0,Last_Velocity_R=0;
    float Velocity=0;
    static KFP EncoderL={0,0,0,0,0.001,0.04},EncoderR={0,0,0,0,0.001,0.04};
    if(!Dir)
    {
        MT6701_Get_Sum_Angle(&Now_SAngle_L,Dir);
        Velocity=(Now_SAngle_L-Last_SAngle_L)*dt_reciprocal;
        Last_SAngle_L=Now_SAngle_L;
        //LowPassFliter(20,&Velocity,Last_Velocity_L);
        Velocity = kalmanFilter(&EncoderL,Velocity);
        Last_Velocity_L=Velocity;
    }
    else
    {
        MT6701_Get_Sum_Angle(&Now_SAngle_R,Dir);
        Velocity=(Now_SAngle_R-Last_SAngle_R)*dt_reciprocal;
        Last_SAngle_R=Now_SAngle_R;
//        LowPassFliter(0,&Velocity,Last_Velocity_R);
        Velocity = kalmanFilter(&EncoderR,Velocity);
        Last_Velocity_R=Velocity;
    }

    return Velocity;
}

float MT6701_Get_Vel(float Now_Angle,uint16_t dt_reciprocal,uint8_t Dir)
{
    static float Last_Velocity_L=0,Last_Velocity_R=0;
    static float Last_Angle_L = 0, Last_Angle_R = 0;
    float Velocity = 0;
    static KFP EncoderL={0,0,0,0,0.001,0.12},EncoderR={0,0,0,0,0.001,0.12};

    while(Now_Angle >= 360)Now_Angle -= 360;
    while(Now_Angle < 0)Now_Angle += 360;

    if(!Dir)
    {
        if((Now_Angle - Last_Angle_L) > 180)Velocity = (Now_Angle - Last_Angle_L - 360) * dt_reciprocal;
        else if((Now_Angle - Last_Angle_L) < -180)Velocity = (Now_Angle - Last_Angle_L + 360) * dt_reciprocal;
        else Velocity = (Now_Angle - Last_Angle_L) * dt_reciprocal;  //计算速度
        Last_Angle_L = Now_Angle;

        LowPassFliter(30,&Velocity,Last_Velocity_L);            //滤波
        Velocity = kalmanFilter(&EncoderL,Velocity);
        Last_Velocity_L=Velocity;

        return Velocity;
    }
    else
    {
        if((Now_Angle - Last_Angle_R) > 180)Velocity = (Now_Angle - Last_Angle_R - 360) * dt_reciprocal;
        else if((Now_Angle - Last_Angle_R) < -180)Velocity = (Now_Angle - Last_Angle_R + 360) * dt_reciprocal;
        else Velocity = (Now_Angle - Last_Angle_R) * dt_reciprocal;  //计算速度
        Last_Angle_R = Now_Angle;

        LowPassFliter(30,&Velocity,Last_Velocity_R);
        Velocity = kalmanFilter(&EncoderR,Velocity);
        Last_Velocity_R=Velocity;

        return Velocity;
    }
    return 0;
}

void MT6701_init(void)
{
    spi_init(ENCODERA_SPI, SPI_MODE1, ENCODER_BAUD, ENCODERA_SCL, ENCODERA_MOSI, ENCODERA_MISO, ENCODERA_CS);
    spi_init(ENCODERB_SPI, SPI_MODE1, ENCODER_BAUD, ENCODERB_SCL, ENCODERB_MOSI, ENCODERB_MISO, ENCODERB_CS);
    MT6701_Get_Absolute_Angle(&Now_Angle_L,0);
    MT6701_Get_Absolute_Angle(&Now_Angle_R,1);
}


