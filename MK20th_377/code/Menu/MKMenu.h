#ifndef MYMENU_H
#define MYMENU_H
#include "MyDevice.h"

#define MENU_MAX_ROW 7

#define Key1_Status !gpio_get_level(Key_1)
#define Key2_Status !gpio_get_level(Key_2)
#define Key3_Status !gpio_get_level(Key_3)
#define Key4_Status !gpio_get_level(Key_4)
#define Key5_Status !gpio_get_level(Key_5)

#define StableMode  gpio_get_level(Switch1)
#define AdjustableMode  !gpio_get_level(Switch1)

#define Turn_Page 0
#define Balance_Page 1
#define Velocity_Page 2
#define GearBox_Page 3
#define Camera_Page 4
#define Element_Page 5

void MKMenu(void);
boolean Change_Num(float* Origin_Num);
void Menu_Init(void);

#endif

