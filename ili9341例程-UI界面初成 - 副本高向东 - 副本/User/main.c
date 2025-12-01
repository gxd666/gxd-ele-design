#include "delay.h"
#include "sys.h"
#include "lcd.h"
#include "gui.h"
#include "test.h"
#include "PWM.h"
#include "ds1302.h"
#include "Serial.h"
#include "DHT11.h"
#include "LightSensor.h"
#include "../ds1302hardware/Key.h"
#include "alarm.h"

// 播放整点语音


int main(void)
{	


	SystemInit();//初始化RCC 设置系统主频为72MHZ
	delay_init(72);	     //延时初始化
	LCD_Init();	   //液晶屏初始化
	PWM_Init();
	DS1302_GPIO_Init();	
	DS1302_Init();	
	Serial_Init();
  //循环测试
		while(1)
		{
	DS1302_read_realTime();    //读取此时时刻
		//main_test(); 		//测试主界面
		//Test_Color();  		//简单刷屏填充测试
		//Test_FillRec();		//GUI矩形绘图测试
		//Test_Circle(); 		//GUI画圆测试
		//Test_Triangle();    //GUI三角形绘图测试
	
	English_Font_test();//英文字体示例测试
		
	
	
	
	English_Font_test();//英文字体示例测试
		//Rotate_Test();   //旋转显示测试
		//Light_Test();

		}
}

