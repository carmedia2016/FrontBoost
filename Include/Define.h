/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Define.h
功能描述  ：全局宏定义及结构体类型定义
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#define     TRUE        1
#define     FALSE       0

#define     LV          0
#define     HV          1

#define     _ABS(x)    ( (x)>0? (x):(0-(x)) )

#define    DisIE()    {NVIC -> ICER[0] |= 0xFFFFFFFF;}
#define    EnIE()     {NVIC -> ISER[0] |= 0x00000202;}

#define    NOP()			{__asm("NOP");}
#define    NOP100NS()		{NOP();NOP();NOP();NOP();NOP();}
#define    NOP500NS()		{NOP100NS();NOP100NS();NOP100NS();NOP100NS();NOP100NS();}
#define    NOP1US()		    {NOP500NS();NOP500NS();}
/*========================================================*/
typedef struct
{
    unsigned char  TickInt;
    unsigned char  DCBusDetectCnt;
    unsigned char  KeyCount;
    unsigned char  IinDetectCnt;

    unsigned short StartDelay;
    unsigned short LedCount;
    unsigned short FanOffCnt;
    unsigned short TempDetectCnt;
    unsigned short PwmStepCnt;
    unsigned short UartCnt;
    unsigned short OverVoltageCnt;
    unsigned short UartFailCnt;
    unsigned short BackStartCnt;
    unsigned short SlaveErrorCnt;
    unsigned short SlaveVbusUnusualCnt;
} tSysClock_TypeDef;
/*========================================================*/
typedef struct
{
    unsigned char Num;
    unsigned short AdcFilter;
    unsigned short AdcAverage;
    unsigned short AdcInstant;
    unsigned int Sum;
} tAnx_Type;
/*========================================================*/
typedef struct
{
    tAnx_Type An0, An1, An5, An7;

    unsigned short      Iin;
    unsigned short      DCBus;
    unsigned short      Vfb;
    unsigned short      VfbAverage;
    unsigned short      Temperature;
} tAdc_Type;
/*========================================================*/
typedef struct
{
    unsigned char       Mode;
} tDisPlay_Type;
/*========================================================*/
typedef struct
{
    unsigned int Count;
    unsigned int Index;
    unsigned int Confirm;
    unsigned int Value;
} tKey_TypeDef;
/*========================================================*/
typedef struct
{
    unsigned char       FANControlReq;
    unsigned char       FANMode;
} tFAN_Type;
/*========================================================*/
typedef union
{
    unsigned short HalfWord;
    struct
    {
        unsigned UartFail: 1;
        unsigned ReqOn: 1;
        unsigned ReqOff: 1;
        unsigned Unused: 13;
    } Bits;
} STRUCT_PWM_FLAG;
/*========================================================*/
typedef struct
{
    STRUCT_PWM_FLAG     Flag;
    unsigned char       ControlMode;
    unsigned char       PwmControlReq;
    unsigned char       PwmControlModule;
    unsigned char       PwmStartStep;
    unsigned char       PwmControlEnable;
    unsigned short      CurrentDeadTime;
    unsigned short      CurrentPeriod;
} tPwm_Type;
/*========================================================*/
typedef struct
{
    unsigned char   SystemVoltage;
} tCore_Type;
/*========================================================*/
typedef struct
{
    unsigned char Code;
    unsigned char OverCurrentCnt;
} tProtect_Type;
/*========================================================*/
typedef union
{
    unsigned short HalfWord;
    struct
    {
        unsigned TxStart: 1;
        unsigned SendReq: 1;
        unsigned ReceReq: 1;
        unsigned RxStart: 1;
        unsigned Invalid: 1;
        unsigned Unused: 11;
    } Bits;
} STRUCT_UART_FLAG;
/*========================================================*/
typedef struct
{
    unsigned char SlaveRunOffStatus;
    unsigned char SlaveErrorStatus;
    unsigned char SlaveEn;
    unsigned char TxData;
    unsigned char RxBuf[4];
    STRUCT_UART_FLAG Flag;
    unsigned short TxNum;
    unsigned short TxSum;
    unsigned short RxSum;
    unsigned short RxNum;
    unsigned short DcVbus;
    unsigned short FailedCnt;
} tUart_Type;
/*========================================================*/
typedef union
{
    signed int S32;
    struct
    {
        unsigned short Low;
        signed short High;
    } Words;
} UNION_S32;

/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
