#ifndef __IMAGE_ELEMENTS_H
#define __IMAGE_ELEMENTS_H

#include "Image_Main.h"

uint8_t decide_straight_line(uint8_t row,uint8_t dir);                //ÅÐ¶ÏÖ±µÀ
void cross_recognize(void);                                     //ÅÐ¶ÏÊ®×Ö
void ring_recognize(void);                                      //ÅÐ¶ÏÔ²»·
void single_bridge_recognize(void);                             //ÅÐ¶Ïµ¥±ßÇÅ
void block_recognize(void);                                     //ÅÐ¶Ïºá¶Ï
uint8_t zebra_line_recognize(uint8_t Row_Start, uint8_t Row_End, uint8_t Cmp_Width);        //ÅÐ¶Ï°ßÂíÏß


#endif
