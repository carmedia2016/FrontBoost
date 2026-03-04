/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Main.c
功能描述  ：主程序
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\main.h"
/*=======================================================*/
#pragma arm section code="MainSection"
/*=======================================================*/
void Main(void)
{
    unsigned short Temp;
    
	//初始化
    Initialize();
    tSysClock.StartDelay = 500;
    EnIE();
    
    do
    {
        DisIE();
        Temp = tSysClock.StartDelay;
        EnIE();
    }while(Temp != 0);
        
    do
    {
        DisPlayApp(tProtect.Code,tDisPlay.Mode);
        AdcApp();
        KeyApp();
        FanApp();
        UartApp();
        ProtectApp();
        PwmApp();
    }while(1);
}
/*=======================================================*/	
void AdcInt(void)
{
    AdcSample();
    PwmInt();
    AdcFilter();  
    SentReceData();
	SysClockCount(); 
}
/*=======================================================*/	
void FaultInt(void)
{
    unsigned int Temp;
    unsigned char i;
    
    Temp = PWM -> FLTACK;
    
    if(Temp & 0x00010000)
    {
        i = 0;
        do
        {
            
            if((GPIOA -> PIN & 0x00000040) == 0)
                i = 7;
            else
                i ++;
            NOP1US();             
        }while(i < 6);
        
        if(i == 6)
        {
            if(GPIOA -> PIN & 0x00001000)
                tProtect.Code = 0x01;
            else
                tProtect.Code = 0x09;
            PWM -> FCTRL &= 0xfffffffd; //关闭中断，故障指示
        }
        else
        {
            PWM -> FLTACK |= 0x00000001;
        }
    }
}
/*=======================================================*/
static void SysClockCount(void)
{
    if(tSysClock.PwmStepCnt != 0)
        tSysClock.PwmStepCnt --;
    
	if(tSysClock.TickInt++ >= 60 )//1ms
	{
		tSysClock.TickInt = 0;
        
        if(tSysClock.StartDelay != 0)
            tSysClock.StartDelay --;
        
        if(tSysClock.LedCount != 0)
			tSysClock.LedCount --;
        
        if(tSysClock.KeyCount != 0)
			tSysClock.KeyCount --;
        
        if(tSysClock.DCBusDetectCnt != 0)
			tSysClock.DCBusDetectCnt --;
        
        if(tSysClock.IinDetectCnt != 0)
			tSysClock.IinDetectCnt --;
        
        if(tSysClock.FanOffCnt != 0)
			tSysClock.FanOffCnt --;
        
        if(tSysClock.TempDetectCnt != 0)
            tSysClock.TempDetectCnt --;
        
        if(tSysClock.UartCnt != 0)
            tSysClock.UartCnt --;
        
        if(tSysClock.UartFailCnt != 0)
            tSysClock.UartFailCnt --;
        
        if(tSysClock.SlaveErrorCnt != 0)
            tSysClock.SlaveErrorCnt --;
	}
}
/*=======================================================*/
#pragma arm section code
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
