/*******************************
** 版权:   
** 文件名:
** 版本：
** 工作环境:
** 作者:      
** 生成日期:
** 功能:     
** 相关文件:
** 修改日志:  2020.9.15: 调整了UartLowPower函数中的端口设置,优化了模组功耗.
*****************************/
#include "hc32l12x_reg.h"
#include "BleUartModule.h"
#include "BLEM_Def.h"

extern void Delayms(unsigned short n);
extern void Delayus(unsigned short n);

extern char DeepSleep;        /*用于标识当前的DeepSleep状态，为1表示进入低功耗状态，为0表示退出低功耗状态*/

#if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)    

/****************************
Function:    BleUartTxStr_ 
Description: 
Input:                
Return:      
Others:      1）本函数对应4194304的主频
             2）本函数不优化
             主程序中选择UartTxStr_而不是UartTxStr接口，是因为：
             曾经有一块样板（HM609A模组，曾用表号2504181），每5分钟上报测试中，UartTxStr接口出现间隔时间不一致的情况，有时间隔都大于30分钟无上报
             更换UartTxStr_接口后，上报间隔正常.
********************************/
void _NOP392c()
{   
	for(char i = 0; i < 48; i++)
	{
		__asm volatile ("NOP");
	}
	
	__asm volatile ("NOP");         //n1    
	__asm volatile ("NOP");         //n2
}

void _NOP399c()
{   
	for(char i = 0; i < 48; i++)
	{
		__asm volatile ("NOP");
	}
	
	__asm volatile ("NOP");         //n1    
	__asm volatile ("NOP");         //n2
	__asm volatile ("NOP");         //n3
	__asm volatile ("NOP");         //n4
	__asm volatile ("NOP");         //n5
	__asm volatile ("NOP");         //n6
	__asm volatile ("NOP");         //n7
	__asm volatile ("NOP");         //n8
	__asm volatile ("NOP");         //n9
}

/****************************
Function:    BleUart115200TxStr_ 
Description: 
Input:                
Return:      
Others:      1）本函数对应4194304的主频
             2）本函数不优化
********************************/
void _NOP17c(void)
{   
	__asm volatile ("NOP");    //1
	__asm volatile ("NOP");    //2
	__asm volatile ("NOP");    //3
	__asm volatile ("NOP");    //4
	__asm volatile ("NOP");    //5
	__asm volatile ("NOP");    //6
    __asm volatile ("NOP");    //7
	__asm volatile ("NOP");    //8
	__asm volatile ("NOP");    //9
	__asm volatile ("NOP");    //10
	__asm volatile ("NOP");    //11
	__asm volatile ("NOP");    //12
}

/****************************
Function:   BlePinReset  
Description: BLE模组端口复位.  
Input:                            
Return:      
Others:     
********************************/
void BlePinReset(void)
{	
	BLE_CONN_IND_PxADS &= ~BLE_CONN_IND_P;  //数字端口
	BLE_CONN_IND_PxDIR |= BLE_CONN_IND_P;   //输入
     
	BLE_PWRCTL_PxADS &= ~BLE_PWRCTL_P;  //数字端口
	BLE_PWRCTL_PxDIR &= ~BLE_PWRCTL_P;  //输出
	BLE_PWRCTL_PxBCLR |= BLE_PWRCTL_P;  //休眠控制引脚,置低：唤醒模组，并且不允许模组进入休眠状态        
	
	BLE_RSTN_PxADS &= ~BLE_RSTN_P;  //数字端口
    BLE_RSTN_PxDIR &= ~BLE_RSTN_P;  //输出
    BLE_RSTN_PxBCLR |= BLE_RSTN_P;
    Delayms(2); 
    BLE_RSTN_PxBSET |= BLE_RSTN_P;
    Delayms(255);                             //LSD4BT-E66模组上电初始化时序时间<= 250ms.   
}


/****************************
Function:     BleUartPortInit()
Description:  初始化端口
Input:        no
Output:       no
Return:       no
Others:       设置P1.1为Rx，
              设置P1.0为Tx.
********************************/
void BleUartPortInit(void)
{   //   
	PERI_CLKEN0 |= CLK_GPIO;
	
    #if BLE_LPUART0_RX_P 
	BLE_LPUART0_RX_PxSEL = BLE_LPUART0_RX_PxSEL_LPUART0_RXD;  
	BLE_LPUART0_RX_PxADS &= ~BLE_LPUART0_RX_P;   //数字端口	
	BLE_LPUART0_RX_PxDIR |= BLE_LPUART0_RX_P;    //输入		
	
	BLE_LPUART0_TX_PxSEL = 0;  //GPIO	
	BLE_LPUART0_TX_PxADS &= ~BLE_LPUART0_TX_P;   //数字端口
	BLE_LPUART0_TX_PxDIR &= ~BLE_LPUART0_TX_P;   //输出
	BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //输出高电平	
    #endif

    #if BLE_LPUART1_RX_P
	BLE_LPUART1_RX_PxSEL = BLE_LPUART1_RX_PxSEL_LPUART1_RXD;  
	BLE_LPUART1_RX_PxADS &= ~BLE_LPUART1_RX_P;   //数字端口	
	BLE_LPUART1_RX_PxDIR |= BLE_LPUART1_RX_P;    //输入		
	
	BLE_LPUART1_TX_PxSEL = 0;  //GPIO
	BLE_LPUART1_TX_PxADS &= ~BLE_LPUART1_TX_P;   //输出
	BLE_LPUART1_TX_PxDIR &= ~BLE_LPUART1_TX_P;   //输出
	BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //输出高电平
    #endif
}

/****************************
Function:     BleUartLowPower
Description:  休眠后设置端口状态，便于低功耗控制
Input:        
Return:      
Others:     
********************************/
void BleUartLowPower(void)
{   //
    #if BLE_LPUART0_RX_P
	BLE_LPUART0_RX_PxSEL = 0;  //GPIO
	BLE_LPUART0_RX_PxDIR |= BLE_LPUART0_RX_P;     //输入	
	BLE_LPUART0_RX_PxADS |= BLE_LPUART0_RX_P;   //模拟端口	

	BLE_LPUART0_TX_PxSEL = 0;  //GPIO	
	BLE_LPUART0_TX_PxDIR &= ~BLE_LPUART0_TX_P;   //输出
	BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //高电平
		
	//BLE_LPUART0_TX_PxDIR |= BLE_LPUART0_TX_P;   //输入
	//BLE_LPUART0_TX_PxADS |= BLE_LPUART0_TX_P;   //模拟端口	
    #endif

    #if BLE_LPUART1_RX_P
	BLE_LPUART1_RX_PxSEL = 0;  //GPIO
	BLE_LPUART1_RX_PxDIR |= BLE_LPUART1_RX_P;     //输入
	
	BLE_LPUART1_TX_PxSEL = 0;  //GPIO	
	BLE_LPUART1_TX_PxDIR &= ~BLE_LPUART1_TX_P;   //输出
	BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //高电平
    #endif
}

/****************************
Function:     BleUartRxPrepare
Description:  准备接收.
Input:        
Return:      
Others:     
********************************/     
#if BLE_LPUART0_RX_P
void BleUartRxPrepare()
{   
	if(BLE_PWRCTL_PxOUT & BLE_PWRCTL_P)
	{
		BLE_PWRCTL_PxBCLR |= BLE_PWRCTL_P;   //休眠控制引脚,置低：唤醒模组，并且不允许模组进入休眠状态 		
	}

	if(BLE_LPUART0_RX_PxSEL == 0)   //GPIO
    {   
		BleUartPortInit();  
    }
	
    //BleUartRxOk = 0;
    //
    BleUartOffset = 0;

    BleUartFlg = BLE_UART_WAIT;  
	
	PERI_CLKEN0 |= CLK_LPUART0;
	
	NVIC_ISER |= IRQ_LPUART0;    /* 中断#8 */
	NVIC_IPR2 |= BIT6;           /* IRQ_LPUART0 - 对应优先级1 -  */
	
	//NVIC_ISER |= IRQ_LPUART1;    /* 中断#9 */
	//NVIC_IPR2 |= BITE;           /* IRQ_LPUART1 - 对应优先级1 -  */

	//LPUART0_SCON = LPUART_RCIE + LPUART_B8CONT0/*硬件偶校验*/ + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
	//LPUART0_SCON = LPUART_RCIE + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
	
	//需要奇偶效验选择mode3，不需要选择mode1.
	LPUART0_SCON = LPUART_RCIE + LPUART_REN /*接收/发送*/ + LPUART_SM0 /*mode1*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   	
	LPUART0_SCNT = 1;             //通过《HC32L130_HC32L136系列用户手册Rev1.5.pdf》P672页公式计算，BaudRate = 9600; Freq = 38400; OVER = 4; 计算得到SCNT = 1

	//LPUART0_SCON = LPUART_RCIE + LPUART_REN + LPUART_OVER1 + LPUART_SM0 + LPUART_SM1;   
	//LPUART0_SCNT = 104;   //数据从数据手册查找
	LPUART0_ICR = 0;
	
	__asm("CPSIE I");   //用于开启全局中断，使能所有可屏蔽中断。
}
#endif

#if BLE_LPUART1_RX_P
void BleUartRxPrepare()
{   
	if(BLE_PWRCTL_PxOUT & BLE_PWRCTL_P)
	{
		BLE_PWRCTL_PxBCLR |= BLE_PWRCTL_P;   //休眠控制引脚,置低：唤醒模组，并且不允许模组进入休眠状态 		
	}

	if(BLE_LPUART1_RX_PxSEL == 0)   //GPIO
    {   
		BleUartPortInit();  
    }
	
    BleUartRxOk = 0;
    //
    BleUartOffset = 0;

    BleUartFlg = BLE_UART_WAIT;  
	
	PERI_CLKEN |= CLK_LPUART1;
	
	//NVIC_ISER |= IRQ_LPUART0;    /* 中断#8 */
	//NVIC_IPR2 |= BIT6;           /* IRQ_LPUART0 - 对应优先级1 -  */
	
	NVIC_ISER |= IRQ_LPUART1;    /* 中断#9 */
	NVIC_IPR2 |= BITE;           /* IRQ_LPUART1 - 对应优先级1 -  */

	//LPUART1_SCON = LPUART_RCIE + LPUART_B8CONT0/*硬件偶校验*/ + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
	//LPUART1_SCON = LPUART_RCIE + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
	
	//需要奇偶效验选择mode3，不需要选择mode1.
	LPUART1_SCON = LPUART_RCIE + LPUART_REN /*接收/发送*/ + LPUART_SM0 /*mode1*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   	
	LPUART1_SCNT = 1;             //通过《HC32L130_HC32L136系列用户手册Rev1.5.pdf》P672页公式计算，BaudRate = 9600; Freq = 38400; OVER = 4; 计算得到SCNT = 1

	//LPUART1_SCON = LPUART_RCIE + LPUART_REN + LPUART_OVER1 + LPUART_SM0 + LPUART_SM1;   
	//LPUART1_SCNT = 104;   //数据从数据手册查找
	LPUART1_ICR = 0;

	__asm("CPSIE I");   //用于开启全局中断，使能所有可屏蔽中断。
}
#endif

/****************************
Function:     UartRegInit
Description:  The recommended eUSCI_A initialization/reconfiguration process is: 
              1. Set UCSWRST (BIS.B #UCSWRST,&UCAxCTL1). 
              2. Initialize all eUSCI_A registers while UCSWRST = 1 (including UCAxCTL1). 
              3. Configure ports. 
              4. Clear UCSWRST by software (BIC.B #UCSWRST,&UCAxCTL1). 
              5. Enable interrupts (optional) using UCRXIE or UCTXIE.                            
Input:        
Return:      
Others:     
********************************/
void BleUartStop(void)
{
	#if BLE_LPUART0_RX_P 
	LPUART0_SCON = 0;    
	LPUART0_SCNT = 0;   
	PERI_CLKEN0 &= ~CLK_LPUART0;
    #endif

	#if BLE_LPUART1_RX_P
	LPUART1_SCON = 0;    
	LPUART1_SCNT = 0;   
	PERI_CLKEN &= ~CLK_LPUART1;
    #endif

    BleUartFlg = BLE_UART_STOP;    
	BleUartLowPower();  	
}

/****************************
Function:    BleUart115200TxStr_ 
Description: 
Input:                
Return:      
Others:      1）本函数对应4194304的主频
             2）本函数不优化
********************************/
#if BLE_LPUART0_RX_P
void BleUart115200Tx_(void)
{
	if(BLE_PWRCTL_PxOUT & BLE_PWRCTL_P)
	{
		BLE_PWRCTL_PxBCLR |= BLE_PWRCTL_P;		    //休眠控制引脚,置低：唤醒模组，并且不允许模组进入休眠状态 		
	}

	if(BLE_LPUART0_RX_PxSEL == 0)   //GPIO
    {   
		BleUartPortInit();  
    }
	
	BleUartFlg = BLE_UART_TX_ING; 	
    BleUartOffset = 0;  

    while(1)
    {
        if(BleUartOffset >= BleUartLength)   //  10 / 11
		{
			BleUartFlg = BLE_UART_TX_OK;
            break;
		}
		else
        {
			//起始符 - 低电平
			BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;        // 7   
			
			_NOP17c(); 
			
			//DATA.bit0
			if(BleUartBuf[BleUartOffset] & BIT0)      // 10 / 11     （不跳转为10cyc，跳转到else则为11cyc，这里统一用11计算，不跳转初补1cyc）
			{	
				__asm volatile ("NOP");         //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;    //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit1
			if(BleUartBuf[BleUartOffset] & BIT1)      //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit2
			if(BleUartBuf[BleUartOffset] & BIT2)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit3
			if(BleUartBuf[BleUartOffset] & BIT3)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    //__asm volatile ("NOP");         //1   (通过仿真观测到 if(BleUartBuf[BleUartOffset] & BIT4) 的周期数和其它的不同，所以这里减一
			
			//DATA.bit4
			if(BleUartBuf[BleUartOffset] & BIT4)     //9 / 10
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit5
			if(BleUartBuf[BleUartOffset] & BIT5)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;    //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit6
			if(BleUartBuf[BleUartOffset] & BIT6)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;    //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit7
			if(BleUartBuf[BleUartOffset] & BIT7)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;    //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//
			__asm volatile ("NOP");         //n1    
		    __asm volatile ("NOP");         //n2
			__asm volatile ("NOP");         //n3
		    __asm volatile ("NOP");         //n4
			__asm volatile ("NOP");         //n5
		    __asm volatile ("NOP");         //n6
			__asm volatile ("NOP");         //n7
		    __asm volatile ("NOP");         //n8
			__asm volatile ("NOP");         //n9     

			//结束符 - 高电平
			BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;       //5  
            BleUartOffset++;                      //9
			//
			__asm volatile ("NOP");         //n1    
		    __asm volatile ("NOP");         //n2
			__asm volatile ("NOP");         //n3
		    __asm volatile ("NOP");         //n4
			__asm volatile ("NOP");         //n5
		    __asm volatile ("NOP");         //n6
			__asm volatile ("NOP");         //n7
		    __asm volatile ("NOP");         //n8
			__asm volatile ("NOP");         //n9     
			__asm volatile ("NOP");         //n10      
        }
    }	
}
#endif

#if BLE_LPUART1_RX_P
void BleUart115200Tx_(void)
{
	if(BLE_PWRCTL_PxOUT & BLE_PWRCTL_P)
	{
		BLE_PWRCTL_PxBCLR |= BLE_PWRCTL_P;		    //休眠控制引脚,置低：唤醒模组，并且不允许模组进入休眠状态 		
	}

	if(BLE_LPUART1_RX_PxSEL == 0)   //GPIO
    {   
		BleUartPortInit();  
    }
	
	BleUartFlg = BLE_UART_TX_ING; 	
    BleUartOffset = 0;  

    while(1)
    {
        if(BleUartOffset >= BleUartLength)   //  10 / 11
		{
			BleUartFlg = BLE_UART_TX_OK;
            break;
		}
		else
        {
			//起始符 - 低电平
			BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;        // 7   
			
			_NOP17c(); 
			
			//DATA.bit0
			if(BleUartBuf[BleUartOffset] & BIT0)      // 10 / 11     （不跳转为10cyc，跳转到else则为11cyc，这里统一用11计算，不跳转初补1cyc）
			{	
				__asm volatile ("NOP");         //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;    //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit1
			if(BleUartBuf[BleUartOffset] & BIT1)      //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit2
			if(BleUartBuf[BleUartOffset] & BIT2)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit3
			if(BleUartBuf[BleUartOffset] & BIT3)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    //__asm volatile ("NOP");         //1   (通过仿真观测到 if(BleUartBuf[BleUartOffset] & BIT4) 的周期数和其它的不同，所以这里减一
			
			//DATA.bit4
			if(BleUartBuf[BleUartOffset] & BIT4)     //9 / 10
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit5
			if(BleUartBuf[BleUartOffset] & BIT5)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;    //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit6
			if(BleUartBuf[BleUartOffset] & BIT6)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;    //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit7
			if(BleUartBuf[BleUartOffset] & BIT7)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;    //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//
			__asm volatile ("NOP");         //n1    
		    __asm volatile ("NOP");         //n2
			__asm volatile ("NOP");         //n3
		    __asm volatile ("NOP");         //n4
			__asm volatile ("NOP");         //n5
		    __asm volatile ("NOP");         //n6
			__asm volatile ("NOP");         //n7
		    __asm volatile ("NOP");         //n8
			__asm volatile ("NOP");         //n9     

			//结束符 - 高电平
			BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;       //5  
            BleUartOffset++;                      //9
			//
			__asm volatile ("NOP");         //n1    
		    __asm volatile ("NOP");         //n2
			__asm volatile ("NOP");         //n3
		    __asm volatile ("NOP");         //n4
			__asm volatile ("NOP");         //n5
		    __asm volatile ("NOP");         //n6
			__asm volatile ("NOP");         //n7
		    __asm volatile ("NOP");         //n8
			__asm volatile ("NOP");         //n9     
			__asm volatile ("NOP");         //n10      
        }
    }	
}
#endif

/****************************
Function:    BleUartTx_ 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
#if BLE_LPUART0_RX_P
void BleUartTx_(void)
{		
	if(BLE_PWRCTL_PxOUT & BLE_PWRCTL_P)
	{
		BLE_PWRCTL_PxBCLR |= BLE_PWRCTL_P;		    //休眠控制引脚,置低：唤醒模组，并且不允许模组进入休眠状态 		
	}

	if(BLE_LPUART0_RX_PxSEL == 0)   //GPIO
    {   
		BleUartPortInit();  
    }

	LPUART0_SCON = 0;    
	LPUART0_SCNT = 0;  
	
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
	
	BleUartFlg = BLE_UART_TX_ING; 	
    BleUartOffset = 0;  

    while(1)
    {
        if(BleUartOffset >= BleUartLength)   //  10 / 11
		{
			BleUartFlg = BLE_UART_TX_OK;
            break;
		}
		else
        {
			//起始符 - 低电平
			BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;        // 7   
			
			_NOP399c(); 
			
			//DATA.bit0
			if(BleUartBuf[BleUartOffset] & BIT0)      // 10 / 11     （不跳转为10cyc，跳转到else则为11cyc，这里统一用11计算，不跳转初补1cyc）
			{	
				__asm volatile ("NOP");         //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;    //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit1
			if(BleUartBuf[BleUartOffset] & BIT1)      //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit2
			if(BleUartBuf[BleUartOffset] & BIT2)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit3
			if(BleUartBuf[BleUartOffset] & BIT3)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    //__asm volatile ("NOP");         //1   (通过仿真观测到 if(BleUartBuf[BleUartOffset] & BIT4) 的周期数和其它的不同，所以这里减一
			
			//DATA.bit4
			if(BleUartBuf[BleUartOffset] & BIT4)     //9 / 10
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;   //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit5
			if(BleUartBuf[BleUartOffset] & BIT5)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;    //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit6
			if(BleUartBuf[BleUartOffset] & BIT6)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;    //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit7
			if(BleUartBuf[BleUartOffset] & BIT7)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;    //7
			}
			else
			{
				BLE_LPUART0_TX_PxBCLR |= BLE_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//
			__asm volatile ("NOP");         //n1    
		    __asm volatile ("NOP");         //n2
			__asm volatile ("NOP");         //n3
		    __asm volatile ("NOP");         //n4
			__asm volatile ("NOP");         //n5
		    __asm volatile ("NOP");         //n6
			__asm volatile ("NOP");         //n7
		    __asm volatile ("NOP");         //n8
			__asm volatile ("NOP");         //n9     

			//结束符 - 高电平
			BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;       //5  
            BleUartOffset++;                      //9
			//
//			__asm volatile ("NOP");         //n1    
//		    __asm volatile ("NOP");         //n2
//			__asm volatile ("NOP");         //n3
//		    __asm volatile ("NOP");         //n4
//			__asm volatile ("NOP");         //n5
//		    __asm volatile ("NOP");         //n6
//			__asm volatile ("NOP");         //n7
//		    __asm volatile ("NOP");         //n8
//			__asm volatile ("NOP");         //n9     
//			__asm volatile ("NOP");         //n10 
			
			_NOP392c(); 
			
        }
    }
    
    //
    //BLE_LPUART0_TX_PxSEL |= BLE_LPUART0_TX_P;
    BLE_LPUART0_TX_PxBSET |= BLE_LPUART0_TX_P;
    //BLE_LPUART0_TX_PxDIR |= BLE_LPUART0_TX_P;   
	
	__asm("CPSIE I");   //用于开启全局中断，使能所有可屏蔽中断。
}
#endif

#if BLE_LPUART1_RX_P
void BleUartTx_(void)
{		
	if(BLE_PWRCTL_PxOUT & BLE_PWRCTL_P)
	{
		BLE_PWRCTL_PxBCLR |= BLE_PWRCTL_P;		    //休眠控制引脚,置低：唤醒模组，并且不允许模组进入休眠状态 		
	}

	if(BLE_LPUART1_RX_PxSEL == 0)   //GPIO
    {   
		BleUartPortInit();  
    }

	LPUART1_SCON = 0;    
	LPUART1_SCNT = 0;  
	
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
	
	BleUartFlg = BLE_UART_TX_ING; 	
    BleUartOffset = 0;  

    while(1)
    {
        if(BleUartOffset >= BleUartLength)   //  10 / 11
		{
			BleUartFlg = BLE_UART_TX_OK;
            break;
		}
		else
        {
			//起始符 - 低电平
			BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;        // 7   
			
			_NOP399c(); 
			
			//DATA.bit0
			if(BleUartBuf[BleUartOffset] & BIT0)      // 10 / 11     （不跳转为10cyc，跳转到else则为11cyc，这里统一用11计算，不跳转初补1cyc）
			{	
				__asm volatile ("NOP");         //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;    //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit1
			if(BleUartBuf[BleUartOffset] & BIT1)      //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit2
			if(BleUartBuf[BleUartOffset] & BIT2)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit3
			if(BleUartBuf[BleUartOffset] & BIT3)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    //__asm volatile ("NOP");         //1   (通过仿真观测到 if(BleUartBuf[BleUartOffset] & BIT4) 的周期数和其它的不同，所以这里减一
			
			//DATA.bit4
			if(BleUartBuf[BleUartOffset] & BIT4)     //9 / 10
			{
				__asm volatile ("NOP");        //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;   //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit5
			if(BleUartBuf[BleUartOffset] & BIT5)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;    //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit6
			if(BleUartBuf[BleUartOffset] & BIT6)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;    //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit7
			if(BleUartBuf[BleUartOffset] & BIT7)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;    //7
			}
			else
			{
				BLE_LPUART1_TX_PxBCLR |= BLE_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//
			__asm volatile ("NOP");         //n1    
		    __asm volatile ("NOP");         //n2
			__asm volatile ("NOP");         //n3
		    __asm volatile ("NOP");         //n4
			__asm volatile ("NOP");         //n5
		    __asm volatile ("NOP");         //n6
			__asm volatile ("NOP");         //n7
		    __asm volatile ("NOP");         //n8
			__asm volatile ("NOP");         //n9     

			//结束符 - 高电平
			BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;       //5  
            BleUartOffset++;                      //9
			//
//			__asm volatile ("NOP");         //n1    
//		    __asm volatile ("NOP");         //n2
//			__asm volatile ("NOP");         //n3
//		    __asm volatile ("NOP");         //n4
//			__asm volatile ("NOP");         //n5
//		    __asm volatile ("NOP");         //n6
//			__asm volatile ("NOP");         //n7
//		    __asm volatile ("NOP");         //n8
//			__asm volatile ("NOP");         //n9     
//			__asm volatile ("NOP");         //n10 
			
			_NOP392c(); 
			
        }
    }
    
    //
    //BLE_LPUART1_TX_PxSEL |= BLE_LPUART1_TX_P;
    BLE_LPUART1_TX_PxBSET |= BLE_LPUART1_TX_P;
    //BLE_LPUART1_TX_PxDIR |= BLE_LPUART1_TX_P;   
	
	__asm("CPSIE I");   //用于开启全局中断，使能所有可屏蔽中断。
}
#endif

/****************************
Function:    usart0_rx 
Description: 字串格式：-<CR><LF><跟AT指令相关的字符串><CR><LF>   
Input:       
Return:      
Others:     
********************************/
#if BLE_LPUART0_RX_P
void LPUART0_IRQHandler(void)
{   
	if(LPUART0_ISR & LPUART_RC)     //LPUART0数据接收	
    {
		LPUART0_ICR &= ~LPUART_RCCF;	
		BleUartBuf[BleUartOffset] = (char)(LPUART0_SBUF & 0xFF);  

		if(BleUartOffset < BLE_UARTBUF_LEN - 2)
		{   //
			BleUartOffset++;
		}
		
		switch(BleUartOffset)
		{
		case 1:  //第1个字节,起始符,0x04
			if(BleUartBuf[0] != 0x04)
			{   //
				BleUartRxPrepare();	
			}
			break;
		case 2:  //第2个字节,起始符,0xFC
			if(BleUartBuf[1] != 0xFC)
			{   //
				BleUartRxPrepare();
			}
			break;
		case 3:  //第3个字节,指令ID
			cmdId = BleUartBuf[2];

			break;
		case 4:  //第4个字节,指令长度.
			cmdLen = BleUartBuf[3];
			break;
		default:
			if(BleUartBuf[3] == BleUartOffset - 4)
			{   //第5个字节,执行状态
				//第6个字节起 - > 应答数据.
				BleUartFlg = BLE_UART_RX_OK;
				//BleUartRxOk = 1;
				SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
				DeepSleep = 0;  
			}
			break;               
		}
	}       
}
#endif

#if BLE_LPUART1_RX_P
void LPUART1_IRQHandler(void)
{   
	if(LPUART1_ISR & LPUART_RC)     //LPUART1数据接收	
    {
		LPUART1_ICR &= ~LPUART_RCCF;	
		BleUartBuf[BleUartOffset] = (char)(LPUART1_SBUF & 0xFF);  

		if(BleUartOffset < BLE_UARTBUF_LEN - 2)
		{   //
			BleUartOffset++;
		}
		
		switch(BleUartOffset)
		{
		case 1:  //第1个字节,起始符,0x04
			if(BleUartBuf[0] != 0x04)
			{   //
				BleUartRxPrepare();	
			}
			break;
		case 2:  //第2个字节,起始符,0xFC
			if(BleUartBuf[1] != 0xFC)
			{   //
				BleUartRxPrepare();
			}
			break;
		case 3:  //第3个字节,指令ID
			cmdId = BleUartBuf[2];

			break;
		case 4:  //第4个字节,指令长度.
			cmdLen = BleUartBuf[3];
			break;
		default:
			if(BleUartBuf[3] == BleUartOffset - 4)
			{   //第5个字节,执行状态
				//第6个字节起 - > 应答数据.
				BleUartFlg = BLE_UART_RX_OK;
				BleUartRxOk = 1;
				SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
				DeepSleep = 0;  
			}
			break;               
		}
	}       
}
#endif

/****************************
Function:    BleUartTx_ 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
void BleUartTxStr_(char* buf)
{
    BleUartLength = 0;
    
    for(int i = 0; i < BLE_UARTBUF_LEN - 2; i++)
    {
        if(*buf == '\0')
            break;
        
        BleUartBuf[BleUartLength] = *buf;
        BleUartLength++;
        buf++;
    }
    
    if(BleUartLength > BLE_UARTBUF_LEN - 2)
    {   //字节长度溢出。
        return;
    }

	BleUartTx_();
}

/****************************
Function:    UartTxData 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
void BleUartTxData_(char* data ,char len)
{
	for(char i = 0; i < len; i++)
    {
        BleUartBuf[i] = *data;
        data++;
    }
	
	BleUartLength = len;	
	BleUartTx_();
}

/****************************
Function:    BleUart115200TxStr_ 
Description: 
Input:                
Return:      
Others:      1）本函数对应4194304的主频
             2）本函数不优化
********************************/
void BleUart115200TxStr_(char* buf)
{
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
	
    BleUartLength = 0;
    
    for(int i = 0; i < BLE_UARTBUF_LEN - 2; i++)
    {
        if(*buf == '\0')
            break;
        
        BleUartBuf[BleUartLength] = *buf;
        BleUartLength++;
        buf++;
    }
    
    if(BleUartLength > BLE_UARTBUF_LEN - 2)
    {   //字节长度溢出。
        return;
    }
	
	BleUart115200Tx_();
}

/****************************
Function:    UartTxData 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
void BleUart115200TxData_(char* data ,char len)
{
	for(char i = 0; i < len; i++)
    {
        BleUartBuf[i] = *data;
        data++;
    }
	
	BleUartLength = len;	
	BleUart115200Tx_();
}


#endif  //#if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)



