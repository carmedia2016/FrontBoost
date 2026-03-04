/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Initialize.h
功能描述  ：初始化
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Device.h"
#include "..\Include\Define.h"
/*========================================================*/
static void McuInitialize(void);
static void AppInitialize(void);
static void McuSysClockInit(void);
static void McuIoCfgInit(void);
static void McuGpioInit(void);
static void McuAdcInit(void);
static void McuPWMInit(void);
static void McuUartInit(void);
static void NvicInitialize(void);

extern void DisPlayInitialize(void);
extern void KeyInitialize(void);
extern void FanInitialize(void);
extern void PwmInitialize(void);
extern void ProtectInitialize(void);
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
