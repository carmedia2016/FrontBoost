/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Uart.h
功能描述  ：串口通讯
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Device.h"
#include "..\Include\Define.h"
/*=======================================================*/
static void SentDataSetup(void);
static void ReceDataProcess(void);

void SentReceData(void);
void UartApp(void);
/*=======================================================*/
tUart_Type tUart __attribute__((section("NOT_INIT"),zero_init));

extern tSysClock_TypeDef tSysClock __attribute__((section("NOT_INIT"),zero_init));
extern tPwm_Type  tPwm __attribute__((section("NOT_INIT"),zero_init));
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
