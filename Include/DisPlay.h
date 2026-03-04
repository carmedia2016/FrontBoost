/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：DisPlay.h
功能描述  ：Led灯显示
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Define.h"
#include "..\Include\Device.h"
/*========================================================*/
#define     REDLED_FLICK_TIME      250
#define     REDLED_OFF_TIME        2000
/*========================================================*/
void DisPlayInitialize(void);
void DisPlayApp(unsigned char N,unsigned char DisPlayMode);

/*========================================================*/
tDisPlay_Type tDisPlay __attribute__((section("NOT_INIT"),zero_init));

extern tSysClock_TypeDef tSysClock __attribute__((section("NOT_INIT"),zero_init));
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
