/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：DisPlay.c
功能描述  ：Led灯显示
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\DisPlay.h"
/*=======================================================*/
#pragma arm section code="UserSection"
/*=======================================================*/
void DisPlayInitialize(void)
{
	//LED off
	GPIOB->CLR |= 0x00000010;
    GPIOB->CLR |= 0x00000008;
}
/*=======================================================*/
void DisPlayApp(unsigned char N,unsigned char LedMode)
{
    unsigned short int Temp;
    static unsigned char Cnt __attribute__((section("NOT_INIT"),zero_init));
    
    if(N == 0)
    {
        Cnt = 0;
        //LED301
        if(LedMode == 1)
        {
            GPIOB->SET |= 0x00000008;
            GPIOB->CLR |= 0x00000010;
        }
        //LED300
        else if(LedMode == 2)
        {
            GPIOB->SET |= 0x00000010;
            GPIOB->CLR |= 0x00000008;
        }
        //全灭
        else if(LedMode == 3)
        {
            GPIOB->CLR |= 0x00000010;
            GPIOB->CLR |= 0x00000008;
        }
    }
    else
    {
        DisIE();
        Temp = tSysClock.LedCount;
        EnIE();
        if(Temp == 0)
        {
            Cnt ++;
            if(Cnt <= N*2)
            {
                DisIE();
                tSysClock.LedCount = REDLED_FLICK_TIME;
                EnIE();
                GPIOB -> NOT |= 0x00000008; //LED301 ON OFF SWITCH
                GPIOB->CLR |= 0x00000010;
            }
            else
            {
                Cnt = 0;
                DisIE();
                tSysClock.LedCount = REDLED_OFF_TIME;
                EnIE();
                GPIOB -> CLR |= 0x00000008; //LED301 OFF
                GPIOB->CLR |= 0x00000010;
            }
        }
    }
}
/*=======================================================*/
#pragma arm section code
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
