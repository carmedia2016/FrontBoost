/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Uart.c
功能描述  ：串口通讯
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Uart.h"
/*========================================================*/
#pragma arm section code="UserSection"
/*=======================================================*/
static void SentDataSetup(void)
{
    if(tUart.Flag.Bits.TxStart)
    {
        if(!tUart.Flag.Bits.SendReq)
        {
            if(tUart.TxNum < 2)
            {
                switch(tUart.TxNum)
                {
                    case 0:
                        tUart.TxData = 0x5a; //特征码
                        break;
                    case 1:
                        tUart.TxData = tUart.SlaveEn; //数据
                        break;
                    default:
                        break;
                }
                tUart.TxNum ++;
                tUart.TxSum += tUart.TxData;
                tUart.Flag.Bits.SendReq = 1;
            }
            else
            {
                switch(tUart.TxNum)
                {
                    case 2:
                        tUart.TxNum ++;
                        tUart.TxSum = ~tUart.TxSum+1;
                        tUart.TxData = tUart.TxSum; //校验和
                        tUart.Flag.Bits.SendReq = 1;
                        break;
                    case 3:
                        tUart.TxNum = 0;
                        tUart.TxSum = 0;
                        tUart.Flag.Bits.TxStart = 0;
                        break;
                    default:
                        break;             
                }
            }
        }
    }
}
/*=======================================================*/
void SentReceData(void)
{
    unsigned char temp8;
    unsigned int TempStatus;
    
    //发送数据
    if(tUart.Flag.Bits.SendReq)
    {
        TempStatus = UART1 -> STAT;
        if((TempStatus & 0x00000004) == 0)
        {
            UART1 -> DAT = tUart.TxData;
            tUart.Flag.Bits.SendReq = 0;
        }
    }
    //接收数据
    if(UART1->STAT & 0x00000002)
    {
        if(!tUart.Flag.Bits.ReceReq)
        {
            temp8 = (unsigned char)UART1 -> DAT;
            temp8 &= 0xff;
            if(!tUart.Flag.Bits.RxStart)
            {
                if(temp8 == 0x5a)
                {
                    tUart.RxSum = temp8;
                    tUart.RxNum = 0;
                    tUart.Flag.Bits.RxStart = 1;
                }
            }
            else//第一特征码正确
            {
                if(tUart.RxNum < 2)
                {
                    tUart.RxBuf[tUart.RxNum++] = temp8;
                    tUart.RxSum += temp8;
                }
                else
                {
                    tUart.RxSum += temp8;
                    tUart.RxSum &= 0xff;
                    if(tUart.RxSum == 0)
                    {
                       tUart.Flag.Bits.ReceReq = 1;
                       tUart.Flag.Bits.Invalid = 0;
                    }
                    else
                    {
                        tUart.Flag.Bits.Invalid = 1;
                    }
                    tUart.Flag.Bits.RxStart = 0;
                }
            }
        }
    }
}
/*=======================================================*/
static void ReceDataProcess(void)
{
    if(tUart.Flag.Bits.ReceReq)
    {
        tUart.DcVbus = tUart.RxBuf[0];
        tUart.DcVbus |= ((unsigned short)(tUart.RxBuf[1] & 0x0f)) << 8;
        
        tUart.SlaveRunOffStatus = (tUart.RxBuf[1] & 0x10) >> 4;
        tUart.SlaveErrorStatus =  (tUart.RxBuf[1] & 0xe0) >> 5;
        
        tUart.Flag.Bits.ReceReq = 0;
        tUart.FailedCnt = 0;
    }
    else
    {
        if(tPwm.PwmControlModule == 2)
        {
            tUart.FailedCnt ++;
            if(tUart.FailedCnt >= 50000)
            {
                tUart.FailedCnt = 0;
                tPwm.Flag.Bits.UartFail = 1;
            }
        }
    }
}
/*=======================================================*/
void UartApp(void)
{
    unsigned short Temp16;
    
    DisIE();
    Temp16 = tSysClock.UartCnt;
    EnIE();
    if(Temp16 == 0)
    {
        DisIE();
        tSysClock.UartCnt = 15;
        EnIE();
        tUart.Flag.Bits.TxStart = 1;
    }
    SentDataSetup();
    ReceDataProcess();
}
/*========================================================*/
#pragma arm section code
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
