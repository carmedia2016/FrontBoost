/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Pwm.h
功能描述  ：占空比控制
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Device.h"
#include "..\Include\Define.h"
/*========================================================*/
static unsigned char SoftStart(void);
static void PwmOnOffControl(void);

void PwmInt(void);
void PwmApp(void);
void PwmInitialize(void);
/*========================================================*/
extern tDisPlay_Type  tDisPlay __attribute__((section("NOT_INIT"),zero_init));
extern tSysClock_TypeDef tSysClock __attribute__((section("NOT_INIT"),zero_init));
extern tAdc_Type tAdc __attribute__((section("NOT_INIT"),zero_init));
extern tFAN_Type  tFan __attribute__((section("NOT_INIT"),zero_init));
extern tUart_Type tUart __attribute__((section("NOT_INIT"),zero_init));
extern tProtect_Type tProtect __attribute__((section("NOT_INIT"),zero_init));
/*========================================================*/
tPwm_Type  tPwm __attribute__((section("NOT_INIT"),zero_init));
tCore_Type tCore __attribute__((section("NOT_INIT"),zero_init));
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
