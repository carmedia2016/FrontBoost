/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Protect.h
功能描述  ：故障监测及处理
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Define.h"
#include "..\Include\Device.h"
/*========================================================*/
void ProtectInitialize(void);
void ProtectApp(void);
static void IinDetect(void);
static void DCbusDetect(void);
static void TempDetect(void);
static void UartDetect(void);
static void SlaveErrDetect(void);
static void SlaveVbusDetect(void);
/*========================================================*/
tProtect_Type tProtect __attribute__((section("NOT_INIT"),zero_init));

extern tSysClock_TypeDef tSysClock __attribute__((section("NOT_INIT"),zero_init));
extern tAdc_Type tAdc __attribute__((section("NOT_INIT"),zero_init));
extern tPwm_Type  tPwm __attribute__((section("NOT_INIT"),zero_init));
extern tUart_Type tUart __attribute__((section("NOT_INIT"),zero_init));
extern tCore_Type tCore __attribute__((section("NOT_INIT"),zero_init));
/*=============================Copyright belongs to ZhangFeiShiZhanDianZi=============================*/
