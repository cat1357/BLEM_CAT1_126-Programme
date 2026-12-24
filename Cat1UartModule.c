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
#include "Cat1UartModule.h"
#include "BLEM_Def.h"

extern char DeepSleep;        /*用于标识当前的DeepSleep状态，为1表示进入低功耗状态，为0表示退出低功耗状态*/

/****************************
Function:     Cat1UartPortInit()
Description:  初始化端口
Input:        no
Output:       no
Return:       no
Others:       设置P1.1为Rx，
              设置P1.0为Tx.
********************************/
void Cat1UartPortInit(void)
{   //   
	PERI_CLKEN0 |= CLK_GPIO;

	CAT1_LPUART1_RX_PxSEL = CAT1_LPUART1_RX_PxSEL_LPUART1_RXD;
	CAT1_LPUART1_RX_PxADS &= ~CAT1_LPUART1_RX_P;    
	CAT1_LPUART1_RX_PxDIR |= CAT1_LPUART1_RX_P;    //输入	
	
	CAT1_LPUART1_TX_PxSEL = 0;
	CAT1_LPUART1_TX_PxADS &= ~CAT1_LPUART1_TX_P;    
	CAT1_LPUART1_TX_PxDIR &= ~CAT1_LPUART1_TX_P;    //输出
	CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //输出高电平
}

/****************************
Function:     Cat1UartRxPrepare
Description:  准备接收.
Input:        
Return:      
Others:     
********************************/  
void Cat1UartRxPrepare(char ackEnter)
{   
	Cat1UartPortInit();
	
	Cat1UartAckEnter = ackEnter;
    Cat1UartRxOk = 0;
    //
    Cat1UartOffset = 0;

    Cat1UartFlg = CAT1_UART_WAIT;  
	
	PERI_CLKEN0 |= CLK_LPUART1;
	

	NVIC_ISER |= IRQ_LPUART1;    /* 中断#9 */
	//NVIC_IPR2 |= BITE;           /* IRQ_LPUART1 - 对应优先级1 -  */
	NVIC_IPR2 |= BITE + BITF;   /* IRQ_LPUART1 - 对应优先级3 */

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
void Cat1UartStop(void)
{
	LPUART1_SCON = 0;    
	LPUART1_SCNT = 0;   
	PERI_CLKEN0 &= ~CLK_LPUART1;

    Cat1UartFlg = CAT1_UART_STOP;   
	
	//
//	CAT1_LPUART1_RX_PxSEL = 0;
//	CAT1_LPUART1_RX_PxDIR |= CAT1_LPUART1_RX_P;    //输入
//	CAT1_LPUART1_RX_PxADS |= CAT1_LPUART1_RX_P;    
//
//	CAT1_LPUART1_TX_PxSEL = 0;
//	CAT1_LPUART1_TX_PxDIR |= CAT1_LPUART1_TX_P;    //输出	
//	CAT1_LPUART1_TX_PxADS |= CAT1_LPUART1_TX_P;    	
}

/****************************
Function:    Cat1Uart115200TxStr_ 
Description: 
Input:                
Return:      
Others:      1）本函数对应4194304的主频
             2）本函数不优化
********************************/
void _NOP17(void)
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
Function:    Cat1Uart115200TxStr_ 
Description: 
Input:                
Return:      
Others:      1）本函数对应4194304的主频
             2）本函数不优化
********************************/
void Cat1Uart115200Tx_(void)
{	
	Cat1UartPortInit();

	Cat1UartFlg = CAT1_UART_TX_ING; 	
    Cat1UartOffset = 0;  

    while(1)
    {
        if(Cat1UartOffset >= Cat1UartLength)   //  10 / 11
		{
			Cat1UartFlg = CAT1_UART_TX_OK;
            break;
		}
		else
        {
			//起始符 - 低电平
			CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;        // 7   
			
			_NOP17(); 
			
			//DATA.bit0
			if(Cat1UartBuf[Cat1UartOffset] & BIT0)      // 10 / 11     （不跳转为10cyc，跳转到else则为11cyc，这里统一用11计算，不跳转初补1cyc）
			{	
				__asm volatile ("NOP");         //补
				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //7
			}
			else
			{
				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit1
			if(Cat1UartBuf[Cat1UartOffset] & BIT1)      //8 / 9
			{
				__asm volatile ("NOP");        //补
				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;   //7
			}
			else
			{
				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit2
			if(Cat1UartBuf[Cat1UartOffset] & BIT2)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;   //7
			}
			else
			{
				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit3
			if(Cat1UartBuf[Cat1UartOffset] & BIT3)     //8 / 9
			{
				__asm volatile ("NOP");        //补
				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;   //7
			}
			else
			{
				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17(); 
			__asm volatile ("NOP");         //1
		    //__asm volatile ("NOP");         //1   (通过仿真观测到 if(Cat1UartBuf[Cat1UartOffset] & BIT4) 的周期数和其它的不同，所以这里减一
			
			//DATA.bit4
			if(Cat1UartBuf[Cat1UartOffset] & BIT4)     //9 / 10
			{
				__asm volatile ("NOP");        //补
				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;   //7
			}
			else
			{
				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit5
			if(Cat1UartBuf[Cat1UartOffset] & BIT5)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //7
			}
			else
			{
				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit6
			if(Cat1UartBuf[Cat1UartOffset] & BIT6)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //7
			}
			else
			{
				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit7
			if(Cat1UartBuf[Cat1UartOffset] & BIT7)      //8 / 9
			{
				__asm volatile ("NOP");         //补
				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //7
			}
			else
			{
				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP17(); 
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
			CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;       //5  
            Cat1UartOffset++;                      //9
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

/****************************
Function:    Cat1Uart115200TxStr_ 
Description: 
Input:                
Return:      
Others:      1）本函数对应4194304的主频
             2）本函数不优化
********************************/
void Cat1Uart115200TxStr_(char* buf)
{
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
	
    Cat1UartLength = 0;
    
    for(int i = 0; i < CAT1_UARTBUF_LEN - 2; i++)
    {
        if(*buf == '\0')
            break;
        
        Cat1UartBuf[Cat1UartLength] = *buf;
        Cat1UartLength++;
        buf++;
    }
    
    if(Cat1UartLength > CAT1_UARTBUF_LEN - 2)
    {   //字节长度溢出。
        return;
    }
	
	Cat1Uart115200Tx_();
}

/****************************
Function:    Cat1UartTxStr_ 
Description: 
Input:                
Return:      
Others:      1）本函数对应4194304的主频
             2）本函数不优化
             主程序中选择UartTxStr_而不是UartTxStr接口，是因为：
             曾经有一块样板（HM609A模组，曾用表号2504181），每5分钟上报测试中，UartTxStr接口出现间隔时间不一致的情况，有时间隔都大于30分钟无上报
             更换UartTxStr_接口后，上报间隔正常.
********************************/
void _NOP392()
{   
	for(char i = 0; i < 48; i++)
	{
		__asm volatile ("NOP");
	}
	
	__asm volatile ("NOP");         //n1    
	__asm volatile ("NOP");         //n2
}

void _NOP399()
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
Function:    Cat1UartTx_ 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
//void Cat1UartTx_(void)
//{	
//	LPUART1_SCON = 0;    
//	LPUART1_SCNT = 0;  
//	
//	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。	
//	Cat1UartPortInit();
//	
//	Cat1UartFlg = CAT1_UART_TX_ING; 	
//    Cat1UartOffset = 0;  
//
//    while(1)
//    {
//        if(Cat1UartOffset >= Cat1UartLength)   //  10 / 11
//		{
//			Cat1UartFlg = CAT1_UART_TX_OK;
//            break;
//		}
//		else
//        {
//			//起始符 - 低电平
//			CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;        // 7   
//			
//			_NOP399(); 
//			
//			//DATA.bit0
//			if(Cat1UartBuf[Cat1UartOffset] & BIT0)      // 10 / 11     （不跳转为10cyc，跳转到else则为11cyc，这里统一用11计算，不跳转初补1cyc）
//			{	
//				__asm volatile ("NOP");         //补
//				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //7
//			}
//			else
//			{
//				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
//				__asm volatile ("NOP");         //1
//				__asm volatile ("NOP");         //1
//			}
//			
//			_NOP399(); 
//			__asm volatile ("NOP");         //1
//		    __asm volatile ("NOP");         //1
//			
//			//DATA.bit1
//			if(Cat1UartBuf[Cat1UartOffset] & BIT1)      //8 / 9
//			{
//				__asm volatile ("NOP");        //补
//				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;   //7
//			}
//			else
//			{
//				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
//				__asm volatile ("NOP");         //1
//				__asm volatile ("NOP");         //1
//			}
//			
//			_NOP399(); 
//			__asm volatile ("NOP");         //1
//		    __asm volatile ("NOP");         //1
//			
//			//DATA.bit2
//			if(Cat1UartBuf[Cat1UartOffset] & BIT2)     //8 / 9
//			{
//				__asm volatile ("NOP");        //补
//				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;   //7
//			}
//			else
//			{
//				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;   //5
//				__asm volatile ("NOP");         //1
//				__asm volatile ("NOP");         //1
//			}
//			
//			_NOP399(); 
//			__asm volatile ("NOP");         //1
//		    __asm volatile ("NOP");         //1
//			
//			//DATA.bit3
//			if(Cat1UartBuf[Cat1UartOffset] & BIT3)     //8 / 9
//			{
//				__asm volatile ("NOP");        //补
//				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;   //7
//			}
//			else
//			{
//				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;   //5
//				__asm volatile ("NOP");         //1
//				__asm volatile ("NOP");         //1
//			}
//			
//			_NOP399(); 
//			__asm volatile ("NOP");         //1
//		    //__asm volatile ("NOP");         //1   (通过仿真观测到 if(Cat1UartBuf[Cat1UartOffset] & BIT4) 的周期数和其它的不同，所以这里减一
//			
//			//DATA.bit4
//			if(Cat1UartBuf[Cat1UartOffset] & BIT4)     //9 / 10
//			{
//				__asm volatile ("NOP");        //补
//				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;   //7
//			}
//			else
//			{
//				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
//				__asm volatile ("NOP");         //1
//				__asm volatile ("NOP");         //1
//			}
//			
//			_NOP399(); 
//			__asm volatile ("NOP");         //1
//		    __asm volatile ("NOP");         //1
//			
//			//DATA.bit5
//			if(Cat1UartBuf[Cat1UartOffset] & BIT5)      //8 / 9
//			{
//				__asm volatile ("NOP");         //补
//				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //7
//			}
//			else
//			{
//				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
//				__asm volatile ("NOP");         //1
//				__asm volatile ("NOP");         //1
//			}
//			
//			_NOP399(); 
//			__asm volatile ("NOP");         //1
//		    __asm volatile ("NOP");         //1
//			
//			//DATA.bit6
//			if(Cat1UartBuf[Cat1UartOffset] & BIT6)      //8 / 9
//			{
//				__asm volatile ("NOP");         //补
//				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //7
//			}
//			else
//			{
//				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
//				__asm volatile ("NOP");         //1
//				__asm volatile ("NOP");         //1
//			}
//			
//			_NOP399(); 
//			__asm volatile ("NOP");         //1
//		    __asm volatile ("NOP");         //1
//			
//			//DATA.bit7
//			if(Cat1UartBuf[Cat1UartOffset] & BIT7)      //8 / 9
//			{
//				__asm volatile ("NOP");         //补
//				CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //7
//			}
//			else
//			{
//				CAT1_LPUART1_TX_PxBCLR |= CAT1_LPUART1_TX_P;    //5
//				__asm volatile ("NOP");         //1
//				__asm volatile ("NOP");         //1
//			}
//			
//			_NOP399(); 
//			__asm volatile ("NOP");         //1
//		    __asm volatile ("NOP");         //1
//			
//			//
//			__asm volatile ("NOP");         //n1    
//		    __asm volatile ("NOP");         //n2
//			__asm volatile ("NOP");         //n3
//		    __asm volatile ("NOP");         //n4
//			__asm volatile ("NOP");         //n5
//		    __asm volatile ("NOP");         //n6
//			__asm volatile ("NOP");         //n7
//		    __asm volatile ("NOP");         //n8
//			__asm volatile ("NOP");         //n9     
//
//			//结束符 - 高电平
//			CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;       //5  
//            Cat1UartOffset++;                      //9
//			//
//			_NOP392(); 
//			
//        }
//    }
//    
//    //
//    CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;  
//	
//	__asm("CPSIE I");   //用于开启全局中断，使能所有可屏蔽中断。
//}



void Cat1UartTx_(void)
{	
	//LPUART1_SCON = 0;    
	//LPUART1_SCNT = 0;  
	
	//__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。	
	//Cat1UartPortInit();
	
	//Cat1UartFlg = CAT1_UART_TX_ING; 	
    //Cat1UartOffset = 0;  
	
	
	//Cat1UartPortInit();
	
	//Cat1UartAckEnter = ackEnter;
    //Cat1UartRxOk = 0;
    //
    //Cat1UartOffset = 0;

    //Cat1UartFlg = CAT1_UART_WAIT;  
	
	CAT1_LPUART1_TX_PxSEL = CAT1_LPUART1_TX_PxSEL_LPUART1_TXD;
	CAT1_LPUART1_TX_PxADS &= ~CAT1_LPUART1_TX_P;    
	CAT1_LPUART1_TX_PxDIR &= ~CAT1_LPUART1_TX_P;    //输出
	CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //输出高电平
	
	PERI_CLKEN0 |= CLK_LPUART1;

	NVIC_ISER |= IRQ_LPUART1;    /* 中断#9 */
	//NVIC_IPR2 |= BITE;           /* IRQ_LPUART1 - 对应优先级1 -  */
	NVIC_IPR2 |= BITE + BITF;   /* IRQ_LPUART1 - 对应优先级3 */

	//LPUART1_SCON = LPUART_RCIE + LPUART_B8CONT0/*硬件偶校验*/ + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
	//LPUART1_SCON = LPUART_RCIE + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
	
	//需要奇偶效验选择mode3，不需要选择mode1.
	//LPUART1_SCON = LPUART_TCIE + LPUART_REN /*接收/发送*/ + LPUART_SM0 /*mode1*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   	
	LPUART1_SCON = LPUART_TCIE /*仅发送*/ + LPUART_SM0 /*mode1*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   	
	LPUART1_SCNT = 1;             //通过《HC32L130_HC32L136系列用户手册Rev1.5.pdf》P672页公式计算，BaudRate = 9600; Freq = 38400; OVER = 4; 计算得到SCNT = 1

	//LPUART1_SCON = LPUART_RCIE + LPUART_REN + LPUART_OVER1 + LPUART_SM0 + LPUART_SM1;   
	//LPUART1_SCNT = 104;   //数据从数据手册查找
	LPUART1_ICR = 0;
	
	__asm("CPSIE I");   //用于开启全局中断，使能所有可屏蔽中断。
	
	//步骤1.  参考《端口控制器（GPIO）》章节端口数字复用功能的相关描述，将TXD映射到需要的管脚；并配置TXD为CMOS输出。
	//步骤2.  配置SYSCTRL模块寄存器PERI_CLKEN0.LPUARTx为1，使能LPUART配置时钟及工作时钟。
	//步骤3.  配置LPUART_SCON.SCLKSEL，选择LPUART的传输时钟来源。
	//步骤4.  配置LPUART_SCON.SM，选择LPUART的工作模式。
	//步骤5.  配置LPUART_SCON.OVER及LPUART_SCNT寄存器，配置通信波特率。
	//步骤6.  配置LPUART_SCON.STOPBIT、LPUART_SCON.B8CONT，配置LPUART的STOP长度，奇偶校验方式。
	//步骤7.  向ICR寄存器写入0x00，清除所有状态标志。
	//步骤8.  当查询到ISR.TXE为1，向LPUART_SBUF寄存器写入一帧待发送的数据。
	//步骤9.  查询等待ISR.TC变为1，本次写入的数据帧发送完成。
	//步骤10. 向ICR.TCCF 写入0x00，清除发送完成标志。
	//步骤11. 如待发送的数据未完成，则跳转到步骤8

	Cat1UartFlg = CAT1_UART_TX_ING; 	
    Cat1UartOffset = 0;  
	LPUART1_SBUF = Cat1UartBuf[Cat1UartOffset];  
	Cat1UartOffset++;
	
	unsigned long i;
	for(i = 0; i < 0x2920000; i++)
	{
		if(Cat1UartFlg == CAT1_UART_TX_OK)
		{
			break;			
		}		
	}
}


/****************************
Function:    Cat1UartTx_ 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
void Cat1UartTxStr_(char* buf)
{
    Cat1UartLength = 0;
    
    for(int i = 0; i < CAT1_UARTBUF_LEN - 2; i++)
    {
        if(*buf == '\0')
            break;
        
        Cat1UartBuf[Cat1UartLength] = *buf;
        Cat1UartLength++;
        buf++;
    }
    
    if(Cat1UartLength > CAT1_UARTBUF_LEN - 2)
    {   //字节长度溢出。
        return;
    }

	Cat1UartTx_();
}

//void Cat1UartTxStr_(char* str)
//{
//	CAT1_LPUART1_TX_PxSEL = CAT1_LPUART1_TX_PxSEL_LPUART1_TXD;
//	CAT1_LPUART1_TX_PxADS &= ~CAT1_LPUART1_TX_P;    
//	CAT1_LPUART1_TX_PxDIR &= ~CAT1_LPUART1_TX_P;    //输出
//	CAT1_LPUART1_TX_PxBSET |= CAT1_LPUART1_TX_P;    //输出高电平
//	
//	PERI_CLKEN0 |= CLK_LPUART1;
//
//	NVIC_ISER |= IRQ_LPUART1;    /* 中断#9 */
//	//NVIC_IPR2 |= BITE;           /* IRQ_LPUART1 - 对应优先级1 -  */
//	NVIC_IPR2 |= BITE + BITF;   /* IRQ_LPUART1 - 对应优先级3 */
//
//	//LPUART1_SCON = LPUART_RCIE + LPUART_B8CONT0/*硬件偶校验*/ + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
//	//LPUART1_SCON = LPUART_RCIE + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
//	
//	//需要奇偶效验选择mode3，不需要选择mode1.
//	LPUART1_SCON = LPUART_RCIE + LPUART_REN /*接收/发送*/ + LPUART_SM0 /*mode1*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   	
//	LPUART1_SCNT = 1;             //通过《HC32L130_HC32L136系列用户手册Rev1.5.pdf》P672页公式计算，BaudRate = 9600; Freq = 38400; OVER = 4; 计算得到SCNT = 1
//
//	//LPUART1_SCON = LPUART_RCIE + LPUART_REN + LPUART_OVER1 + LPUART_SM0 + LPUART_SM1;   
//	//LPUART1_SCNT = 104;   //数据从数据手册查找
//	LPUART1_ICR = 0;
//	
//	__asm("CPSIE I");   //用于开启全局中断，使能所有可屏蔽中断。
//	
//    char* p;
//    p = str;
//	
//	LPUART1_SBUF = *p;
//    p++;
//
//    while(1)
//    {
//        if(LPUART1_ISR & LPUART_TC)
//        {
//			LPUART1_ICR &= ~LPUART_TCCF;
//			
//            if(*p == '\0')
//                break;
//            
//            LPUART1_SBUF = *p;
//            p++;
//        }
//    }
//}

/****************************
Function:    UartTxData 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
//void UartTxData_(char* data ,char len)
//{
//	for(char i = 0; i < len; i++)
//    {
//        Cat1UartBuf[i] = *data;
//        data++;
//    }
//	
//	Cat1UartLength = len;	
//	Cat1UartTx_();
//}

/****************************
Function:    usart0_rx 
Description: 字串格式：-<CR><LF><跟AT指令相关的字符串><CR><LF>   
Input:       
Return:      
Others:     
********************************/
void LPUART1_IRQHandler(void)
{   
	if(LPUART1_ISR & LPUART_TC)     //LPUART1数据发送完成	
    {
		LPUART1_ICR &= ~LPUART_TCCF;
		
		if(Cat1UartOffset >= Cat1UartLength)
		{
			Cat1UartFlg = CAT1_UART_TX_OK;			
		}
		else
		{
			LPUART1_SBUF = Cat1UartBuf[Cat1UartOffset];  
	        Cat1UartOffset++;
		}
	}
	
	
	if(LPUART1_ISR & LPUART_RC)     //LPUART1数据接收	
    {
		LPUART1_ICR &= ~LPUART_RCCF;	
		Cat1UartBuf[Cat1UartOffset] = (char)(LPUART1_SBUF & 0xFF);  

		if(Cat1UartOffset == 1)
		{   //收到首个字符,那在规定的时间内就要接收完成.
			Cat1CMENotify = 0;
		}
		
		if(Cat1UartOffset < CAT1_UARTBUF_LEN - 2)
		{   //
			Cat1UartOffset++;
		}

		//OK
		if(Cat1UartOffset >= 6)
		{
			//if((Cat1UartBuf[Cat1UartOffset - 6] == '\r') 
			//&& (Cat1UartBuf[Cat1UartOffset - 5] == '\n')
			if((Cat1UartBuf[Cat1UartOffset - 4] == 'O')         // 数据发送完成收到的是SEND OK，所以前面不能有 '\n' '\r' [2025-05-25_19:32:26]SEND OK
			&& (Cat1UartBuf[Cat1UartOffset - 3] == 'K')
			&& (Cat1UartBuf[Cat1UartOffset - 2] == '\r') 
			&& (Cat1UartBuf[Cat1UartOffset - 1] == '\n'))
			{   // 
				Cat1UartBuf[Cat1UartOffset] = '\0';   
				Cat1UartFlg = CAT1_UART_RX_OK;
				Cat1UartRxOk = 1;
				SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
				DeepSleep = 0;
			}
		}
		
		//ERROR
		if(Cat1UartOffset >= 9)
		{
			if((Cat1UartBuf[Cat1UartOffset - 9] == '\r') 
			&& (Cat1UartBuf[Cat1UartOffset - 8] == '\n')
			&& (Cat1UartBuf[Cat1UartOffset - 7] == 'E')
			&& (Cat1UartBuf[Cat1UartOffset - 6] == 'R')
			&& (Cat1UartBuf[Cat1UartOffset - 5] == 'R')
			&& (Cat1UartBuf[Cat1UartOffset - 4] == 'O')
			&& (Cat1UartBuf[Cat1UartOffset - 3] == 'R')
			&& (Cat1UartBuf[Cat1UartOffset - 2] == '\r') 
			&& (Cat1UartBuf[Cat1UartOffset - 1] == '\n'))
			{   //
				Cat1UartBuf[Cat1UartOffset] = '\0';   
				Cat1UartFlg = CAT1_UART_RX_OK;
				Cat1UartRxOk = 1;
				SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
				DeepSleep = 0;
			}
		}
		
		//AT+QISEND=0,X；指令后收到'>'发送数据
		if(Cat1UartOffset >= 3)
		{
			if((Cat1UartBuf[Cat1UartOffset - 3] == '\r') 
			&& (Cat1UartBuf[Cat1UartOffset - 2] == '\n')
			&& (Cat1UartBuf[Cat1UartOffset - 1] == '>'))
			{   //
				Cat1UartBuf[Cat1UartOffset] = '\0';   
				Cat1UartFlg = CAT1_UART_RX_OK;
				Cat1UartRxOk = 1;
				SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT;
				DeepSleep = 0;
			}
	    }
		
		//要求接收到回车就返回
		if(Cat1UartAckEnter == 1)   
		{   //
			if(Cat1UartOffset >= 2)
			{
				if((Cat1UartBuf[Cat1UartOffset - 2] == '\r') 
				&& (Cat1UartBuf[Cat1UartOffset - 1] == '\n'))
				{   //
					Cat1UartBuf[Cat1UartOffset] = '\0';   
					Cat1UartFlg = CAT1_UART_RX_OK;
					Cat1UartRxOk = 1;
					SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
					DeepSleep = 0;
				}
			}
		}
		
		//收到 "+CME ERROR: 552" 
		if((Cat1UartBuf[Cat1UartOffset - 7] == ' ')
		&& (Cat1UartBuf[Cat1UartOffset - 6] == 'E') 
		&& (Cat1UartBuf[Cat1UartOffset - 5] == 'R')
		&& (Cat1UartBuf[Cat1UartOffset - 4] == 'R')
		&& (Cat1UartBuf[Cat1UartOffset - 3] == 'O')
		&& (Cat1UartBuf[Cat1UartOffset - 2] == 'R')
		&& (Cat1UartBuf[Cat1UartOffset - 1] == ':'))
		{   //    
			Cat1CMENotify = 1;
		}
		
		if(Cat1CMENotify == 1 && Cat1UartBuf[Cat1UartOffset - 1] == '\n')   //确认是通知信息,收到换行即退出,不等待OK或者ERROR.
		{ 
			Cat1UartBuf[Cat1UartOffset] = '\0';   
			Cat1UartFlg = CAT1_UART_RX_OK;
			Cat1UartRxOk = 1;
			SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
			DeepSleep = 0;  
		}
	}       
}

////////////////////////////////////////
//#pragma vector=WDT_VECTOR
//__interrupt void WDT_ISR(void)
//{
//    //设定的时间内未能接收完数据,则从新接收.
//    WDTCTL = WDTPW + WDTHOLD;       
//    SFRIE1 &= ~WDTIE; 
    
//    Cat1UartRxPrepare();
//}
