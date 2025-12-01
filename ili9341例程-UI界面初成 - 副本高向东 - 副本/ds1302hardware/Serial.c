#include "stm32f10x.h"   // Device header
#include "stdio.h"
#include "stdarg.h"

void Serial_Init(void)
{
    //定义结构体
	GPIO_InitTypeDef GPIO_Initstructure;	
	USART_InitTypeDef USART_Inistructrue;
	
    //开启时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	
    //GPIO初始化
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_AF_PP; //推挽输出
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_9; 
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstructure);
	
    //配置USART
	USART_Inistructrue.USART_BaudRate = 9600;//波特率
	USART_Inistructrue.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//不使用硬件流控
	USART_Inistructrue.USART_Mode = USART_Mode_Tx;//发送模式
	USART_Inistructrue.USART_Parity = USART_Parity_No; //无校验
	USART_Inistructrue.USART_StopBits = USART_StopBits_1;//1位停止位
	USART_Inistructrue.USART_WordLength = USART_WordLength_8b;//8位字长
	USART_Init(USART1,&USART_Inistructrue);
	
	//开启USART
	USART_Cmd(USART1,ENABLE);
}

void Serial_SendByte(uint8_t Byte)  //发送字节数据
{
	USART_SendData(USART1,Byte);
    while(USART_GetFlagStatus(USART1, USART_FLAG_TXE)==RESET);
}

void Serial_SendArray(uint8_t *Array,uint16_t Length) //发送数组
{
	uint16_t i;
	for (i=0;i<Length;i++)
	{ 
		Serial_SendByte(Array[i]);	
	}
}

void Serial_SendString(char *String) //发送字符串
{
	uint8_t i;
	for (i=0;String[i]!='\0';i++)
	{ 
		Serial_SendByte(String[i]);	
	}
}


uint32_t Serial_Pow(uint32_t X,uint32_t Y) //X的Y次方
{
	uint32_t Result = 1;
	while (Y --)
	{
	   Result *= X;	
	}
	return Result;
}

void Serial_SendNumber(uint32_t Number,uint8_t Length) //发送一个数字的各位ASCII码
{
	uint8_t i;
	for(i=0; i<Length; i++)
	{
		Serial_SendByte(Number / Serial_Pow(10,Length-1-i) % 10 + 0x30 ); //123除以100再对10取余=1；
	                                                                      //123除以10再对10取余=2；
		                                                                  //123除以1再对10取余=3；
	}
}

int fputc(int ch, FILE *f)  //fputc重定向到串口，因为fputc是printf的底层
{
	Serial_SendByte(ch);
	return ch;
}

void Serial_Printf(char *format,...)
{
	char String[100];
	va_list arg;
	va_start (arg,format);//从format里接收参数表，放在arg里面
	vsprintf(String,format,arg);
	va_end(arg);
	Serial_SendString (String);

}



