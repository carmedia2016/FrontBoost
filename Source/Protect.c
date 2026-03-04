/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Protect.c
功能描述  ：故障监测及处理
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Protect.h"
/*=======================================================*/
#pragma arm section code="UserSection"
/*========================================================*/
void ProtectInitialize(void)
{
    tProtect.Code = 0;
}
/*========================================================*/
void ProtectApp(void)
{
    IinDetect();
    DCbusDetect();
    TempDetect();
    UartDetect();
    SlaveErrDetect();
    SlaveVbusDetect();
    if(tProtect.Code != 0x00)
    {
        tPwm.Flag.Bits.ReqOff = 1;
        tPwm.Flag.Bits.ReqOn = 0;
    }   
}
/*========================================================*/
static void IinDetect(void)
{
    unsigned char IinDetectCnt;
    unsigned short int Iin;
    
    DisIE();
	IinDetectCnt = tSysClock.IinDetectCnt;
    Iin = tAdc.An0.AdcInstant;
	EnIE();
    
    if(tCore.SystemVoltage == LV)
    {
        if(Iin < 2048) //1.65V / 3.3 * 4096  2.9A
        {
            if(IinDetectCnt == 0)
                tProtect.Code = 0x02;
        }
        else
        {
            tSysClock.IinDetectCnt = 10;
        } 
    }
    else if(tCore.SystemVoltage == HV)
    {
        if(Iin < 1241) //1V / 3.3 * 4096  87.369A
        {
            if(IinDetectCnt == 0)
                tProtect.Code = 0x02;
        }
        else
        {
            tSysClock.IinDetectCnt = 10;
        }
    }
}
/*========================================================*/
static void DCbusDetect(void)
{
    unsigned char DCBusDetectCnt;
    unsigned short int DCBus;
    
    DisIE();
	DCBusDetectCnt = tSysClock.DCBusDetectCnt;
    DCBus = tAdc.DCBus;
	EnIE();  
    
    if(DCBus > 3645) //30V  2.9
    {
        if(DCBusDetectCnt == 0)
            tProtect.Code = 0x03;
    }
    else if(DCBus < 2065) //17V   1.66
    {
        if(DCBusDetectCnt == 0)
            tProtect.Code = 0x04;
    }
    else
    {
        if((tProtect.Code == 0x03) && (DCBus < 3402)) //过压且电压下降到 28V后，恢复
        {
            tProtect.Code = 0x00;
            tPwm.Flag.Bits.ReqOff = 0;
            tPwm.Flag.Bits.ReqOn = 1;
        }
        
        if((tProtect.Code == 0x04) && (DCBus > 2551)) //欠压且电压上升到21V后，恢复
        {
            tProtect.Code = 0x00;
            tPwm.Flag.Bits.ReqOff = 0;
            tPwm.Flag.Bits.ReqOn = 1;
        }
        
        tSysClock.DCBusDetectCnt = 200; //200ms
    }
}
/*========================================================*/
static void TempDetect(void)
{
    unsigned short TempDetectCnt;
    
    DisIE();
	TempDetectCnt = tSysClock.TempDetectCnt;
	EnIE(); 
    
    if(tAdc.Temperature > 60)
    {
        if(TempDetectCnt == 0)
        {
            //tProtect.Code = 0x05;
        }
    }
    else
    {
        tSysClock.TempDetectCnt = 10;
    }
}
/*========================================================*/
static void UartDetect(void)
{
    unsigned short UartDetectCnt;
    unsigned char TempFlag;
    
    DisIE();
	UartDetectCnt = tSysClock.UartFailCnt;
    TempFlag = (unsigned char)tPwm.Flag.Bits.UartFail;
	EnIE(); 
    if(TempFlag)
    {
        if(UartDetectCnt == 0)
        {
            tProtect.Code = 0x06;
        }
    }
    else
    {
        tSysClock.UartFailCnt = 10;
    }
}
/*========================================================*/
static void SlaveErrDetect(void)
{
    if((tUart.SlaveErrorStatus != 0) && (tUart.SlaveEn == 0x01)) //从机出现故障，主机需要停机
    {
        if(tSysClock.SlaveErrorCnt == 0)
            tProtect.Code = 0x07;
    }
    else
    {
        tSysClock.SlaveErrorCnt = 10;
    }
}
/*========================================================*/
static void SlaveVbusDetect(void)
{
    if(tCore.SystemVoltage == LV)
    {
        if((tUart.DcVbus < 2069) || (tUart.DcVbus > 3448)) //小于30V ，大于50V
        {
            if((tUart.SlaveEn == 0x01) && (tUart.SlaveRunOffStatus == 1))
            {
                tSysClock.SlaveVbusUnusualCnt ++;
                if(tSysClock.SlaveVbusUnusualCnt > 3)
                    tProtect.Code = 0x08;
            }
            else
            {
                tSysClock.SlaveVbusUnusualCnt = 0;
            }
        }
        else
        {
            tSysClock.SlaveVbusUnusualCnt = 0;
        }
    }
    else if(tCore.SystemVoltage == HV)
    {
        if((tUart.DcVbus < 2221) || (tUart.DcVbus > 3701)) //小于300V ，大于500V
        {
            if((tUart.SlaveEn == 0x01) && (tUart.SlaveRunOffStatus == 1))
            {
                tSysClock.SlaveVbusUnusualCnt ++;
                if(tSysClock.SlaveVbusUnusualCnt > 3)
                    tProtect.Code = 0x08;
            }
        }
        else
        {
            tSysClock.SlaveVbusUnusualCnt = 0;
        }
    }
}
/*=======================================================*/
#pragma arm section code
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
