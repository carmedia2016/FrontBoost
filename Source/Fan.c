/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Fan.c
功能描述  ：风扇控制
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Fan.h"
/*=======================================================*/
#pragma arm section code="UserSection"
/*=======================================================*/
void FanInitialize(void)
{
	//FAN off
	GPIOB->CLR |= 0x00000001;
}
/*=======================================================*/
void FanApp(void)
{
	unsigned short int FanOffCnt;

	DisIE();
	FanOffCnt = tSysClock.FanOffCnt;
	EnIE();    
	if(tFan.FANControlReq)
	{
		tFan.FANMode = tFan.FANControlReq;
		tFan.FANControlReq = 0;
        if(tFan.FANMode == 1)
            tSysClock.FanOffCnt = 5000;
    }
    if(tFan.FANMode == 1)
    {
        if(FanOffCnt == 0)
        {
           GPIOB->CLR |= 0x00000001;//off 
           tFan.FANMode = 0;
        }
    }
    else if(tFan.FANMode == 2)
    {
        GPIOB->SET |= 0x00000001;//on
        tFan.FANMode = 0;
    }		
}
/*=======================================================*/
#pragma arm section code
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
