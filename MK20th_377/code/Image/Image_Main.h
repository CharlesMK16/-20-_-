#ifndef __IMAGE_MAIN_H
#define __IMAGE_MAIN_H

#include "MyDevice.h"
#include "Image_Basic.h"
#include "Image_Elements.h"
#include "Image_Adding.h"

#define IMG_GREY_RUN_CORE           1
#define IMG_GREY_SHOW_RUN_CORE           1                  //多核系统使用，暂时不管

extern uint8_t left_straight_line;
extern uint8_t right_straight_line;

extern uint8_t left_ring;
extern uint8_t right_ring;

extern uint8_t crossflag;
extern uint8_t blockflag;
extern uint8_t ramp_flag;
extern uint8_t singleflag;
extern uint8_t zebra_flag;

extern float Jump_Dis;

void imageGrey_process(void);
void image_init(void);

#endif
