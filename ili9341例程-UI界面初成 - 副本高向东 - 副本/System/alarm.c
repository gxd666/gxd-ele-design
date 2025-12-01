#include "stm32f10x.h"
#include "GUI.h"
#include "lcd.h"
#include "delay.h"
#include "ds1302.h"
#include "Serial.h"
#include "../ds1302hardware/Key.h" 

uint8_t alarm[6][5]={
	
	{0,0,0,0,0},
	{0,0,0,0,0},
	{0,0,0,0,0},
	{0,0,0,0,0},
	{0,0,0,0,0},
	{1,0,0,0,0}	

};
uint16_t alarm_state[5]={0,0,0,0,0};

u16 alarm_time=0;


void alarm_up(u8 mode);	//闹铃响
void alarm_down(void);  //闹铃关

void alarm_set(u8 day,u8 hour,u8 min,u8 second,u8 which)
{
	if (which > 4) return;
	else
	{
		//if (data>31) return;
		if (hour>23) return;
		if (min>59) return;
		if (second>59) return;
		
		alarm[which][0]=1;
		alarm[which][1]=day;  //星期
		alarm[which][2]=hour;
		alarm[which][3]=min;
		alarm[which][4]=second;
		
		for (int i=0;i<5;i++)
		{
			if (alarm[i][0]==1)
			{
				if((alarm[i][1]==0)&&(alarm[i][2]==0)&&(alarm[i][3]==0)&&(alarm[i][4]==0))
				{
					alarm[i][0]=0;
				}
			}
		}
	}
}


void alarm_up(u8 mode)
{
	if (mode == 1) 
	{	
		
		uint8_t checksum;    // 校验和
		Show_Str(48,150, BLUE, YELLOW,"闹铃响了",32,0);
		Serial_SendByte(0XAA); // 起始码
		Serial_SendByte(0X07); // 指定曲目播放命令
		Serial_SendByte(0X02); // 数据长度为2字节
		Serial_SendByte(0X00); // 曲目号高字节
		Serial_SendByte(0X19); // 曲目号低字节
	
		// 计算校验和
		checksum = 0XAA + 0X07 + 0X02 + 0X00 + 0X19;
		Serial_SendByte(checksum); // 校验和
		delay_ms(5);
		
		
		
	}
	else 
	{
		Show_Str(48,150, BLUE, YELLOW,"计时响了",32,0);
		
	}
	
}

void alarm_down(void)
{
	LCD_Fill(0,150,300,182,YELLOW);
}

void alarm_open(u8 which)
{
	alarm[which][0] = 1;
}

void alarm_close(u8 which)
{
	alarm[which][0] = 0;
}

void alarm_check(void)
{
	for (int i=0;i<6;i++)
		{
			if (alarm[i][0]==1)
			{
				if (alarm[i][2]==TimeData.hour)
				{
					if (alarm[i][3]==TimeData.minute)
					{
						if (alarm[i][4]==TimeData.second)
						{
							if (i==5) alarm_up(0);
							else alarm_up(1);
							alarm_time=60; //约对应为12秒
							delay_ms(999);
						}
					}
				}
			}
		}
	if (alarm_time>0) alarm_time --;
	if (alarm_time==1) alarm_down();
}

void add_chorn(u8 hour,u8 min,u8 second)
{
	DS1302_read_realTime();
	alarm[5][2] = (hour+TimeData.hour+((min+TimeData.minute) / 60)) % 24;
	alarm[5][3] = (min+TimeData.minute +((second+TimeData.second) / 60)) % 60;
	alarm[5][3] = (second+TimeData.second) % 60;
}
//闹钟设置功能*****************************************************************************
//key_value	==1 key7 pressed 进入设置界面,切换小时/分钟/秒
//key_value	==2 key5 pressed ++
//key_value	==3 key3 pressed --
//key_value	==4 key1 pressed 退出设置界面
void alarm_setting(void)
{	
	// 设定模式标记：0=正常模式，1=设时，2=设分，3=设秒
	
}

		
