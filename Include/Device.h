/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Device.h
功能描述  ：设备寄存器地址定义
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
typedef struct
{
    volatile unsigned int LotID;
    volatile unsigned int WaferID;
    volatile unsigned int RowID;
    volatile unsigned int ColumnID;
    volatile unsigned int TimeID;
}  MCUID_Type;
#define MCUID ((MCUID_Type *)0x1fff084C)
/*==========================================================
ZFM32F030K6 Periph Register Define
==========================================================*/
/*==========================================================
I2C
==========================================================*/
typedef struct
{
    volatile unsigned int CONSET;
    volatile unsigned int STAT;
    volatile unsigned int DAT;
    volatile unsigned int ADR0;
    volatile unsigned int SCLH;
    volatile unsigned int SCLL;
    volatile unsigned int CONCLR;
    unsigned int REV;
    volatile unsigned int ADR1;
    volatile unsigned int ADR2;
    volatile unsigned int ADR3;
    volatile unsigned int DATA_BUFFER;
    volatile unsigned int MASK0;
    volatile unsigned int MASK1;
    volatile unsigned int MASK2;
    volatile unsigned int MASK3;
} I2C_TypeDef;

#define I2C ((I2C_TypeDef *)0x40000000)
/*==========================================================
SPI
==========================================================*/
typedef struct 
{
    volatile       unsigned int  CR0;                               
    volatile       unsigned int  CR1;                               
    volatile       unsigned int  DR;                                
    volatile const unsigned int  SR;                                
    volatile       unsigned int  CPSR;                              
    volatile       unsigned int  IMSC;                              
    volatile const unsigned int  RIS;                               
    volatile const unsigned int  MIS;                               
    volatile       unsigned int  ICR;
} SPI_TypeDef;

#define SPI ((SPI_TypeDef *)0x40040000)
/*==========================================================
UART
==========================================================*/
typedef struct
{
    volatile unsigned int  DAT;
    volatile unsigned int  STAT;
    volatile unsigned int  CTRL;
    volatile unsigned int  INTSTATUS;
    volatile unsigned int  BAUDDIV;
    volatile unsigned int  FIFOCLR;
} UART_TypeDef;

#define UART1 ((UART_TypeDef *)0x40008000)
#define UART2 ((UART_TypeDef *)0x4000C000)
/*==========================================================
TIM2/3
==========================================================*/
typedef struct
{
    volatile       unsigned int  IR;
    volatile       unsigned int  TCR;
    volatile       unsigned int  TC;
    volatile       unsigned int  PR;
    volatile       unsigned int  PC;
    volatile       unsigned int  MCR;
    volatile       unsigned int  MR0;
    volatile       unsigned int  MR1;
    volatile       unsigned int  MR2;
    volatile       unsigned int  MR3;
    volatile       unsigned int  CCR;
    volatile const unsigned int  CR0;
    volatile const unsigned int  CR1;
    volatile const unsigned int  CR2;
    volatile const unsigned int  CR3;
    volatile       unsigned int  EMR;
    volatile const unsigned int  RESERVED0[12];
    volatile       unsigned int  CTCR;
} TIM2_3_TypeDef;

#define TIM2 ((TIM2_3_TypeDef *)0x40018000)
#define TIM3 ((TIM2_3_TypeDef *)0x4001C000)
/*==========================================================
ADC
==========================================================*/
typedef struct
{
    volatile unsigned int  CR;
    volatile unsigned int  GDR;
    volatile unsigned int  CHSEL;
    volatile unsigned int  INTEN;
    volatile unsigned int  DR0;
    volatile unsigned int  DR1;
    volatile unsigned int  DR2;
    volatile unsigned int  DR3;
    volatile unsigned int  DR4;
    volatile unsigned int  DR5;
    volatile unsigned int  DR6;
    volatile unsigned int  DR7;
    volatile unsigned int  STAT;
    volatile unsigned int  HILMT;
    volatile unsigned int  LOLMT;
    volatile const unsigned int  RESERVED0;
    volatile unsigned int  SSCR;
} ADC_TypeDef;

#define ADC ((ADC_TypeDef *)0x40020000)
/*==========================================================
IOCFG
==========================================================*/
typedef struct
{
    volatile unsigned int  PIOA[16];
    volatile unsigned int  PIOB[16];
    volatile unsigned int  PIOC[16];
} IOCFG_TypeDef;

#define IOCFG ((IOCFG_TypeDef *)0x40044000)
/*==========================================================
System Configurate
==========================================================*/
typedef struct
{
    volatile unsigned int  SYSMEMREMAP;
    volatile unsigned int  PRESETCTRL;
    volatile const  unsigned int  RESERVED0[7];
    volatile unsigned int  WDTOSCCTRL;
    volatile unsigned int  IRCCTRL;
    volatile const  unsigned int  RESERVED1;
    volatile unsigned int  SYSRESSTAT;
    volatile const  unsigned int  RESERVED2[15];
    volatile unsigned int  MAINCLKSEL;
    volatile unsigned int  MAINCLKUEN;
    volatile unsigned int  SYSAHBCLKDIV;
    volatile const  unsigned int  RESERVED3;
    volatile unsigned int  SYSAHBCLKCTRL;
    volatile const  unsigned int  RESERVED4[5];
    volatile unsigned int  UART1CLKDIV;
    volatile unsigned int  UART2CLKDIV;
    volatile const  unsigned int  RESERVED5[16];
    volatile unsigned int  CLKOUTCLKSEL;
    volatile unsigned int  CLKOUTUEN;
    volatile unsigned int  CLKOUTDIV;
    volatile const  unsigned int  RESERVED6[24];
    volatile unsigned int  IOCONFIGCLKDIV0;
    volatile unsigned int  BODCTRL;
    volatile const  unsigned int  RESERVED7[8];
    volatile unsigned int  INTNMI;
    volatile const  unsigned int  RESERVED8[34];
    volatile unsigned int  DSWAKECTL;
    volatile unsigned int  DSWAKEEN;
    volatile  unsigned int  DSWAKECLR;
    volatile const  unsigned int  DSWAKE;
    volatile const  unsigned int  RESERVED9[8];
    volatile unsigned int  PDSLEEPCFG;
    volatile unsigned int  PDAWAKECFG;
    volatile unsigned int  PDRUNCFG;
} SYSCFG_TypeDef;

#define SYSCFG ((SYSCFG_TypeDef *)0x40048000)
/*==========================================================
PWM
==========================================================*/
typedef struct
{
    volatile unsigned int CTRL;
    volatile unsigned int FCTRL;
    volatile unsigned int FLTACK;
    volatile unsigned int OUTCTRL;
    volatile unsigned int CNTR;
    volatile unsigned int CMOD;
    volatile unsigned int VAL0;
    volatile unsigned int VAL1;
    volatile unsigned int VAL2;
    volatile unsigned int VAL3;
    volatile unsigned int VAL4;
    volatile unsigned int VAL5;
    unsigned int REV0[2];
    volatile unsigned int DTIM0;
    volatile unsigned int DTIM1;
    volatile unsigned int DMAP0;
    volatile unsigned int DMAP1;
    volatile unsigned int CNFG;
    volatile unsigned int CCTRL;
    volatile unsigned int PORT;
    volatile unsigned int ICCTRL;
    unsigned int REV1[2];
    volatile unsigned int PSCR;
    volatile unsigned int CNTRINI;
} PWM_TypeDef;

#define PWM ((PWM_TypeDef *)0x4004c000)
/*==========================================================
GPIO
==========================================================*/
typedef struct
{
    volatile unsigned int  MSK;
    volatile const  unsigned int  PIN;
    volatile unsigned int  OUT;
    volatile  unsigned int  SET;
    volatile  unsigned int  CLR;
    volatile  unsigned int  NOT;
    volatile const  unsigned int  RESERVED0[2];
    volatile unsigned int  DIR;
    volatile unsigned int  IS;
    volatile unsigned int  IBE;
    volatile unsigned int  IEV;
    volatile unsigned int  IE;
    volatile const  unsigned int  RIS;
    volatile const  unsigned int  MIS;
    volatile  unsigned int  IC;
} GPIO_TypeDef;

#define GPIOA ((GPIO_TypeDef *)0x50000000)
#define GPIOB ((GPIO_TypeDef *)0x50010000)
#define GPIOC ((GPIO_TypeDef *)0x50020000)
/*==========================================================
FLASH
==========================================================*/
typedef struct
{
    volatile unsigned int FLASH_CMD;
    volatile unsigned int FLASH_DATA;
    volatile unsigned int FLASH_ADDR;
    volatile unsigned int FLASH_RDCYC;
} FLASH_TypeDef;

#define FLASH ((FLASH_TypeDef *)0x50060000)
/*==========================================================
Cortex-M0 Core Periph Register Define
==========================================================*/
/*==========================================================
Nested Vectored Interrupt Controller (NVIC)
==========================================================*/
typedef struct
{
    volatile unsigned int ISER[1];
    unsigned int RESERVED0[31];
    volatile unsigned int ICER[1];
    unsigned int RSERVED1[31];
    volatile unsigned int ISPR[1];
    unsigned int RESERVED2[31];
    volatile unsigned int ICPR[1];
    unsigned int RESERVED3[31];
    unsigned int RESERVED4[64];
    volatile unsigned int IPR[8];
}  NVIC_Type;

#define NVIC ((NVIC_Type *)0xE000E100)
/*=============================Copyright belongs to ZhangFeiShiZhanDianZi=============================*/
