#ifndef __IMAGE_ELEMENTS_H
#define __IMAGE_ELEMENTS_H

#include "Image_Main.h"

uint8_t decide_straight_line(uint8_t Start_row,uint8_t End_Row, uint8_t dir,float* K);  //≈–∂œ÷±œﬂ
void cross_recognize(void);                                     //≈–∂œ Æ◊÷
void ring_recognize(void);                                      //≈–∂œ‘≤ª∑
void Barrier_Recognize(void);                                   //≈–∂œ¬∑’œ
void single_bridge_recognize(void);                             //≈–∂œµ•±ﬂ«≈
void block_recognize(void);                                     //≈–∂œ∫·∂œ
void zebra_line_recognize(const uint8_t Row_Start, const uint8_t Row_End);        //≈–∂œ∞ﬂ¬Ìœﬂ


#endif
