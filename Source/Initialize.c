/*=======================================================
描述      ：逆变器线上班前级推挽升压软件代码
版本      ：V1.00
单片机型号：ZFM32F030K6U
日期      ：2023.03.31
文件名    ：Initialize.c
功能描述  ：初始化
作者      ：张飞实战电子
单片机购买：淘宝搜索店铺"张飞电子企业店"
=========================================================*/
#include "..\Include\Initialize.h"
/*=======================================================*/
#pragma arm section code="UserSection"
/*=======================================================*/
void Initialize(void)
{
	McuInitialize();
	AppInitialize();
}	
/*=======================================================*/
static void McuInitialize(void)
{
    McuSysClockInit();
	McuGpioInit();
	McuIoCfgInit();
	McuAdcInit();
	McuPWMInit();
    McuUartInit();
    NvicInitialize();
}
/*=======================================================*/
static void AppInitialize(void)
{
    DisPlayInitialize();
    KeyInitialize();
    FanInitialize();
    PwmInitialize();
    ProtectInitialize();
}
/*=======================================================*/
static void McuSysClockInit(void)
{
    FLASH -> FLASH_RDCYC |= 0x00000001;

    SYSCFG -> SYSAHBCLKDIV = 0x00000001;    
}
/*=======================================================*/
static void McuIoCfgInit(void)
{
	/* Configure PA0 PA1 PA5 PA7(ADC ) as analog mode*/
	//Iin
	IOCFG -> PIOA[0] = 0x00000102;
	//DCbus
	IOCFG -> PIOA[1] = 0x00000102;
    
     //VFB
    IOCFG -> PIOA[5] = 0x00000103;
    //temp
	IOCFG -> PIOA[7] = 0x00000106;
    
    //PWM_FAULT1---PA6
    IOCFG -> PIOA[6] = 0x00000001;
    
	//PA10---PWM_OUT4;PB1----PWM_OUT5
	IOCFG -> PIOA[10] = 0x00000221;
	IOCFG -> PIOB[1] = 0x00000221;
    
	//LED301---PB3;LED300---PB4
	IOCFG -> PIOB[3] = 0x00000220;
	IOCFG -> PIOB[4] = 0x00000220;
    
	//KEY----PC0
	IOCFG -> PIOC[0] = 0x00000220;

	//Iocp--PA12
	IOCFG -> PIOA[12] = 0x00000220;

	//FAN---PB0
	IOCFG -> PIOB[0] = 0x00000220;
    
	//UART1-PA2/PA3
	IOCFG -> PIOA[2] = 0x00000223;
	IOCFG -> PIOA[3] = 0x00000233;
    
	//UART2-PB6/PB7
	IOCFG -> PIOB[7] = 0x00000232;
    IOCFG -> PIOB[6] = 0x00000222;
}
/*=======================================================*/
static void McuGpioInit(void)
{
	//LED301---PB3;LED300---PB4
	GPIOB -> DIR |= 0x00000008;  
	GPIOB -> DIR |= 0x00000010;  
	
	//KEY----PC0
	GPIOC -> DIR &= 0xfffffffe; 
    
    GPIOA -> DIR &= 0xFFFFEFFF;
    
	//FAN---PB0
	GPIOB -> DIR |= 0x00000001;
    
}
/*=======================================================*/
static void McuAdcInit(void)
{
	unsigned int Temp;
	//第一步：ADC模块上电
	SYSCFG -> PDRUNCFG &= 0xffffffef; //ADC_PD = 0 ADC模块上电
	ADC -> CR = 0;
	//第二步：ADC时钟设置16M
	ADC -> CR |= 0x00000300;
	
	//等待配置时间
	Temp=0xff;
	while(Temp--);
	
	//第三步：时钟选择 外部时钟,SCMODE = 1
	ADC -> CR |= 0x20000000;	
	//第四步：等待ADC准备好
	do
	{
        Temp = ADC -> STAT;
        Temp &= 0x00200000;
	}while(Temp == 0);
	//第五步：设置ADC模式及触发边沿 上升沿--PWM--Trigger
	ADC -> CR |= 0x08000000;  
	//第六步：使能通道
    ADC -> CR |= 0x000000a3; 
	//第七步：选择通道
    ADC -> CHSEL = 0x76543210;
	
	ADC->INTEN |= 0x00000080;
}
/*=======================================================*/
static void NvicInitialize(void)
{
    //IRQ = 1,Priority = 0
    NVIC -> IPR[0] = 0x00000000;
    
    //IRQ = 9,Priority = 1
    NVIC -> IPR[2] = 0x00004000;
    
	NVIC -> ISER[0] = 0x00000002;
}
/*=======================================================*/
static void McuPWMInit(void)
{
	unsigned int Temp;
	
	//PWM模块寄存器配置
    PWM -> CTRL = 0x00800000;   // HALF = 0 PWMcounter=CMOD Trigger ADC
    PWM -> CMOD = 800;         //PWM周期寄存器配置 48MHz / 60K 
    
	PWM -> VAL4 = 400; 	        //VAL4占空比寄存器设置  
    
	PWM -> DTIM0 = 360;          
	PWM -> DTIM1 = 360;    
	
    PWM -> CNFG = 0x00002000;   //边沿对齐
    PWM -> CCTRL = 0;
    PWM -> ICCTRL = 0x00000010; //使能管脚输出
    PWM -> PSCR = 0x00000030;	//PWM比较输出极性  
    PWM -> CNTRINI = 0x00000000; 
	
	PWM -> CTRL &= 0xfffffffd;
	PWM -> CTRL |= 0x00000002; //LDOK = 1

	Temp = PWM -> CTRL;
	Temp = 0xfffffffd;
	PWM -> CTRL &= Temp; 	//LDOK = 0
    
    PWM -> CTRL |= 0x00000001; //PWMEN = 1	
	PWM -> CTRL |= 0x30000000; //OUT4EN = 1  OUT5EN = 1	
	PWM -> OUTCTRL = 0x00003000;//OUT4 OUT5--->PWMOFF
    
    PWM -> FCTRL = 0x00000016; //FAULT 0 IE
    PWM -> DMAP0 = 0x01010101;
    PWM -> DMAP1 = 0x00000101;
}
/*=======================================================*/
static void McuUartInit(void)
{
    //UART1  9600
    SYSCFG -> UART1CLKDIV = 8;
	//TXEN,RXEN
	UART1->CTRL |= 0x00C00000;
	UART1->BAUDDIV = 625;
	UART1->FIFOCLR |= 0x00000003;
}
/*=======================================================*/
#pragma arm section code
/*=========================Copyright belongs to ZhangFeiShiZhanDianZi=======================================*/
