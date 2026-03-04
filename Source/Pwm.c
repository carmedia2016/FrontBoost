/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Pwm.c
功能描述  ：占空比控制
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Pwm.h"
/*=======================================================*/
#pragma arm section code="UserSection"
/*=======================================================*/
void PwmInitialize(void)
{
    tCore.SystemVoltage = LV; //默认为低压板
    
    tPwm.PwmControlModule = 0;
     
    tPwm.PwmStartStep = 0;
    tDisPlay.Mode = 3;
     
    tPwm.CurrentPeriod = 800;
    tPwm.CurrentDeadTime = 375;
    
    PWM -> DTIM0 = tPwm.CurrentDeadTime; 
    PWM -> DTIM1 = tPwm.CurrentDeadTime;                 
    PWM -> CMOD = tPwm.CurrentPeriod;
    PWM -> VAL4 = tPwm.CurrentPeriod >> 1;
    PWM -> CTRL |= 0x00000002;
} 
/*=======================================================*/
void PwmApp(void)
{
    PwmOnOffControl();
}
/*=======================================================*/
static void PwmOnOffControl(void)
{	
    switch(tPwm.PwmControlModule)
	{
		//等待开机
		case 0:
            if((tPwm.PwmControlReq == 1) || (tPwm.Flag.Bits.ReqOn))
            {
                tPwm.PwmControlReq = 0;
                tPwm.Flag.Bits.ReqOn = 0;
                tSysClock.SlaveVbusUnusualCnt = 0;
                tUart.SlaveEn = 0;
                PwmInitialize();
                tProtect.OverCurrentCnt = 0;
                tFan.FANControlReq = 2;               //开启风扇
                tPwm.PwmControlModule = 1; 
                tPwm.PwmStartStep = 0;  
                tDisPlay.Mode = 2;
                tSysClock.PwmStepCnt = 5000;
            }
			break;
        //软启动
        case 1:
            if(SoftStart())
            {
                tPwm.PwmControlModule = 2; 
            }
            else if((tPwm.PwmControlReq == 1) || (tPwm.Flag.Bits.ReqOff))
            {
                tUart.FailedCnt = 0;
                tUart.SlaveEn = 0;
                tPwm.Flag.Bits.ReqOff = 0;
                tPwm.PwmControlReq = 0;
                PWM-> OUTCTRL = 0x00003000;                     //OUT4 OUT5--->PWMOFF
                tFan.FANControlReq = 1;                        //关闭风扇
                tPwm.PwmControlModule = 0; 
                tDisPlay.Mode = 3;
            }
            break;
        //等待关机
		case 2:
            tSysClock.BackStartCnt ++;
            if(tSysClock.BackStartCnt >= 30000)
            {
                tSysClock.BackStartCnt = 0;
                tUart.SlaveEn = 0x01;
            }
               
			if((tPwm.PwmControlReq == 1) || (tPwm.Flag.Bits.ReqOff))
            {
                tUart.FailedCnt = 0;
                tUart.SlaveEn = 0;
                tPwm.Flag.Bits.ReqOff = 0;
                tPwm.PwmControlReq = 0;
                PWM-> OUTCTRL = 0x00003000;                     //OUT4 OUT5--->PWMOFF
                tFan.FANControlReq = 1;                        //关闭风扇
                tPwm.PwmControlModule = 0; 
                tDisPlay.Mode = 3;
            }
			break;
		default:
			break;
	}
} 
/*=======================================================*/
static unsigned char SoftStart(void)
{
    unsigned short PwmStepCnt;
    
    DisIE();
    PwmStepCnt = tSysClock.PwmStepCnt;
	EnIE();
    
    if(tPwm.PwmStartStep == 0) 
    {
        PWM-> OUTCTRL = 0;                    
        tPwm.PwmStartStep = 1; 
        return (0);
    }
    else if(tPwm.PwmStartStep == 1)
    {            
        if(PwmStepCnt == 0)
        {
            tSysClock.PwmStepCnt = 5000;
            tPwm.CurrentDeadTime --;
            PWM -> DTIM0 = tPwm.CurrentDeadTime; 
            PWM -> DTIM1 = tPwm.CurrentDeadTime;
            
            if(tPwm.CurrentDeadTime <= 360)
            {
                tSysClock.PwmStepCnt = 15;
                return(1);
            }
        }
        else
        {
            return (0);
        }
    }                              
    return 0;
}
/*=======================================================*/
void PwmInt(void)
{
    if(tPwm.PwmControlModule == 2)
    {
        if(tAdc.VfbAverage < 200)
        {
            if(tSysClock.PwmStepCnt == 0)
            {
                tSysClock.PwmStepCnt = 15;
                
                if(tPwm.CurrentDeadTime > 48)
                {
                    tPwm.CurrentDeadTime --;
                    PWM -> DTIM0 = tPwm.CurrentDeadTime; 
                    PWM -> DTIM1 = tPwm.CurrentDeadTime;
                }
            }
        }
        else if(tAdc.VfbAverage > 2048)
        {
            if(tPwm.CurrentDeadTime < 375)
            {
                tPwm.CurrentDeadTime ++;
                PWM -> DTIM0 = tPwm.CurrentDeadTime; 
                PWM -> DTIM1 = tPwm.CurrentDeadTime;
            }
        }   
    }    
}
/*=======================================================*/
#pragma arm section code
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
