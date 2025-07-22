#include "MKMenu.h"

//定义菜单中功能项的类型
#define TYPE_SUBMENU 101  //具有子菜单的菜单项
#define TYPE_PARAM   102  //参数项（用于执行参数设置）

//定义菜单
typedef struct menu
{
	uint8_t num;        //当前菜单功能项总数
	char * label;       //功能项标题
	uint8_t type;       //当前功能项的类型
	struct menu *next;  //下一级菜单
	struct menu *prev;  //上一级菜单
    float* Origin_Num;  //关联参数
} Menu;

uint8_t Menu_Flag=1;
//结构体初始化//菜单定义,在这里将每一个菜单的关联设置好Menu

extern Menu Menu1_1[6];
extern Menu Menu2_1[6];
extern Menu Menu2_2[4];
extern Menu Menu2_3[5];
extern Menu Menu2_4[6];
extern Menu Menu2_5[6];
extern Menu Menu2_6[6];

Menu Menu1_1[6] = // 第1级 主菜单
{
	{6, "Turn", TYPE_SUBMENU, Menu2_1, NULL, NULL},
	{6, "Balance", TYPE_SUBMENU, Menu2_2, NULL, NULL},
    {6, "Velocity", TYPE_SUBMENU, Menu2_3, NULL, NULL},
	{6, "GearBox", TYPE_SUBMENU, Menu2_4, NULL, NULL},
	{6, "Camera", TYPE_SUBMENU, Menu2_5, NULL, NULL},
    {6, "Elements", TYPE_SUBMENU, Menu2_6, NULL, NULL},
};
Menu Menu2_1[6] =  // 第2级 转向PID菜单
{
    {6, "Kp_Turn", TYPE_PARAM, NULL, Menu1_1, &s_Kp4},
    {6, "Kp2_Turn", TYPE_PARAM, NULL, Menu1_1, &s_Kpp4},
    {6, "Kd_Gyro", TYPE_PARAM, NULL, Menu1_1, &s_KdG},
    {6, "Kp_Marc", TYPE_PARAM, NULL, Menu1_1, &s_KpMarc},
    {6, "Kp_GyroZ", TYPE_PARAM, NULL, Menu1_1, &s_Kp5},
    {6, "Ki_GyroZ", TYPE_PARAM, NULL, Menu1_1, &s_Ki5},

};
Menu Menu2_2[4] =  // 第2级 直立环PID菜单
{
    {4, "Kp_Gyro", TYPE_PARAM, NULL, Menu1_1, &s_Kp0},
    {4, "Kd_Gyro", TYPE_PARAM, NULL, Menu1_1, &s_Kd0},
    {4, "Kp_Pitch", TYPE_PARAM, NULL, Menu1_1, &s_Kp1},
    {4, "Kd_Pitch", TYPE_PARAM, NULL, Menu1_1, &s_Kd1},
};
Menu Menu2_3[5] =  // 第2级 速度环PID菜单
{
    {5, "Kp_Acc", TYPE_PARAM, NULL, Menu1_1, &s_Kp2},
    {5, "Kd_Acc", TYPE_PARAM, NULL, Menu1_1, &s_Kd2},
    {5, "Kp_Vel", TYPE_PARAM, NULL, Menu1_1, &s_Kp3},
    {5, "Ki_Vel", TYPE_PARAM, NULL, Menu1_1, &s_Ki3},
    {5, "Kd_Vel", TYPE_PARAM, NULL, Menu1_1, &s_Kd3},
};
Menu Menu2_4[6] =  // 第2级 速度决策菜单
{
    {6, "Speed", TYPE_PARAM, NULL, Menu1_1, &Target},
    {6, "Up_K", TYPE_PARAM, NULL, Menu1_1, &Up_K},
    {6, "Down_K", TYPE_PARAM, NULL, Menu1_1, &Down_K},
    {6, "Up_Area", TYPE_PARAM, NULL, Menu1_1, &Area_Up},
    {6, "Down_Area", TYPE_PARAM, NULL, Menu1_1, &Area_Down},
    {6, "K_Push", TYPE_PARAM, NULL, Menu1_1, &K_Push},
};
Menu Menu2_5[6] =  // 第2级 摄像头菜单
{
    {6, "K_Sight", TYPE_PARAM, NULL, Menu1_1, &offset_point_coefficient},
    {6, "Bias_Up", TYPE_PARAM, NULL, Menu1_1, &Bias_Up},
    {6, "Bias_Down", TYPE_PARAM, NULL, Menu1_1, &Bias_Down},
    {6, "Exposure", TYPE_PARAM, NULL, Menu1_1, &Exp_Time},
    {6, "Barrier_Gain", TYPE_PARAM, NULL, Menu1_1, &Barrier_Gain},
    {6, "Block_Gain", TYPE_PARAM, NULL, Menu1_1, &Block_Gain},
};
Menu Menu2_6[6] =  // 第2级 特殊元素菜单
{
    {6, "Single_Dis", TYPE_PARAM, NULL, Menu1_1, &Single_Dis},
    {6, "Kp_Roll", TYPE_PARAM, NULL, Menu1_1, &s_KpS},
    {6, "Ki_Roll", TYPE_PARAM, NULL, Menu1_1, &s_KiS},
    {6, "Kp_Jump", TYPE_PARAM, NULL, Menu1_1, &s_KpJ},
    {6, "Single_V", TYPE_PARAM, NULL, Menu1_1, &single_Velocity},
    {6, "Single_H", TYPE_PARAM, NULL, Menu1_1, &Single_Height},
};

int32_t IntPow(int16_t Num, uint8_t PowTimes)
{
    int32_t Result = 1;
    for(uint8_t i = 0; i<PowTimes; i++)
    {
        Result *=  Num;
    }
    return Result;
}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     上拉按键消抖
// 参数说明     按键对应引脚 gpio_pin_enum中的枚举
// 返回参数     void
// 使用示例     Key_ShakeOff(P11_3)
// 备注信息     只有上拉的可以用喔
//-------------------------------------------------------------------------------------------------------------------
void Key_ShakeOff(gpio_pin_enum Key_Num)
{
    system_delay_ms(5);
    while (!gpio_get_level(Key_Num));
    system_delay_ms(5);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     从Flash读取数据
// 参数说明     Flash的页数 要填入数据的子目录
// 返回参数     void
// 使用示例     Data_Read(0,Menu2_Motor);
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
void Data_Read(uint8 Read_Page,Menu* Write_Menu)
{
    flash_read_page_to_buffer(0, Read_Page);                                                      //将flash数据放入缓冲区
    for(uint8_t i=0;i<Write_Menu[0].num;i++)
    {
        if(flash_union_buffer[i].float_type != flash_union_buffer[i].float_type)
            flash_union_buffer[i].float_type = 0;
        else if(flash_union_buffer[i].float_type > 999)flash_union_buffer[i].float_type = 999;
        else if(flash_union_buffer[i].float_type < 0)   flash_union_buffer[i].float_type = 0;       //数据判断限制幅，防止超出量程或出现非数

        *(Write_Menu[i].Origin_Num)=flash_union_buffer[i].float_type;                             //从缓冲区将参数放入各个变量
    }
    flash_buffer_clear();                                                                         //清除缓冲区
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     向Flash写入数据
// 参数说明     Flash的页数 要读取数据的子目录
// 返回参数     void
// 使用示例     Data_Write(0,Menu2_Motor);
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
void Data_Write(uint8 Write_Page,Menu* Read_Menu)
{
    for(uint8_t i=0;i<Read_Menu[0].num;i++)
    {
        flash_union_buffer[i].float_type=*(Read_Menu[i].Origin_Num);                            //从变量放入缓冲区
    }
    if(flash_check(0, Write_Page))flash_erase_page(0, Write_Page);                              //有数据则擦除
    if(!flash_check(0, Write_Page))flash_write_page_from_buffer(0, Write_Page);                 //没数据则写入
    flash_buffer_clear();                                                                       //清除缓冲区
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     当前菜单显示
// 参数说明     子目录地址 目录索引
// 返回参数     void
// 使用示例     DispCrtMenu(TestMenu,&index);
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
void DispCrtMenu(Menu* cur_item , int8_t* item_index)//绘制当前菜单项
{
	uint8_t menu_num = cur_item[0].num;//获取当前菜单的项目数量
	uint8_t i, num = menu_num>MENU_MAX_ROW ? MENU_MAX_ROW : menu_num;//绘制数量不能超过每一屏的最大绘制数量
	if(*item_index>=MENU_MAX_ROW || *item_index>=menu_num || *item_index<0)//菜单项上下选择是否越界
	{ 
		if(*item_index < 0)  //此情况为 item_index=0 再按上键
		{
			*item_index = menu_num - 1;   //循环，回到最后一个功能索引值
		}
		else if(*item_index >= menu_num)  //此情况为到达最下面一个功能索引值
		{
			*item_index = 0;  //循环，回到第一个功能索引值
		}
		if(*item_index >= MENU_MAX_ROW)
		{
			*item_index = 0;
		}
	}
	
	if(cur_item->prev!=NULL)//处于二级菜单
    {
	    for (i=0; i<num; i++)
        {
            ips200_show_string(8,120+16*i,(cur_item+i)->label);//画二级菜单中的选项
        }
	    ips200_show_char(0,120+*item_index*16,'+');
	    num = cur_item->prev->num>MENU_MAX_ROW ? MENU_MAX_ROW : cur_item->prev->num;//获取父级总数
	    for (i=0; i<num; i++)
	    {
	        ips200_show_string(8,16*i,(cur_item->prev+i)->label);//画一级菜单中的选项
	    }
    }
	else//处于一级菜单
	{
	    for(i=0; i<num; i++)
	    {
	        ips200_show_string(8,16*i,(cur_item+i)->label);//画一级菜单中的选项
	    }
	    ips200_show_char(0,*item_index*16,'+');
        num = cur_item->next->num>MENU_MAX_ROW ? MENU_MAX_ROW : (cur_item+*item_index)->next->num;//获取子级总数
        for (i=0; i<num; i++)
        {
            ips200_show_string(8,120+16*i,((cur_item+*item_index)->next+i)->label);//画二级菜单中的选项
        }
	}
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     起跑菜单显示
// 参数说明     void
// 返回参数     void
// 使用示例     StartInfo_Menu();
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
void StartInfo_Menu()
{
    static uint8_t Index = 1,StartMenuFlag = 0,NumChangeFlag = 0;
    static uint8_t Last_Flag[7] = {0};
    int8_t index_temp = 0;

    switch(StartMenuFlag)                     //进入还没起跑
    {
        case 0:
            if(Start_Flag == 1)StartMenuFlag += 1;
            break;
        case 1:
            ips200_show_string(10, 40, "Save Data Only");
            ips200_show_string(10, 80, "Start Racing");
            ips200_show_string(10, 120, "Save & Start");

            ips200_show_char(0, Index * 40, '+');

            if (Key1_Status)//上
            {
                Key_ShakeOff(Key_1);
                Index -= 1;
                Index = Index < 1 ? 3 : Index;
                ips200_clear();
            }
            else if(Key2_Status)//下
            {
                Key_ShakeOff(Key_2);
                Index += 1;
                Index = Index > 3 ? 1 : Index;
                ips200_clear();
            }
            else if(Key3_Status)//左
            {
                Key_ShakeOff(Key_3);
                StartMenuFlag = 0;
                Start_Flag = 0;
                Menu_Flag = 1;      //退出起跑准备，回到菜单
                ips200_clear();
                DispCrtMenu(Menu1_1,&index_temp);
            }
            else if(Key4_Status)//右
            {
                Key_ShakeOff(Key_4);
                ips200_clear();
                switch(Index)
                {
                    case 1:
                        if(AdjustableMode)
                        {
                            Data_Write(Turn_Page,Menu2_1);
                            Data_Write(Balance_Page,Menu2_2);
                            Data_Write(Velocity_Page,Menu2_3);
                            Data_Write(GearBox_Page,Menu2_4);
                            Data_Write(Camera_Page,Menu2_5);
                            Data_Write(Element_Page,Menu2_6);

                            ips200_show_string(0,0,"Data had been saved");
                        }
                        else
                        {
                            ips200_show_string(0,0,"No Flash Mode");
                        }
                        break;
                    case 2:

                        StartMenuFlag += 1;                 //五盏红灯全部熄灭，灯灭起跑！
                        break;
                    case 3:
                        if(AdjustableMode)
                        {
                            Data_Write(Turn_Page,Menu2_1);
                            Data_Write(Balance_Page,Menu2_2);
                            Data_Write(Velocity_Page,Menu2_3);
                            Data_Write(GearBox_Page,Menu2_4);
                            Data_Write(Camera_Page,Menu2_5);
                            Data_Write(Element_Page,Menu2_6);

                            ips200_show_string(0,0,"Data had been saved");
                        }
                        else
                        {
                            ips200_show_string(0,0,"No Flash Mode");
                        }

                        StartMenuFlag += 1;
                        break;
                    default:
                        break;
                }
            }
        break;
    case 2:
        ips200_show_string(0, 20, "RingLeft:");
        ips200_show_string(0, 40, "RingRight:");
        ips200_show_string(0, 60, "Cross:");
        ips200_show_string(0, 80, "Ramp:");
        ips200_show_string(0, 100, "Block:");
        ips200_show_string(0, 120, "SingleBridge:");
        ips200_show_string(0, 140, "Zebra:");

        ips200_show_uint(240, 20, left_ring, 2);
        ips200_show_uint(240, 40, right_ring, 2);
        ips200_show_uint(240, 60, crossflag, 2);
        ips200_show_uint(240, 80, ramp_flag, 2);
        ips200_show_uint(240, 100, blockflag, 2);
        ips200_show_uint(240, 120, singleflag, 2);
        ips200_show_uint(240, 140, zebra_flag, 2);

        Last_Flag[0] = left_ring;
        Last_Flag[1] = right_ring;
        Last_Flag[2] = crossflag;
        Last_Flag[3] = ramp_flag;
        Last_Flag[4] = blockflag;
        Last_Flag[5] = singleflag;
        Last_Flag[6] = zebra_flag;

        StartMenuFlag += 1;
        break;
    case 3:
        system_delay_ms(800);                                  //哈哈，想不到吧，我也用了delay，delay太香了
        StartMenuFlag += 1;

        left_ring = 0;                                          //标志位置零，你也不想起步就跳吧
        right_ring = 0;
        crossflag = 0;
        ramp_flag = 0;
        blockflag = 0;
        singleflag = 0;
        zebra_flag = 0;

        Start_Flag = 2;
        break;
    case 4:
        if(Last_Flag[0] != left_ring || Last_Flag[1] != right_ring || Last_Flag[2] != crossflag
                || Last_Flag[3] != ramp_flag || Last_Flag[4] != blockflag
                || Last_Flag[5] != singleflag || Last_Flag[6] != zebra_flag)
            NumChangeFlag = 1;                                  //判断数据是否改变

        if(NumChangeFlag)                                       //如果改变则再次显示一次
        {
            NumChangeFlag = 0;
            ips200_show_uint(240, 20, left_ring, 2);
            ips200_show_uint(240, 40, right_ring, 2);
            ips200_show_uint(240, 60, crossflag, 2);
            ips200_show_uint(240, 80, ramp_flag, 2);
            ips200_show_uint(240, 100, blockflag, 2);
            ips200_show_uint(240, 120, singleflag, 2);
            ips200_show_uint(240, 140, zebra_flag, 2);
        }

        Last_Flag[0] = left_ring;                              //更新数据
        Last_Flag[1] = right_ring;
        Last_Flag[2] = crossflag;
        Last_Flag[3] = ramp_flag;
        Last_Flag[4] = blockflag;
        Last_Flag[5] = singleflag;
        Last_Flag[6] = zebra_flag;

        if(Key3_Status)
        {
            Key_ShakeOff(Key_3);
            ips200_clear();
            DispCrtMenu(Menu1_1,&index_temp);
            StartMenuFlag = 0;
            Start_Flag = 0;
            Menu_Flag = 1;
        }
        break;
    default:
        break;
    }




}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     按键扫描
// 参数说明     当前子菜单的地址的地址 索引
// 返回参数     void
// 使用示例     Get_KeyStatus(&TestMenu,&index);
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
uint8_t Get_KeyStatus(Menu** cur_item , int8_t* index)
{
    if(Menu_Flag)
    {
        if(*index>=20||*index<=-20)*index=0;

        if (Key1_Status&&!Start_Flag)//上
        {
            Key_ShakeOff(Key_1);
            *index-=1;
            ips200_clear();
            return 1;
        }
        else if(Key2_Status&&!Start_Flag)//下
        {
            Key_ShakeOff(Key_2);
            *index+=1;
            ips200_clear();
            return 1;
        }

        if(Key3_Status)//返回
        {
            Key_ShakeOff(Key_3);
            ips200_clear();
            if((*cur_item)->prev!=NULL)
            {
                *cur_item = (*cur_item+*index)->prev;
                *index=0;
            }
            else
            {
                Start_Flag = 1;
                Menu_Flag = 0;
            }
            return 1;
        }
        else if(Key4_Status&&!Start_Flag)//进入
        {
            Key_ShakeOff(Key_4);
            if((*cur_item+*index)->type==TYPE_SUBMENU)
            {
                *cur_item=(*cur_item+*index)->next;
                *index=0;
                ips200_clear();
            }
            else
            {
                if((*cur_item+*index)->Origin_Num!=NULL)
                {
                    ips200_show_float(132,156,*((*cur_item+*index)->Origin_Num) + 0.001,3,2);
                    Menu_Flag = 0;
                }
                else ips200_show_string(132,120,"ERROR");
            }
            return 1;
        }
        if(Key5_Status)
        {
            Key_ShakeOff(Key_5);
            ips200_clear();
            if(Start_Flag==1)Start_Flag=2;
            return 1;
        }
        return 0;
    }
    else if(!Start_Flag)Change_Num((*cur_item+*index)->Origin_Num);     //不在起跑界面就是改值
    else
    {
        *index = 0;
    }

    return 1;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     改值函数
// 参数说明     原参数地址
// 返回参数     void
// 使用示例     Change_Num((*cur_item+*index)->Origin_Num);
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
boolean Change_Num(float* Origin_Num)
{
    static boolean Path_Change_Flag = 1;    //位数变化标志位
    static boolean Value_Change_Flag = 1;   //值变化标志位
    static uint8_t Path=0;//0-3对应10，1，0.1，0.01
    float Temp = 0;         //解决浮点数精度丢失问题

    if(Key4_Status)
    {
        Key_ShakeOff(Key_4);
        Path+=1;
        Path%=4;
        Path_Change_Flag = 1;
    }
    else if(Key1_Status)
    {
        Key_ShakeOff(Key_1);
        Temp = *Origin_Num;
        Temp = 100 * Temp + IntPow(10,3-Path);
        Temp = roundf(Temp)/100.0;

        Temp = Temp < 1000 ? Temp : 999.99;
        *Origin_Num = Temp;

        Value_Change_Flag = 1;
    }
    else if(Key2_Status)
    {
        Key_ShakeOff(Key_2);
        Temp = *Origin_Num;
        Temp = 100 * Temp - IntPow(10,3-Path);
        Temp = roundf(Temp)/100.0;                      //解决float丢失精度问题，只能保证数据正确，不能保证显示正确

        Temp = Temp > 0 ? Temp : 0;
        *Origin_Num = Temp;

        Value_Change_Flag = 1;
    }
    else if(Key3_Status)
    {
        Key_ShakeOff(Key_3);
        ips200_clear();
        Path = 0;
        Menu_Flag=1;
        Path_Change_Flag = 1;           //保证下次进入显示位数
        Value_Change_Flag = 1;          //保证下次进入显示当前值
        return 0;
    }
    flash_union_buffer[0].float_type=*Origin_Num;       //放入缓冲区

    if(Value_Change_Flag)
    {
        ips200_show_string(132, 172, "Last_Data");
        ips200_set_color(RGB565_BLACK, RGB565_YELLOW);
        ips200_show_string(132, 188, "Now_Data");
        ips200_set_color(RGB565_BLACK, RGB565_WHITE);
        ips200_show_float (132, 204,*Origin_Num+0.001,3,2); //显示当前数据，解决显示上浮点数丢失问题，且不影响正常数据
        Value_Change_Flag = 0;
    }
    if(Path_Change_Flag)                                //位数有变，开始显示
    {
        switch (Path)
        {
            case 0:
                ips200_show_string(200+8*1,204," B.C D");
                ips200_set_color(RGB565_WHITE, RGB565_RED);
                ips200_show_string(200+8*0,204,"A");
                ips200_set_color(RGB565_BLACK, RGB565_WHITE);
                break;
            case 1:
                ips200_show_string(200+8*0,204,"A ");
                ips200_set_color(RGB565_WHITE, RGB565_RED);
                ips200_show_string(200+8*2,204,"B");
                ips200_set_color(RGB565_BLACK, RGB565_WHITE);
                ips200_show_string(200+8*3,204,".C D");
                break;
            case 2:
                ips200_show_string(200+8*0,204,"A B. ");
                ips200_set_color(RGB565_WHITE, RGB565_RED);
                ips200_show_string(200+8*4,204,"C");
                ips200_set_color(RGB565_BLACK, RGB565_WHITE);
                ips200_show_string(200+8*5,204," D");
                break;
            case 3:
                ips200_show_string(200+8*0,204,"A B.C ");
                ips200_set_color(RGB565_WHITE, RGB565_RED);
                ips200_show_string(200+8*6,204,"D");
                ips200_set_color(RGB565_BLACK, RGB565_WHITE);
                break;
            default:
                break;
        }
        Path_Change_Flag = 0;
    }
    return 1;
}

void MKMenu(void)
{
    static int8_t index = 0;
    static Menu* NowMenu = Menu1_1;
    uint8_t KeyFlag = 0;
    KeyFlag=Get_KeyStatus(&NowMenu,&index);
    StartInfo_Menu();                                              //起跑界面
    if(!Start_Flag&&KeyFlag)DispCrtMenu(NowMenu,&index);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     菜单初始化
// 参数说明     void
// 返回参数     void
// 使用示例     Menu_Init()
// 备注信息     初始化按键，根据拨码开关选择是否要从flash读取数据
//-------------------------------------------------------------------------------------------------------------------
void Menu_Init()
{
    int8_t index_temp=0;
    float Temp = 0;
    int32_t Temp_int = 0;
    /*按键初始化*/
    gpio_init(Key_1,GPI,1,GPI_PULL_UP);
    gpio_init(Key_2,GPI,1,GPI_PULL_UP);
    gpio_init(Key_3,GPI,1,GPI_PULL_UP);
    gpio_init(Key_4,GPI,1,GPI_PULL_UP);
    gpio_init(Key_5,GPI,1,GPI_PULL_UP);

    gpio_init(Switch1,GPI,1,GPI_PULL_UP);
    gpio_init(Switch2,GPI,1,GPI_PULL_UP);

    if(AdjustableMode)
    {
        Data_Read(Turn_Page,Menu2_1);
        Data_Read(Balance_Page,Menu2_2);
        Data_Read(Velocity_Page,Menu2_3);
        Data_Read(GearBox_Page,Menu2_4);
        Data_Read(Camera_Page,Menu2_5);
        Data_Read(Element_Page,Menu2_6);
        for(uint8_t i = 0; i < Menu1_1[0].num; i++)
        {
            for(uint8_t j = 0;j < Menu1_1[i].next->num; j++)
            {
                Temp = *(Menu1_1[i].next[j].Origin_Num);
                Temp = Temp > 999  ? 999 : Temp;
                Temp = Temp < 0    ? 0   : Temp;                     //变量限幅，防止参数过大

                Temp_int = (int32_t)(Temp * 100);
                Temp = Temp_int / 100.0;                             //去除小数点两位后的所有数据，防止随机误差

                *(Menu1_1[i].next[j].Origin_Num) = Temp;
            }
        }
    }
    DispCrtMenu(Menu1_1,&index_temp);
}

