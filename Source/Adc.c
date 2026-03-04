/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Adc.c
功能描述  ：模拟量采集及处理
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Adc.h"
/*=======================================================*/
#pragma arm section code="UserSection"
/*=======================================================*/
void AdcSample(void)
{
    tAdc.An0.AdcInstant = ADC->DR0&0x00000fff;
    tAdc.An1.AdcInstant = ADC->DR1&0x00000fff;
    tAdc.An5.AdcInstant = ADC->DR5&0x00000fff;
    tAdc.An7.AdcInstant = ADC->DR7&0x00000fff;
}
/*=======================================================*/
void AdcFilter(void)
{   
    tAdc.An1.Sum += tAdc.An1.AdcInstant;
    tAdc.An1.Num ++;
    if(tAdc.An1.Num >= 64)
    {
        tAdc.An1.AdcAverage = tAdc.An1.Sum >> 6;
        tAdc.An1.Num = 0;
        tAdc.An1.Sum = 0;
    }
    
    tAdc.An5.Sum += tAdc.An5.AdcInstant;
    tAdc.An5.Num ++;
    if(tAdc.An5.Num >= 64)
    {
        tAdc.An5.AdcAverage = tAdc.An5.Sum >> 6;
        tAdc.An5.Num = 0;
        tAdc.An5.Sum = 0;
    }
    
    tAdc.An7.Sum += tAdc.An7.AdcInstant;
    tAdc.An7.Num ++;
    if(tAdc.An7.Num >= 64)
    {
        tAdc.An7.AdcAverage = tAdc.An7.Sum >> 6;   
        tAdc.An7.Num = 0;
        tAdc.An7.Sum = 0;
    }
}
/*=======================================================*/
void AdcApp(void)
{
    tAdc.DCBus = tAdc.An1.AdcAverage; //Vbus
    tAdc.Temperature = tAdc.An7.AdcAverage;//温度
    tAdc.Vfb = tAdc.An5.AdcInstant;
    tAdc.VfbAverage = tAdc.An5.AdcAverage;
}
/*=======================================================*/
#pragma arm section code
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
