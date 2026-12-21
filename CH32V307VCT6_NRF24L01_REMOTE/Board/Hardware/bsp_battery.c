/*
 * ICM42688.c
 *
 *  Created on: 2026年5月2日
 *      Author: rabbitc
 */

#include "bsp_battery.h"

// 3S锂电池电压-SOC特征表（可根据电芯手册/实测校准）
typedef struct tagBatterySOC_Table
{
    float voltage;  // 电池电压（V）
    uint8_t soc;    // 剩余电量（%）
} BatterySOC_Table;

BatterySOC_Table SOC_Table[] =
{
    { 4.10f, 100 },  // 满电（12.30V / 3 ≈ 4.10V）
    { 4.00f, 90 },   // 12.00V / 3 = 4.00V
    { 3.95f, 80 },   // 11.85V / 3 = 3.95V
    { 3.90f, 70 },   // 11.70V / 3 = 3.90V
    { 3.83f, 60 },   // 11.50V / 3 ≈ 3.83V
    { 3.80f, 50 },   // 11.40V / 3 = 3.80V
    { 3.75f, 30 },   // 11.25V / 3 = 3.75V
    { 3.70f, 20 },   // 11.10V / 3 = 3.70V
    { 3.60f, 10 },   // 10.80V / 3 = 3.60V
    { 3.50f, 0 }     // 欠压截止（10.50V / 3 = 3.50V）
};

#define SOC_TABLE_LEN            (sizeof(SOC_Table) / sizeof(BatterySOC_Table))

/* Global Variable */
s16 Calibrattion_Val = 0;//校准值

/********************************************************************
* 函 数 名       : ADC1_Init
* 函数功能       : 初始化ADC
* 输    入       : 无
* 输    出       : 无
 * @brief Battery初始化。
 * @return 无返回值
********************************************************************/
void Battery_Init(void)
{
    ADC_InitTypeDef ADC_InitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div8);                           //初始化ADC时钟，设置时钟为PCLK2的8分频，最大时钟为14MHz

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);                      //配置PA1口为AD输入口

    ADC_DeInit(ADC1);

    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;          // 设置AD模式为单独模式，只使用ADC1
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;               // 禁用多通道模式，启用单通道模式
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;          // 启动连续转换模式
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; // 不启用外部触发源，启动软件触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;      // 数据右对齐
    ADC_InitStructure.ADC_NbrOfChannel = 1;                     // 要转换通道数量
    ADC_Init(ADC1, &ADC_InitStructure);

    ADC_Cmd(ADC1, ENABLE);                                      // 使能ADC

    ADC_BufferCmd(ADC1, DISABLE);                               // disable buffer

    //测量ADC校准数据，也可以不使用。
    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1));
    Calibrattion_Val = Get_CalibrationValue(ADC1);

    ADC_BufferCmd(ADC1, ENABLE);                                //enable buffer
}

/********************************************************************
* 函 数 名       : Get_ADC_Val()
* 函数功能    : 返回ADCx转换出的结果数据。
* 输    入          : 通道数
* 输    出          : ADCx转换出的结果数据
 * @brief BatteryGetVal。
 * @return 函数执行结果。
********************************************************************/
float Battery_GetVal(void)
{
    uint16_t val;

    ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 1, ADC_SampleTime_239Cycles5 );
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);

    while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));
    val = ADC_GetConversionValue(ADC1);

    return val / 4096.0f * 3.3f * 2;
}

/**
 * @brief 根据电压计算SOC（电池电量百分比）
 * @param voltage 电池电压
 * @return 电池电压百分比
 */
uint8_t Battery_GetPercent(float voltage)
{
    // 边界处理：超过满电/低于欠压
    if (voltage >= SOC_Table[0].voltage) return 100;
    if (voltage <= SOC_Table[SOC_TABLE_LEN - 1].voltage) return 0;

    // 查找电压所在区间，线性插值计算SOC
    for (uint8_t i = 0; i < SOC_TABLE_LEN - 1; i++)
    {
        if (voltage >= SOC_Table[i + 1].voltage && voltage <= SOC_Table[i].voltage)
        {
            // 线性插值公式：SOC = SOC1 + (V-V1)*(SOC0-SOC1)/(V0-V1)
            float delta_v = SOC_Table[i].voltage - SOC_Table[i + 1].voltage;
            float delta_soc = SOC_Table[i].soc - SOC_Table[i + 1].soc;
            float soc = SOC_Table[i + 1].soc + (voltage - SOC_Table[i + 1].voltage) * delta_soc / delta_v;
            return (uint8_t)soc;
        }
    }
    return 0;
}
