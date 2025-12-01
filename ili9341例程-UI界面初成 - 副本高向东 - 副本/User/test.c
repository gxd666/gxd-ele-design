#include "lcd.h"
#include "delay.h"
#include "gui.h"
#include "test.h"
#include "key.h" 
#include "led.h"
#include "pic.h"
#include "PWM.h"
#include "ds1302.h"
#include "stdio.h"
#include  "Serial.h"
#include  "DHT11.h"
#include "LightSensor.h"
#include "../ds1302hardware/Key.h"
#include "alarm.h"
// 定义亮度模式（全局变量，初始为自动调节）
uint8_t brightness_mode = 0; // 0:自动, 1:亮度1, 2:亮度2, 3:亮度3

//========================variable==========================//
u16 ColorTab[5]={RED,GREEN,BLUE,YELLOW,BRED};//定义颜色数组

	void Founction11(void);  // 与函数定义的返回值、参数完全一致
	void Founction22(void);
		void Founction33(void);
		void Founction44(void);
	uint8_t Founction55(void);
		uint8_t  Founction66(void);


//=====================end of variable======================//

/*****************************************************************************
 * @name       :void DrawTestPage(u8 *str)
 * @date       :2018-08-09 
 * @function   :Drawing test interface
 * @parameters :str:the start address of the Chinese and English strings
 * @retvalue   :None
******************************************************************************/ 
void DrawTestPage(u8 *str)
{
//绘制固定栏up
LCD_Clear(WHITE);
LCD_Fill(0,0,lcddev.width,20,BLUE);
//绘制固定栏down
LCD_Fill(0,lcddev.height-20,lcddev.width,lcddev.height,BLUE);
POINT_COLOR=WHITE;
Gui_StrCenter(0,2,WHITE,BLUE,str,16,1);//居中显示
Gui_StrCenter(0,lcddev.height-18,WHITE,BLUE,"http://www.lcdwiki.com",16,1);//居中显示
//绘制测试区域
//LCD_Fill(0,20,lcddev.width,lcddev.height-20,WHITE);
}

/*****************************************************************************
 * @name       :void main_test(void)
 * @date       :2018-08-09 
 * @function   :Drawing the main Interface of the Comprehensive Test Program
 * @parameters :None
 * @retvalue   :None
******************************************************************************/
void main_test(void)
{
	DrawTestPage("全动电子综合测试程序");	
	Gui_StrCenter(0,30,RED,BLUE,"全动电子",16,1);//居中显示
	Gui_StrCenter(0,60,RED,BLUE,"综合测试程序",16,1);//居中显示	
	Gui_StrCenter(0,90,GREEN,BLUE,"2.8\" ILI9341 240X320",16,1);//居中显示
	Gui_StrCenter(0,120,BLUE,BLUE,"xiaoFeng@QDtech 2018-08-20",16,1);//居中显示
	delay_ms(1500);		
	delay_ms(1500);
}

/*****************************************************************************
 * @name       :void Test_Color(void)
 * @date       :2018-08-09 
 * @function   :Color fill test(white,black,red,green,blue)
 * @parameters :None
 * @retvalue   :None
******************************************************************************/
void Test_Color(void)
{
	//DrawTestPage("测试1:纯色填充测试");
	LCD_Fill(0,0,lcddev.width,lcddev.height,WHITE);
	Show_Str(20,30,BLUE,YELLOW,"BL Test",16,1);delay_ms(800);
	LCD_Fill(0,0,lcddev.width,lcddev.height,RED);
	Show_Str(20,30,BLUE,YELLOW,"RED ",16,1);delay_ms(800);
	LCD_Fill(0,0,lcddev.width,lcddev.height,GREEN);
	Show_Str(20,30,BLUE,YELLOW,"GREEN ",16,1);delay_ms(800);
	LCD_Fill(0,0,lcddev.width,lcddev.height,BLUE);
	Show_Str(20,30,RED,YELLOW,"BLUE ",16,1);delay_ms(800);
}

/*****************************************************************************
 * @name       :void Test_FillRec(void)
 * @date       :2018-08-09 
 * @function   :Rectangular display and fill test
								Display red,green,blue,yellow,pink rectangular boxes in turn,
								1500 milliseconds later,
								Fill the rectangle in red,green,blue,yellow and pink in turn
 * @parameters :None
 * @retvalue   :None
******************************************************************************/
void Test_FillRec(void)
{
	u8 i=0;
	DrawTestPage("测试2:GUI矩形填充测试");
	LCD_Fill(0,20,lcddev.width,lcddev.height-20,WHITE);
	for (i=0; i<5; i++) 
	{
		POINT_COLOR=ColorTab[i];
		LCD_DrawRectangle(lcddev.width/2-80+(i*15),lcddev.height/2-80+(i*15),lcddev.width/2-80+(i*15)+60,lcddev.height/2-80+(i*15)+60); 
	}
	delay_ms(1500);	
	LCD_Fill(0,20,lcddev.width,lcddev.height-20,WHITE); 
	for (i=0; i<5; i++) 
	{
		POINT_COLOR=ColorTab[i];
		LCD_DrawFillRectangle(lcddev.width/2-80+(i*15),lcddev.height/2-80+(i*15),lcddev.width/2-80+(i*15)+60,lcddev.height/2-80+(i*15)+60); 
	}
	delay_ms(1500);
}

/*****************************************************************************
 * @name       :void Test_Circle(void)
 * @date       :2018-08-09 
 * @function   :circular display and fill test
								Display red,green,blue,yellow,pink circular boxes in turn,
								1500 milliseconds later,
								Fill the circular in red,green,blue,yellow and pink in turn
 * @parameters :None
 * @retvalue   :None
******************************************************************************/
void Test_Circle(void)
{
	u8 i=0;
	DrawTestPage("测试3:GUI画圆填充测试");
	LCD_Fill(0,20,lcddev.width,lcddev.height-20,WHITE);
	for (i=0; i<5; i++)  
		gui_circle(lcddev.width/2-80+(i*25),lcddev.height/2-50+(i*25),ColorTab[i],30,0);
	delay_ms(1500);	
	LCD_Fill(0,20,lcddev.width,lcddev.height-20,WHITE); 
	for (i=0; i<5; i++) 
	  	gui_circle(lcddev.width/2-80+(i*25),lcddev.height/2-50+(i*25),ColorTab[i],30,1);
	delay_ms(1500);
}

/*****************************************************************************
 * @name       :void English_Font_test(void)
 * @date       :2018-08-09 
 * @function   :English display test
 * @parameters :None
 * @retvalue   :None
******************************************************************************/







void PlayHourVoice(uint8_t hour)
{
	uint8_t trackNumber; // 曲目号低字节
	uint8_t checksum;    // 校验和
	
	// 根据小时数确定曲目号
	trackNumber = (0x03 + hour)%24;
	
	// 发送语音模块命令帧
	if(trackNumber!=0)
	{
		Serial_SendByte(0XAA); // 起始码
		Serial_SendByte(0X07); // 指定曲目播放命令
		Serial_SendByte(0X02); // 数据长度为2字节
		Serial_SendByte(0X00); // 曲目号高字节
		Serial_SendByte(trackNumber); // 曲目号低字节
	
		// 计算校验和
		checksum = 0XAA + 0X07 + 0X02 + 0X00 + trackNumber;
		Serial_SendByte(checksum); // 校验和
		delay_ms(5);
	}
	else
	{
		Serial_SendByte(0XAA); // 起始码
		Serial_SendByte(0X07); // 指定曲目播放命令
		Serial_SendByte(0X02); // 数据长度为2字节
		Serial_SendByte(0X00); // 曲目号高字节
		Serial_SendByte(0X18); // 曲目号低字节
	
		// 计算校验和
		checksum = 0XAA + 0X07 + 0X02 + 0X00 + 0X18;
		Serial_SendByte(checksum); // 校验和
		delay_ms(5);
	}
}

// 整点检测函数
// 返回值: 1-检测到整点, 0-未检测到整点
uint8_t CheckHourlyChime(void)
{
	// 静态变量保持状态
	static uint8_t Clast_hour = 0;      // 上一小时
	static uint8_t Chour_reported = 0;  // 是否已报时标记
	static uint8_t Cdetection_count = 0; // 检测计数，提高可靠性
	
	// 小时变化时重置报时标记
	if (Clast_hour != TimeData.hour) {
		Clast_hour = TimeData.hour;
		Chour_reported = 0;
	}
	
	// 整点检测：当分钟和秒都为0且未报时时
	if (TimeData.minute == 0 && TimeData.second == 0 && !Chour_reported) {
		Cdetection_count++;
		// 连续检测5次，确保是稳定的00:00:00状态
		if (Cdetection_count >= 5) {
			Chour_reported = 1;
			Cdetection_count = 0;
			return 1; // 检测到整点
		}
	} else if (TimeData.second > 3) { // 秒超过3，重置计数
		Cdetection_count = 0;
	}
	
	return 0; // 未检测到整点
}

void English_Font_test(void)
{ 
  Key_Init();
	u8 temperature;  	    
	u8 humidity;
	DHT11_Init(); // 初始化DHT11传感
	
	Serial_Init();
	//设置一下OLED的方
	LCD_direction(3);
	
	// 初始化界面 - 只执行一次
	LCD_Clear(WHITE); // 清屏为白色
    
	// 绘制顶部标题栏
    LCD_Fill(0, 0, lcddev.width, 40, BLUE);
	Show_Str(88, 10, WHITE, BLUE, "智能电子闹钟", 24, 1);

   
	
	// 绘制时间显示区域背景
    LCD_Fill(10, 60, lcddev.width-10, 200, LIGHTGRAY);
	
	Show_Str(20, 70, BLACK , WHITE, "当前湿度:", 16, 1);
	Show_Str(160, 70, BLACK , WHITE, "当前温度:", 16, 1);
	// 绘制底部状态栏
    LCD_Fill(0, lcddev.height-30, lcddev.width, lcddev.height, BLUE);

		Show_Str(lcddev.width-180, lcddev.height-25, RED, BLUE, "菜单", 24, 1);
	
	// 设置时间显示区域的初始背景
	LCD_Fill(50, 100, lcddev.width-50, 140, WHITE);
    
	// 日期显示区域背景
	LCD_Fill(50, 160, lcddev.width-50, 195, WHITE);
    
	// 保存上一次的时间，用于判断是否需要更新
	static u8 last_hour = 25, last_minute = 61, last_second = 61;
	static u8 last_year = 100, last_month = 13, last_day = 32;
	
	//初始化光线传感器（只执行一次）
    LightSensor_Init();

	while(1)
	{
		DS1302_read_realTime(); // 读取时间
		// 调用整点检测函数
		if (CheckHourlyChime()) {
			PlayHourVoice(TimeData.hour); // 播放整点语音
		}
		
		// 只在时间变化时更新显示，避免频繁刷新整个屏幕
		if(TimeData.hour != last_hour || TimeData.minute != last_minute || TimeData.second != last_second)
		{
			// 先清除时间显示区域（只清除需要变化的部分）
			//LCD_Fill(50, 100, lcddev.width-50, 140, WHITE);
			
			// 显示时间
			u8 time_str[9];
			sprintf((char*)time_str, "%02d:%02d:%02d", TimeData.hour, TimeData.minute, TimeData.second);
			Show_Str(94, 105, BLACK, WHITE, time_str, 32, 0);
			
			// 更新上一次的时间
			last_hour = TimeData.hour;
			last_minute = TimeData.minute;
			last_second = TimeData.second;
		}
		
		// 只在日期变化时更新显示
		if(TimeData.year != last_year || TimeData.month != last_month || TimeData.day != last_day)
		{
			// 先清除日期显示区域
			//LCD_Fill(50, 160, lcddev.width-50, 195, WHITE);
			
			// 显示日期
			u8 date_str[11];
			sprintf((char*)date_str, "%02d-%02d-%02d", TimeData.year, TimeData.month, TimeData.day);
			Show_Str(80, 160, BLACK, WHITE, date_str, 32, 0);
			
			// 更新上一次的日期
			last_year = TimeData.year;
			last_month = TimeData.month;
			last_day = TimeData.day;
		}
		
		DHT11_Read_Data(&temperature,&humidity);	//读取温湿 OLED_ShowNum(1,6,temperature,2);
			
		
			u8 humidity_str[9];
    sprintf((char*)humidity_str, "%02d", humidity);
    Show_Str(84+10, 70, BLACK, WHITE, humidity_str, 16, 1);
		Show_Str(94+16, 70, BLACK, WHITE, "%" , 16, 1);
			
		u8 temperature_str[9];
    sprintf((char*)temperature_str, "%02dC", temperature);
    Show_Str(240, 70, BLACK, WHITE, temperature_str, 16, 1);
		
//调整亮度的函数
uint16_t autoi;
        u8 L_sensor_GetValue_str[9];
        
        // 根据当前亮度模式设置亮度
        switch(brightness_mode)
        {
            case 0: // 自动调节（默认）
                autoi = L_sensor_GetValue();
                sprintf((char*)L_sensor_GetValue_str, "%04d", autoi);
                Show_Str(130, 70, BLACK, WHITE, L_sensor_GetValue_str, 16, 1);
                PWM_SetCompare1(100 - autoi * 100 / 3500); // 自动计算占空比
                break;
            
            case 1: // 固定亮度1（10%）
                PWM_SetCompare1(10);
                break;
            
            case 2: // 固定亮度2（50%）
                PWM_SetCompare1(50);
                break;
            
            case 3: // 固定亮度3（100%）
                PWM_SetCompare1(99);
                break;
        }
        // ==================================================================
	
	//闹钟报时功能*****************************************************************************
	alarm_check();
	
		if(key_value==1)
{
     key_value=0;
			Pic_test();
	
	
			Key_Init();
	u8 temperature;  	    
	u8 humidity;
	DHT11_Init(); // 初始化DHT11传感
	
	Serial_Init();
	//设置一下OLED的方
	LCD_direction(3);
	
	// 初始化界面 - 只执行一次
	LCD_Clear(WHITE); // 清屏为白色
    
	// 绘制顶部标题栏
    LCD_Fill(0, 0, lcddev.width, 40, BLUE);
	Show_Str(88, 10, WHITE, BLUE, "智能电子闹钟", 24, 1);

   
	
	// 绘制时间显示区域背景
    LCD_Fill(10, 60, lcddev.width-10, 200, LIGHTGRAY);
	
	Show_Str(20, 70, BLACK , WHITE, "当前湿度:", 16, 1);
	Show_Str(160, 70, BLACK , WHITE, "当前温度:", 16, 1);
	// 绘制底部状态栏
    LCD_Fill(0, lcddev.height-30, lcddev.width, lcddev.height, BLUE);

		Show_Str(lcddev.width-180, lcddev.height-25, RED, BLUE, "菜单", 24, 1);
	
	// 设置时间显示区域的初始背景
	LCD_Fill(50, 100, lcddev.width-50, 140, WHITE);
    
	// 日期显示区域背景
	LCD_Fill(50, 160, lcddev.width-50, 195, WHITE);
    
	// 保存上一次的时间，用于判断是否需要更新
	static u8 last_hour = 25, last_minute = 61, last_second = 61;
	static u8 last_year = 100, last_month = 13, last_day = 32;
			
		}
   

	
}
		

	}



void Pic_test(void)
{
	DrawTestPage("测试7:图片显示测试");
	Gui_Drawbmp16(30,30,gImage_clock1);
Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);  // 修正：原"字体"位置改为闹钟
Gui_Drawbmp16(90,30,gImage_volumn1);
Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
Gui_Drawbmp16(150,30,gImage_warning);
Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
Gui_Drawbmp16(210,30,gImage_sleeping);
Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
Gui_Drawbmp16(270,30,gImage_light);
Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
Gui_Drawbmp16(30,105,gImage_calander);
Show_Str(30,150,BLACK,YELLOW,"时间",16,1);

uint8_t flag1=0; 
uint8_t flag2=0; 

while(1)
{	
    // 右键（下选）：flag1循环1-6
    if(key_value==3)
    {
        if(flag1==6)
        {
            flag1=1;
            key_value=0;
        }
        else
        {
            flag1=flag1+1;
            key_value=0;
        }
    }

    // 左键（上选）：flag1循环6-1
    if(key_value==2)
    {
        if(flag1==1)
        {
            flag1=6;
            key_value=0;
        }
        else
        {
            flag1=flag1-1;
            key_value=0;
        }
    }

    // 根据flag1高亮对应选项（共6个：闹钟/音量/预警/贪睡/亮度/时间）
    switch(flag1) {
        case 1:
            // 选中"闹钟"（红），其余黑色
            Show_Str(30,75,RED,YELLOW,"闹钟",16,1);
            Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
            Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
            Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
            Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
            Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
            break;

        case 2:
            // 选中"音量"（红），其余黑色
            Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);
            Show_Str(90,75,RED,YELLOW,"音量",16,1);
            Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
            Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
            Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
            Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
            break;

        case 3:
            // 选中"预警"（红），其余黑色
            Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);
            Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
            Show_Str(150,75,RED,YELLOW,"预警",16,1);
            Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
            Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
            Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
            break;

        case 4:
            // 选中"贪睡"（红），其余黑色
            Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);
            Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
            Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
            Show_Str(210,75,RED,YELLOW,"贪睡",16,1);
            Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
            Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
            break;

        case 5:
            // 选中"亮度"（红），其余黑色
            Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);
            Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
            Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
            Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
            Show_Str(270,75,RED,YELLOW,"亮度",16,1);
            Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
            break;

        case 6:
            // 选中"时间"（红），其余黑色
            Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);
            Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
            Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
            Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
            Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
            Show_Str(30,150,RED,YELLOW,"时间",16,1);
            break;

        default:
            // 默认状态：所有文字黑色
            Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);
            Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
            Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
            Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
            Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
            Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
            break;
    }


	
	
		//调整亮度的函数
		
		uint16_t autoi;
        u8 L_sensor_GetValue_str[9];
        
        // 根据当前亮度模式设置亮度
        switch(brightness_mode)
        {
            case 0: // 自动调节（默认）
                autoi = L_sensor_GetValue();
                sprintf((char*)L_sensor_GetValue_str, "%04d", autoi);
                Show_Str(130, 70, BLACK, WHITE, L_sensor_GetValue_str, 16, 1);
                PWM_SetCompare1(100 - autoi * 100 / 3500); // 自动计算占空比
                break;
            
            case 1: // 固定亮度1（10%）
                PWM_SetCompare1(10);
                break;
            
            case 2: // 固定亮度2（50%）
                PWM_SetCompare1(50);
                break;
            
            case 3: // 固定亮度3（100%）
                PWM_SetCompare1(99);
                break;
        }
        // ==================================================================
	
	

		if(key_value==4)
		{
			key_value=0;	
			break;
		}
	
		
	if(key_value==1)
	{
		key_value=0;
		switch(flag1) {
    case 1:  Founction11() ;
			DrawTestPage("测试7:图片显示测试");
	Gui_Drawbmp16(30,30,gImage_clock1);
Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);  // 修正：原"字体"位置改为闹钟
Gui_Drawbmp16(90,30,gImage_volumn1);
Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
Gui_Drawbmp16(150,30,gImage_warning);
Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
Gui_Drawbmp16(210,30,gImage_sleeping);
Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
Gui_Drawbmp16(270,30,gImage_light);
Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
Gui_Drawbmp16(30,105,gImage_calander);
Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
	 flag1=0; 
	
    break;
		 case 2:  Founction22() ;
			DrawTestPage("测试7:图片显示测试");
	Gui_Drawbmp16(30,30,gImage_clock1);
Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);  // 修正：原"字体"位置改为闹钟
Gui_Drawbmp16(90,30,gImage_volumn1);
Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
Gui_Drawbmp16(150,30,gImage_warning);
Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
Gui_Drawbmp16(210,30,gImage_sleeping);
Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
Gui_Drawbmp16(270,30,gImage_light);
Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
Gui_Drawbmp16(30,105,gImage_calander);
Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
	flag1=0; 
	break;
	
	case 3:  Founction33() ;
	DrawTestPage("测试7:图片显示测试");
	Gui_Drawbmp16(30,30,gImage_clock1);
Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);  // 修正：原"字体"位置改为闹钟
Gui_Drawbmp16(90,30,gImage_volumn1);
Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
Gui_Drawbmp16(150,30,gImage_warning);
Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
Gui_Drawbmp16(210,30,gImage_sleeping);
Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
Gui_Drawbmp16(270,30,gImage_light);
Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
Gui_Drawbmp16(30,105,gImage_calander);
Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
	 flag1=0; 
	
    break;
		
		case 4:  Founction44() ;
			DrawTestPage("测试7:图片显示测试");
	Gui_Drawbmp16(30,30,gImage_clock1);
Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);  // 修正：原"字体"位置改为闹钟
Gui_Drawbmp16(90,30,gImage_volumn1);
Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
Gui_Drawbmp16(150,30,gImage_warning);
Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
Gui_Drawbmp16(210,30,gImage_sleeping);
Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
Gui_Drawbmp16(270,30,gImage_light);
Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
Gui_Drawbmp16(30,105,gImage_calander);
Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
	 flag1=0; 
	
    break;
		case 5:  Founction55() ;
			DrawTestPage("测试7:图片显示测试");
	Gui_Drawbmp16(30,30,gImage_clock1);
Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);  // 修正：原"字体"位置改为闹钟
Gui_Drawbmp16(90,30,gImage_volumn1);
Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
Gui_Drawbmp16(150,30,gImage_warning);
Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
Gui_Drawbmp16(210,30,gImage_sleeping);
Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
Gui_Drawbmp16(270,30,gImage_light);
Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
Gui_Drawbmp16(30,105,gImage_calander);
Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
	 flag1=0; 
	
    break;
		
		case 6:  Founction66() ;
		DrawTestPage("测试7:图片显示测试");
	Gui_Drawbmp16(30,30,gImage_clock1);
Show_Str(30,75,BLACK,YELLOW,"闹钟",16,1);  // 修正：原"字体"位置改为闹钟
Gui_Drawbmp16(90,30,gImage_volumn1);
Show_Str(90,75,BLACK,YELLOW,"音量",16,1);
Gui_Drawbmp16(150,30,gImage_warning);
Show_Str(150,75,BLACK,YELLOW,"预警",16,1);
Gui_Drawbmp16(210,30,gImage_sleeping);
Show_Str(210,75,BLACK,YELLOW,"贪睡",16,1);
Gui_Drawbmp16(270,30,gImage_light);
Show_Str(270,75,BLACK,YELLOW,"亮度",16,1);
Gui_Drawbmp16(30,105,gImage_calander);
Show_Str(30,150,BLACK,YELLOW,"时间",16,1);
	 flag1=0; 
	
    break;
		
		
	}

}

	}
	
	
}

/*****************************************************************************
 * @name       :void Chinese_Font_test(void)
 * @date       :2018-08-09 
 * @function   :chinese display test
 * @parameters :None
 * @retvalue   :None
******************************************************************************/

void Founction11(void)
{	
	alarm_set(key_value,TimeData.hour,TimeData.minute,TimeData.second-1,0);
	Serial_Init();
	//设置一下OLED的方
	LCD_direction(3);
	
	// 初始化界面 - 只执行一次
	LCD_Clear(WHITE); // 清屏为白色
    
	// 绘制顶部标题栏
  LCD_Fill(0, 0, lcddev.width, 40, BLUE);
	

  Show_Str(lcddev.width-180, 5, RED, BLUE, "闹钟", 24, 1);
	
	// 绘制时间显示区域背景
  LCD_Fill(10, 60, lcddev.width-10, 200, LIGHTGRAY);

	
	
	// 绘制底部状态栏
  LCD_Fill(0, lcddev.height-30, lcddev.width, lcddev.height, BLUE);
	
//闹钟设置功能*****************************************************************************


	uint8_t set_mode = 0;        // 0=退出设定，1=设时，2=设分，3=设秒
	uint8_t current_alarm = 0;   // 当前选中的闹钟序号（0-4对应5个闹钟）

// 长按检测计时变量
	uint32_t key_hold_timer = 0;
	uint8_t key_hold_flag = 0;  // 1=长按中

// 延时函数（用于长按加速，需根据实际系统时钟调整，单位：毫秒）

// 主设定循环
while(1)
{
    // 按键处理（根据key_value执行对应功能）
    switch(key_value)
    {
        // ------------ key1（PA7 ，key_value=1）：切换设定项（时→分→秒→退出） ------------
        case 1:
            set_mode++;
            if (set_mode > 3)  // 时(1)→分(2)→秒(3)→退出(0)
            {
                set_mode = 0;
                // 退出设定时保存逻辑（可选，如存储到Flash）
            }
            key_value = 0;  // 清空按键值，避免重复触发
            key_hold_flag = 0;  // 重置长按标记
            break;

        // ------------ key5（PA5，key_value=2）：设定项减1 / 切换上一个闹钟（长按） ------------
        case 2:
            if (set_mode != 0)  // 设定模式下：时分秒减1
            {
                key_hold_flag = 1;
                key_hold_timer = 0;

                // 短按减1
                if (set_mode == 1)  // 设时（0-23循环）
                {
                    alarm[current_alarm][2] = (alarm[current_alarm][2] == 0) ? 23 : alarm[current_alarm][2] - 1;
                }
                else if (set_mode == 2)  // 设分（0-59循环）
                {
                    alarm[current_alarm][3] = (alarm[current_alarm][3] == 0) ? 59 : alarm[current_alarm][3] - 1;
                }
                else if (set_mode == 3)  // 设秒（0-59循环）
                {
                    alarm[current_alarm][4] = (alarm[current_alarm][4] == 0) ? 59 : alarm[current_alarm][4] - 1;
                }
            }
            else  // 非设定模式下：切换上一个闹钟（循环）
            {
                current_alarm = (current_alarm == 0) ? 4 : current_alarm - 1;
            }
            key_value = 0;
            break;

        // ------------ key3（PA3，key_value=3）：设定项加1 / 切换下一个闹钟（长按） ------------
        case 3:
            if (set_mode != 0)  // 设定模式下：时分秒加1
            {
                key_hold_flag = 1;
                key_hold_timer = 0;

                // 短按加1
                if (set_mode == 1)  // 设时（0-23循环）
                {
                    alarm[current_alarm][2] = (alarm[current_alarm][2] == 23) ? 0 : alarm[current_alarm][2] + 1;
                }
                else if (set_mode == 2)  // 设分（0-59循环）
                {
                    alarm[current_alarm][3] = (alarm[current_alarm][3] == 59) ? 0 : alarm[current_alarm][3] + 1;
                }
                else if (set_mode == 3)  // 设秒（0-59循环）
                {
                    alarm[current_alarm][4] = (alarm[current_alarm][4] == 59) ? 0 : alarm[current_alarm][4] + 1;
                }
            }
            else  // 非设定模式下：切换下一个闹钟（循环）
            {
                current_alarm = (current_alarm == 4) ? 0 : current_alarm + 1;
            }
            key_value = 0;
            break;

        // ------------ key7（PA1，key_value=4）：确认设定并退出 ------------
       
            
           

        default:
            break;
    }
	if(key_value == 4)
    {	
		set_mode = 0;  // 退出设定模式
        // 保存当前闹钟设定（调用闹钟设置函数）

		for (int i=0;i<5;i++)
		{
			alarm_set(0, alarm[i][2], alarm[i][3], alarm[i][4], i);
		}
        // 开启当前闹钟（可选，根据alarm_set函数功能调整）
        key_value = 0;
        key_hold_flag = 0;
         break;			
    }
	 // -------------------------- 显示部分（显示当前选中的闹钟序号和时分秒） --------------------------
    // 1. 显示当前闹钟序号（如"闹钟1"）
    u8 alarm_num_str[16];
    sprintf((char*)alarm_num_str, "%d", current_alarm + 1);  // 序号1-5显示
    
		Show_Str(128, 140, BLACK, WHITE, "闹钟", 32, 1);  // 左上角显示闹钟序号
		Show_Str(128+64, 140, BLACK, WHITE, alarm_num_str, 32, 1);  // 左上角显示闹钟序号
    // 2. 显示当前设定模式提示（时/分/秒闪烁提示，可选）
    u8 mode_str[8];
    if (set_mode == 1)
		
        sprintf((char*)mode_str, "hour  ");
    else if (set_mode == 2)
		
        sprintf((char*)mode_str, "min   ");
    else if (set_mode == 3)
		
        sprintf((char*)mode_str, "sec   ");
    else
        sprintf((char*)mode_str, "select"); 
    Show_Str(20, 70, RED, WHITE, mode_str, 32, 1);  // 红色显示当前设定项

    // 3. 显示时分秒（保持原显示位置）
    u8 hour_str[9];
    sprintf((char*)hour_str, "%02d", alarm[current_alarm][2]);
    Show_Str(130, 70, BLACK, WHITE, hour_str, 32, 1);
    Show_Str(130+32, 70, BLACK, WHITE, ":" , 32, 1);

    u8 min_str[9];
    sprintf((char*)min_str, "%02d", alarm[current_alarm][3]);
    Show_Str(130+16+32, 70, BLACK, WHITE, min_str, 32, 1);
    Show_Str(130+32+16+32, 70, BLACK, WHITE, ":" , 32, 1);	

    u8 sec_str[9];
    sprintf((char*)sec_str, "%02d", alarm[current_alarm][4]);
    Show_Str(130+32+16+32+16, 70, BLACK, WHITE, sec_str, 32, 1);
		
};

   
	}

	// Founction33 的实现
void Founction22(void)
{
    // 在这里添加函数的具体功能代码
    // ...
}

// Founction44 的实现
void Founction33(void)
{
    // 在这里添加函数的具体功能代码
    // ...
}
void Founction44(void)
{
    // 在这里添加函数的具体功能代码
    // ...
}
 uint8_t Founction55(void)
{
    uint8_t flag2 = brightness_mode; // 初始选中当前亮度模式（0-3）
    Serial_Init();
    LCD_direction(3);
    
    // 初始化界面
    LCD_Clear(WHITE);
    LCD_Fill(0, 0, lcddev.width, 40, BLUE);
    Show_Str(lcddev.width-180-24, 5, RED, BLUE, "亮度调节", 24, 1); // 标题改为“亮度调节”
    LCD_Fill(10, 60, lcddev.width-10, 200, LIGHTGRAY);
    LCD_Fill(0, lcddev.height-30, lcddev.width, lcddev.height, BLUE);
    Show_Str(lcddev.width-180-24, 70, BLACK, BLUE, "亮度选择", 24, 1); // 改为“亮度选择”
    
    // 绘制亮度选项（对应自动、亮度1、亮度2、亮度3）
    Show_Str(25, 120, BLACK, BLUE, "自动", 24, 1);
    Show_Str(25+96, 120, BLACK, BLUE, "亮度一", 24, 1);
    Show_Str(25+96+96, 120, BLACK, BLUE, "亮度二", 24, 1);
    Show_Str(25+96, 120+40, BLACK, BLUE, "亮度三", 24, 1);
    
    while(1)
    {
        // 按键处理（上下切换选项）
        if(key_value == 3) // 下一个选项
        {
            flag2 = (flag2 + 1) % 4; // 0→1→2→3→0
            key_value = 0;
        }
        else if(key_value == 2) // 上一个选项
        {
            flag2 = (flag2 + 3) % 4; // 0→3→2→1→0
            key_value = 0;
        }
        
        // 更新选项高亮（根据flag2的值）
        switch(flag2)
        {
            case 0: // 自动
                Show_Str(25, 120, RED, BLUE, "自动", 24, 1);
                Show_Str(25+96, 120, BLACK, BLUE, "亮度一", 24, 1);
                Show_Str(25+96+96, 120, BLACK, BLUE, "亮度二", 24, 1);
                Show_Str(25+96, 120+40, BLACK, BLUE, "亮度三", 24, 1);
                break;
            
            case 1: // 亮度1
                Show_Str(25, 120, BLACK, BLUE, "自动", 24, 1);
                Show_Str(25+96, 120, RED, BLUE, "亮度一", 24, 1);
                Show_Str(25+96+96, 120, BLACK, BLUE, "亮度二", 24, 1);
                Show_Str(25+96, 120+40, BLACK, BLUE, "亮度三", 24, 1);
                break;
            
            case 2: // 亮度2
                Show_Str(25, 120, BLACK, BLUE, "自动", 24, 1);
                Show_Str(25+96, 120, BLACK, BLUE, "亮度一", 24, 1);
                Show_Str(25+96+96, 120, RED, BLUE, "亮度二", 24, 1);
                Show_Str(25+96, 120+40, BLACK, BLUE, "亮度三", 24, 1);
                break;
            
            case 3: // 亮度3
                Show_Str(25, 120, BLACK, BLUE, "自动", 24, 1);
                Show_Str(25+96, 120, BLACK, BLUE, "亮度一", 24, 1);
                Show_Str(25+96+96, 120, BLACK, BLUE, "亮度二", 24, 1);
                Show_Str(25+96, 120+40, RED, BLUE, "亮度三", 24, 1);
                break;
        }
        
        // 确认选择（按下key4）
        if(key_value == 4)
        {
            key_value = 0;
            brightness_mode = flag2; // 更新全局亮度模式
            return flag2; // 返回选中的值（可选）
        }
    }
}
uint8_t Founction66(void)
{
    // 在这里添加函数的具体功能代码
    // ...
}

		
/*****************************************************************************
 * @name       :void Test_Triangle(void)
 * @date       :2018-08-09 
 * @function   :triangle display and fill test
								Display red,green,blue,yellow,pink triangle boxes in turn,
								1500 milliseconds later,
								Fill the triangle in red,green,blue,yellow and pink in turn
 * @parameters :None
 * @retvalue   :None
******************************************************************************/
void Test_Triangle(void)
{
	u8 i=0;
	DrawTestPage("测试4:GUI Triangle填充测试");
	LCD_Fill(0,20,lcddev.width,lcddev.height-20,WHITE);
	for(i=0;i<5;i++)
	{
		POINT_COLOR=ColorTab[i];
		Draw_Triangel(lcddev.width/2-80+(i*20),lcddev.height/2-20+(i*15),lcddev.width/2-50-1+(i*20),lcddev.height/2-20-52-1+(i*15),lcddev.width/2-20-1+(i*20),lcddev.height/2-20+(i*15));
	}
	delay_ms(1500);	
	LCD_Fill(0,20,lcddev.width,lcddev.height-20,WHITE); 
	for(i=0;i<5;i++)
	{
		POINT_COLOR=ColorTab[i];
		Fill_Triangel(lcddev.width/2-80+(i*20),lcddev.height/2-20+(i*15),lcddev.width/2-50-1+(i*20),lcddev.height/2-20-52-1+(i*15),lcddev.width/2-20-1+(i*20),lcddev.height/2-20+(i*15));
	}
	delay_ms(1500);
}




/*****************************************************************************
 * @name       :void Light_Test(void)
 * @date       :2018-08-09 
 * @function   :rotate test
 * @parameters :None
 * @retvalue   :None
******************************************************************************/
void Light_Test(void)
{
	uint8_t i;			//定义for循环的变量
	
	DrawTestPage("测试0:亮度调节测试");
	Show_Str(10,30,BLUE,YELLOW,"16X16:全动电子技术有限公司欢迎您",16,0);
	Show_Str(10,50,BLUE,YELLOW,"16X16:Welcome全动电子",16,0);
	Show_Str(10,70,BLUE,YELLOW,"24X24:深圳市中文测试",24,1);
	Show_Str(10,100,BLUE,YELLOW,"32X32:字体测试",32,1);
	delay_ms(1200);

	for (i = 0; i <= 100; i++)
	{
		PWM_SetCompare1(100 - i);	//依次将定时器的CCR寄存器设置为100~0，PWM占空比逐渐减小，LED逐渐变暗
		delay_ms(10);				//延时10ms
	}
	for (i = 0; i <= 100; i++)
	{
		PWM_SetCompare1(i);			//依次将定时器的CCR寄存器设置为0~100，PWM占空比逐渐增大，LED逐渐变亮
		delay_ms(10);				//延时10ms
	}

	
}

