#ifndef __IMAGE_ELEMENTS_H
#define __IMAGE_ELEMENTS_H

#include "Image_Main.h"

uint8_t decide_straight_line(uint8_t Start_row,uint8_t End_Row, uint8_t dir,float* K);  //ÅÐ¶ÏÖ±Ïß
void cross_recognize(void);                                     //ÅÐ¶ÏÊ®×Ö
void ring_recognize(void);                                      //ÅÐ¶ÏÔ²»·
void single_bridge_recognize(void);                             //ÅÐ¶Ïµ¥±ßÇÅ
void block_recognize(void);                                     //ÅÐ¶Ïºá¶Ï
void zebra_line_recognize(const uint8_t Row_Start, const uint8_t Row_End);        //ÅÐ¶Ï°ßÂíÏß


#endif
