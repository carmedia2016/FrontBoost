/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Key.c
功能描述  ：按键处理
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Key.h"
/*=======================================================*/
#pragma arm section code="UserSection"
/*=======================================================*/
void KeyInitialize(void)
{
    tKey.Count = 1;//按键检测的延时
    tKey.Index = 0;//按键检测的步骤
}
/*=======================================================*/
void KeyApp(void)
{
    unsigned char Temp;
    DisIE();
    Temp = tSysClock.KeyCount;
    EnIE();
    if (Temp == 0)
	{
		//1ms进来一次
		DisIE();
		tSysClock.KeyCount = 1;
		EnIE();
	
		if (tKey.Count != 0)//1ms递减1
			tKey.Count --;
		
		KeyScanf();
		
		KeyProcess();
	}	
}
/*=======================================================*/
static void KeyScanf(void)
{
	unsigned short Temp;
    Temp = 0;
    Temp = GPIOC ->PIN;
    Temp &= 0x0001;
	switch (tKey.Index)
	{
		case 0:

        //低电平按下
        
		if (Temp != 0x01)				
		{
			tKey.Index = 1;
			tKey.Count = 20;//20ms消抖
			tKey.Confirm = 0;//不确认
		}				
		break;
		case 1:
		
			if (tKey.Count == 0)
			{
				if (Temp != 0x01)	
				{
					tKey.Value = 1;
					tKey.Index = 2;
                    tKey.Confirm = 1;	//短按键值确认
					
				}
				else
				{
					tKey.Index = 0;
				}	
			}
		break; 
		case 2:
		
			if (Temp == 0x01)	
			{
				tKey.Index = 3;//松开进入最后一步
				tKey.Count = 20;//消抖20ms
			}
		break;
		case 3:
		
			if(tKey.Count == 0)
			{
				if (Temp == 0x01)	
				{
					tKey.Index = 0;
					tKey.Value = 0;
				}							
			}	
		
				break;
		default:
				break;
	}	
}	
/*=======================================================*/
static void KeyProcess(void)
{
	if (tKey.Confirm != 0)
	{
		tKey.Confirm = 0;
	
		if (tKey.Value == 1)
		{
			tPwm.PwmControlReq = 1;
		}
	}	
}	
/*=======================================================*/
#pragma arm section code
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
