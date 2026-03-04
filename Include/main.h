/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Main.h
功能描述  ：主程序
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Device.h"
#include "..\Include\Define.h"
/*========================================================*/
void Main(void);
static void SysClockCount(void);

extern void Initialize(void);

extern void AdcSample(void);
extern void AdcFilter(void);
extern void AdcApp(void);

extern void DisPlayApp(unsigned char N,unsigned char DisPlayMode);
extern void KeyApp(void);
extern void FanApp(void);
extern void PwmApp(void);
extern void PwmInt(void);

extern void SentReceData(void);
extern void UartApp(void);
extern void ProtectApp(void);
/*========================================================*/
tSysClock_TypeDef tSysClock __attribute__((section("NOT_INIT"),zero_init));

extern tAdc_Type tAdc __attribute__((section("NOT_INIT"),zero_init));
extern tFAN_Type  tFan __attribute__((section("NOT_INIT"),zero_init));
extern tPwm_Type  tPwm __attribute__((section("NOT_INIT"),zero_init));
extern tProtect_Type tProtect __attribute__((section("NOT_INIT"),zero_init));
extern tDisPlay_Type  tDisPlay __attribute__((section("NOT_INIT"),zero_init));
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
