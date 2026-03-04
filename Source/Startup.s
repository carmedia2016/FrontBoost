;=======================================================
;描述      ：逆变器线上班前级推挽升压软件代码
;版本      ：V1.00
;单片机型号：ZFM32F030K6U
;日期      ：2023.03.31
;文件名    ：Startup.s
;功能描述  ：启动文件
;作者      ：张飞实战电子
;单片机购买：淘宝搜索店铺"张飞电子企业店"
;=========================================================
	AREA	RESET,CODE,READONLY	    
;==========================================================	
	GLOBAL	Reset_Handler
    GLOBAL	ADC_IRQHandler
    GLOBAL  PWM_FAULT_IRQHandler    
    GLOBAL	__Vectors
;==========================================================        
    EXTERN	Main
	EXTERN  AdcInt
    EXTERN  FaultInt
;==========================================================
__Vectors       
	DCD     0x10001000				  ; 00H-03H
    DCD     Reset_Handler             ; Reset Handler 04H-7H
    DCD     0	               		  ; NMI Handler	  08H-0bH
    DCD     0         				  ; HardFault Handler 0cH-0fH
    DCD     0                         ; Reserved	10H-13H
    DCD     0                         ; Reserved	14H-17H
    DCD     0                         ; Reserved	18H-1BH
    DCD     0                         ; Reserved	1CH-1FH
    DCD     0                         ; Reserved	20H-23H
    DCD     0                         ; Reserved
    DCD     0                         ; Reserved
    DCD     0                         ; SVCall Handler
    DCD     0                         ; Reserved
    DCD     0                         ; Reserved
    DCD     0                         ; PendSV Handler
    DCD     0                         ; SysTick Handler
    ; External Interrupts
    DCD     0	;WAKEUP_IRQHandler    ; 16+ 0: Wakeup 0	 Handler
    DCD     PWM_FAULT_IRQHandler	;PWM_FAULT_IRQHandler ; 16+ 1: PWM Fault interrupt	Handler
    DCD     0	;I2C_IRQHandler       ; 16+ 2: I2C	interrupt	Handler
    DCD     0	;TIME6_IRQHandler     ; 16+3, 16-bit Timer0 Interrupt Handler 
    DCD     0	;TIME7_IRQHandler     ; 16+4, 16-bit Timer1 Interrupt Handler
    DCD     0   ; 16+5,  16-bit Timer2 Interrupt Handler
    DCD     0   ; 16+6,  16-bit Timer3 Interrupt Handler
    DCD     0	;UART1_IRQHandler     ; 16+7,  UART1 Interrupt Handler   
    DCD     0	;UART2_IRQHandler     ; 16+8,  UART2 Interrupt Handler    
    DCD     ADC_IRQHandler       ; 16+9,  A/D Converter Interrupt Handler
    DCD     0	;WDT_IRQHandler       ; 16+10, Watchdog timer Interrupt Handler   
    DCD     0	;BOD_IRQHandler       ; 16+11, Brown Out Detect(BOD) Interrupt Handler
    DCD     0   ; 16+12, External Interrupt 0 Interrupt Handler
    DCD     0	;GPIOB_IRQHandler     ; 16+13, External Interrupt 1 Interrupt Handler
    DCD     0	;GPIOC_IRQHandler     ; 16+14, External Interrupt 2 Interrupt Handler
    DCD     0	;RTC_IRQHandler       ; 16+15, RTC Interrupt Handler           
    DCD     0	;SPI_IRQHandler       ; 16+16, SSP Interrupt Handler           
    DCD     0	;PWM_TIMER_IRQHandler ; 16+17, PWM Timer Interrupt Handler     
    DCD     0                         ; 16+18: Reserved                
    DCD     0                         ; 16+19: : Reserved
    DCD     0                         ; 16+20: Reserved                
    DCD     0                         ; 16+21: Reserved
    DCD     0                         ; 16+22: Reserved                
    DCD     0                         ; 16+23: Reserved
    DCD     0						  ; 16+24: Reserved
    DCD     0                         ; 16+25: Reserved
    DCD     0                         ; 16+26: Reserved
    DCD     0                         ; 16+27: Reserved
    DCD     0						  ; 16+28: Reserved
    DCD     0                         ; 16+29: Reserved
    DCD     0                         ; 16+30: Reserved
    DCD     0                         ; 16+31: Reserved       
;==========================================================
Reset_Handler PROC
	
	;RAM from 0x10000000 to 0x10000FFF 4K
	
    LDR		R0,=0x10000000	
	LDR		R1,=0
	LDR		R2,=0x10001000
	
Ram_Clear0
	STR		R1,[R0]
	ADDS	R0,#4
	CMP		R0,R2
	BNE		Ram_Clear0

	LDR     R0, =Main
    BLX     R0 
    
    ENDP
        
ADC_IRQHandler PROC

	PUSH	{R0,LR}
    PUSH	{R4-R7}
	LDR     R0, =AdcInt
    BLX     R0
    POP		{R4-R7}
	POP		{R0,PC}
	
	ENDP
        
PWM_FAULT_IRQHandler PROC
    
    PUSH	{R0,LR}
    PUSH	{R4-R7}
	LDR     R0, =FaultInt
    BLX     R0
    POP		{R4-R7}
	POP		{R0,PC}
    
    ENDP
    NOP
;==========================================================        
	END
;=============================Copyright belongs to ZhangFeiShiZhanDianZi=============================	
