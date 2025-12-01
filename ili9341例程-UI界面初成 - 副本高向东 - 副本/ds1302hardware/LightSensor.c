#include "stm32f10x.h"                  // Device header

uint16_t Ls_value;

void LightSensor_Init(void)
{
	/*开启时钟：新增GPIOB时钟（PB1属于GPIOB端口）*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);	// 开启ADC1的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);	// 开启GPIOA（原按键用）和GPIOB（PB1用）的时钟
	
	/*设置ADC时钟：保持原配置（12MHz，安全稳定）*/
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);						// ADCCLK = 72MHz / 6 = 12MHz
	
	/*GPIO初始化：修改为PB1（模拟输入模式）*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;			// 模拟输入模式（AD采集必须配置）
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;				// 引脚改为PB1
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		// AIN模式下无效，可保留或删除
	GPIO_Init(GPIOB, &GPIO_InitStructure);					// 端口改为GPIOB
	
	/*ADC初始化：保持原配置（独立模式、软件触发、单次转换）*/
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;		// 独立模式（单独使用ADC1）
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	// 数据右对齐
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	// 软件触发
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;		// 单次转换模式
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;			// 非扫描模式（仅1个通道）
	ADC_InitStructure.ADC_NbrOfChannel = 1;					// 通道数=1（非扫描模式固定为1）
	ADC_Init(ADC1, &ADC_InitStructure);						// 配置ADC1
	
	/*ADC使能*/
	ADC_Cmd(ADC1, ENABLE);									// 使能ADC1
	
	/*ADC校准：固定流程，确保采集精度*/
	ADC_ResetCalibration(ADC1);
	while (ADC_GetResetCalibrationStatus(ADC1) == SET);
	ADC_StartCalibration(ADC1);
	while (ADC_GetCalibrationStatus(ADC1) == SET);
}

/**
  * 函    数：获取AD转换的值（PB1对应通道）
  * 参    数：无
  * 返 回 值：AD转换的值，范围：0~4095
  */
uint16_t L_sensor_GetValue(void)
{
	/*ADC通道配置：修改为ADC1_Channel9（PB1对应通道）*/
	ADC_RegularChannelConfig(ADC1, ADC_Channel_9, 1, ADC_SampleTime_55Cycles5);
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);					// 软件触发AD转换
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);	// 等待转换结束（EOC标志位）
	return ADC_GetConversionValue(ADC1);					// 返回转换结果（0~4095）
}
