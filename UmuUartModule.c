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
#include "UmuUartModule.h"
#include "BLEM_Def.h"

extern void Delayms(unsigned short n);
extern void Delayus(unsigned short n);

extern char DeepSleep;        /*用于标识当前的DeepSleep状态，为1表示进入低功耗状态，为0表示退出低功耗状态*/

/****************************
Function:    UmuUartTxStr_ 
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
void UmuPinReset(void)
{	
 
    UMU_RSTN_PxDIR &= ~UMU_RSTN_P;
    UMU_RSTN_PxBCLR |= UMU_RSTN_P;
    Delayms(2); 
    //UMU_RSTN_PxBSET |= UMU_RSTN_P;
    //Delayms(255);                             //LSD4BT-E66模组上电初始化时序时间<= 250ms.   
}

/****************************
Function:     UmuUartPortInit()
Description:  初始化端口
Input:        no
Output:       no
Return:       no
Others:       设置P1.1为Rx，
              设置P1.0为Tx.
********************************/
void UmuUartPortInit(void)
{   //   
	PERI_CLKEN0 |= CLK_GPIO;
	
	UMU_LPUART0_RX_PxSEL = UMU_LPUART0_RX_PxSEL_LPUART0_RXD;  
	UMU_LPUART0_RX_PxADS &= ~UMU_LPUART0_RX_P;   //数字端口	
	UMU_LPUART0_RX_PxDIR |= UMU_LPUART0_RX_P;    //输入		
	
	UMU_LPUART0_TX_PxSEL = 0;  //GPIO
	UMU_LPUART0_TX_PxADS &= ~UMU_LPUART0_TX_P;   //数字端口
	UMU_LPUART0_TX_PxDIR &= ~UMU_LPUART0_TX_P;   //输出
	UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;   //输出高电平	
}

/****************************
Function:     UmuUartLowPower
Description:  休眠后设置端口状态，便于低功耗控制
Input:        
Return:      
Others:     
********************************/
void UmuUartLowPower(void)
{   //
	UMU_LPUART0_RX_PxSEL = 0;  //GPIO
	UMU_LPUART0_RX_PxDIR |= UMU_LPUART0_RX_P;     //输入
	
	UMU_LPUART0_TX_PxSEL = 0;  //GPIO	
	UMU_LPUART0_TX_PxDIR &= ~UMU_LPUART0_TX_P;   //输出
	UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;   //高电平
}

/****************************
Function:     UmuUartRxPrepare
Description:  准备接收.
Input:        
Return:      
Others:     
********************************/     
void UmuUartRxPrepare()
{   
	if(UMU_LPUART0_RX_PxSEL == 0)   //GPIO
    {   
		UmuUartPortInit();  
    }
	
    UmuUartOffset = 0;

    UmuUartFlg = UMU_UART_WAIT;  
	
	PERI_CLKEN0 |= CLK_LPUART0;
	
	NVIC_ISER |= IRQ_LPUART0;    /* 中断#8 */
	NVIC_IPR2 |= BIT6;           /* IRQ_LPUART0 - 对应优先级1 -  */
	NVIC_IPR2 &= ~BIT7;          /* IRQ_LPUART0 - 对应优先级1 -  */
	
	//NVIC_ISER |= IRQ_LPUART1;    /* 中断#9 */
	//NVIC_IPR2 |= BITE;           /* IRQ_LPUART1 - 对应优先级1 -  */

	//LPUART0_SCON = LPUART_RCIE + LPUART_B8CONT0/*硬件偶校验*/ + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
	LPUART0_SCON = LPUART_RCIE + LPUART_B8CONT0/*硬件偶校验*/ + LPUART_REN /*接收/发送*/ + LPUART_SM0 + LPUART_SM1 /*mode3*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   
	
	//需要奇偶效验选择mode3，不需要选择mode1.
	//LPUART0_SCON = LPUART_RCIE + LPUART_REN /*接收/发送*/ + LPUART_SM0 /*mode1*/ + LPUART_OVER1 /*4采样分频*/ + LPUART_SCLKSEL0 + LPUART_SCLKSEL1 /*RCL*/;   	
	LPUART0_SCNT = 1;             //通过《HC32L130_HC32L136系列用户手册Rev1.5.pdf》P672页公式计算，BaudRate = 9600; Freq = 38400; OVER = 4; 计算得到SCNT = 1

	//LPUART0_SCON = LPUART_RCIE + LPUART_REN + LPUART_OVER1 + LPUART_SM0 + LPUART_SM1;   
	//LPUART0_SCNT = 104;   //数据从数据手册查找
	LPUART0_ICR = 0;
	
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
void UmuUartStop(void)
{
	LPUART0_SCON = 0;    
	LPUART0_SCNT = 0;   
	PERI_CLKEN0 &= ~CLK_LPUART0;

    UmuUartFlg = UMU_UART_STOP;    
	UmuUartLowPower();  	
}

/****************************
Function:    UmuUartTx_ 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
void UmuUartTx_(void)
{		
	if(UMU_LPUART0_RX_PxSEL == 0)   //GPIO
    {   
		UmuUartPortInit();  
    }

	LPUART0_SCON = 0;    
	LPUART0_SCNT = 0;  
	
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
	
	UmuUartFlg = UMU_UART_TX_ING; 	
    UmuUartOffset = 0;  
	
	static char chk;

    while(1)
    {
        if(UmuUartOffset >= UmuUartLength)   //  10 / 11
		{
			UmuUartFlg = UMU_UART_TX_OK;
            break;
		}
		else
        {
			chk = 0;   //初始化偶效验位
			//起始符 - 低电平
			UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;        // 7   
			
			_NOP399c(); 
			
			//DATA.bit0
			if(UmuUartBuf[UmuUartOffset] & BIT0)      // 10 / 11     （不跳转为10cyc，跳转到else则为11cyc，这里统一用11计算，不跳转初补1cyc）
			{	
				//__asm volatile ("NOP");         //补
				chk ^= 0x01;
				UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;    //7
			}
			else
			{
				UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit1
			if(UmuUartBuf[UmuUartOffset] & BIT1)      //8 / 9
			{
				//__asm volatile ("NOP");        //补
				chk ^= 0x01;
				UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;   //7
			}
			else
			{
				UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit2
			if(UmuUartBuf[UmuUartOffset] & BIT2)     //8 / 9
			{
				//__asm volatile ("NOP");        //补
				chk ^= 0x01;
				UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;   //7
			}
			else
			{
				UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit3
			if(UmuUartBuf[UmuUartOffset] & BIT3)     //8 / 9
			{
				//__asm volatile ("NOP");        //补
				chk ^= 0x01;
				UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;   //7
			}
			else
			{
				UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;   //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    //__asm volatile ("NOP");         //1   (通过仿真观测到 if(UmuUartBuf[UmuUartOffset] & BIT4) 的周期数和其它的不同，所以这里减一
			
			//DATA.bit4
			if(UmuUartBuf[UmuUartOffset] & BIT4)     //9 / 10
			{
				//__asm volatile ("NOP");        //补
				chk ^= 0x01;
				UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;   //7
			}
			else
			{
				UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit5
			if(UmuUartBuf[UmuUartOffset] & BIT5)      //8 / 9
			{
				//__asm volatile ("NOP");         //补
				chk ^= 0x01;
				UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;    //7
			}
			else
			{
				UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit6
			if(UmuUartBuf[UmuUartOffset] & BIT6)      //8 / 9
			{
				//__asm volatile ("NOP");         //补
				chk ^= 0x01;
				UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;    //7
			}
			else
			{
				UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//DATA.bit7
			if(UmuUartBuf[UmuUartOffset] & BIT7)      //8 / 9
			{
				//__asm volatile ("NOP");         //补
				chk ^= 0x01;
				UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;    //7
			}
			else
			{
				UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;    //5
				__asm volatile ("NOP");         //1
				__asm volatile ("NOP");         //1
			}
			
			_NOP399c(); 
			__asm volatile ("NOP");         //1
		    __asm volatile ("NOP");         //1
			
			//偶效验位
			if(chk & 0x01)      //8 / 9
			{
				//__asm volatile ("NOP");         //补
				UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;    //7
			}
			else
			{
				UMU_LPUART0_TX_PxBCLR |= UMU_LPUART0_TX_P;    //5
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
			UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;       //5  
            UmuUartOffset++;                      //9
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
    //UMU_LPUART0_TX_PxSEL |= UMU_LPUART0_TX_P;
    UMU_LPUART0_TX_PxBSET |= UMU_LPUART0_TX_P;
    //UMU_LPUART0_TX_PxDIR |= UMU_LPUART0_TX_P;   
	
	__asm("CPSIE I");   //用于开启全局中断，使能所有可屏蔽中断。
}

/****************************
Function:    UmuUartTx_ 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
void UmuUartTxStr_(char* buf)
{
    UmuUartLength = 0;
    
    for(int i = 0; i < UMU_UARTBUF_LEN - 2; i++)
    {
        if(*buf == '\0')
            break;
        
        UmuUartBuf[UmuUartLength] = *buf;
        UmuUartLength++;
        buf++;
    }
    
    if(UmuUartLength > UMU_UARTBUF_LEN - 2)
    {   //字节长度溢出。
        return;
    }

	UmuUartTx_();
}

/****************************
Function:    UartTxData 
Description: 串口发送数据,固定发送12字节数据.  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
void UmuUartTxData_(char* data ,char len)
{
	for(char i = 0; i < len; i++)
    {
        UmuUartBuf[i] = *data;
        data++;
    }
	
	UmuUartLength = len;	
	UmuUartTx_();
}

/****************************
Function:    UmuUartTxHex 
Description:  
Input:                
Return:      
Others:      本函数以发送完结束符来退出.
********************************/
void UmuUartTxHex(char hex)
{
	UmuUartBuf[0] = hex;
	UmuUartLength = 1;	
	UmuUartTx_();
}

/****************************
Function:    usart0_rx 
Description: 字串格式：-<CR><LF><跟AT指令相关的字符串><CR><LF>   
Input:       
Return:           02 00 00 00 01 10 57 16 01 10 57 16 03 01
Others:     
********************************/
void LPUART0_IRQHandler(void)
{   
	if(LPUART0_ISR & LPUART_RC)     //LPUART0数据接收	
    {
		LPUART0_ICR &= ~LPUART_RCCF;	
		UmuUartBuf[UmuUartOffset] = (char)(LPUART0_SBUF & 0xFF);  

		if(UmuUartOffset < UMU_UARTBUF_LEN - 2)
		{   //
			UmuUartOffset++;
		}
		
		switch(UmuUartOffset)
		{
		case 1:  //STX: 0x02
			if(UmuUartBuf[0] != 0x02)
			{   //
				UmuUartRxPrepare();	
			}
	        __asm("CPSID I");    //用于关闭全局中断
			UmuTimestamp0 = (unsigned short)LPTIM1_CNT;   //收到STX时候采集时间戳
			UmuTimestamp1 = LPTIM1_OV_CNT;
			UmuState = 0;
			if(CAT1VCC_CTRL_PxOUT & CAT1VCC_CTRL_P)
				UmuState |= CAT1_RUNNING_F;

			if((MOTOR_OUTPUT1_PxOUT & MOTOR_OUTPUT1_P) || (MOTOR_OUTPUT2_PxOUT & MOTOR_OUTPUT2_P))
				UmuState |= MOTOR_RUNNING_F;

			if(BUZZER_PxOUT & BUZZER_P)
				UmuState |= BUZZER_RUNNING_F;
			__asm("CPSIE I");   //用于开启全局中断
			break;
		case 13:  //normal output ETX
			if(UmuOutput == UMU_NORMAL_OUTPUT && UmuUartBuf[12] != 0x03)
			{   //
				UmuUartRxPrepare();	
			}
			break;
		case 14:  //normal output BCC
			if(UmuOutput == UMU_NORMAL_OUTPUT)
			{   //
				//UmuUartTx_ACK
				UmuUartFlg = UMU_UART_RX_OK;
				SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
				DeepSleep = 0;  	
			}
			break;
		case 15:  //gain output ETX
			if(UmuOutput == UMU_GAIN_OUTPUT && UmuUartBuf[14] != 0x03)
			{   //
				UmuUartRxPrepare();	
			}
			break;
		case 16:  //gain output BCC
			if(UmuOutput == UMU_GAIN_OUTPUT)
			{   //
				UmuUartFlg = UMU_UART_RX_OK;
				SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
				DeepSleep = 0;  	
			}
			break;
		case 17:  //temp output ETX
			if(UmuOutput == UMU_TEMP_OUTPUT && UmuUartBuf[16] != 0x03)
			{   //
				UmuUartRxPrepare();	
			}
			break;
		case 18:  //temp output BCC
			if(UmuOutput == UMU_TEMP_OUTPUT)
			{   //
				UmuUartFlg = UMU_UART_RX_OK;
				SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
				DeepSleep = 0;  	
			}
			break;			
		case 20:  //pressure output ETX
			if(UmuOutput == UMU_PRESSURE_OUTPUT && UmuUartBuf[19] != 0x03)
			{   //
				UmuUartRxPrepare();	
			}
			break;
		case 21:  //pressure output BCC
			if(UmuOutput == UMU_PRESSURE_OUTPUT)
			{   //
				UmuUartFlg = UMU_UART_RX_OK;
				SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
				DeepSleep = 0;  	
			}
			break;
		default:
			if(UmuUartOffset > UMU_PRESSURE_OUT_LEN + 3)
			{   //
				UmuUartRxPrepare();
			}
			break;               
		}
	}       
}

/****************************
Function:    UmuOutputLength 
Description:  
Input:                
Return:      
Others:      
********************************/
char UmuOutputLength(void)
{
	if(UmuOutput == UMU_NORMAL_OUTPUT)
	{   
		return UMU_NORMAL_OUT_LEN;			
	}
	else if(UmuOutput == UMU_GAIN_OUTPUT)
	{   
		return UMU_GAIN_OUT_LEN;
	}
	else if(UmuOutput == UMU_TEMP_OUTPUT)
	{   //
		return UMU_TEMP_OUT_LEN; 
	}
	else if(UmuOutput == UMU_PRESSURE_OUTPUT)
	{
		return UMU_PRESSURE_OUT_LEN;		
	}
	else
	{
		return 0;
	}
}

/****************************
Function:    UmuOutputLength 
Description:  
Input:                
Return:      
Others:      
********************************/
unsigned long long UmuTimestamp(void)
{
	//unsigned long long timestamp = ((unsigned long long)UmuTimestamp1 << 16) | UmuTimestamp0;
    //return timestamp;
	
	return ((unsigned long long)UmuTimestamp1 << 16) | UmuTimestamp0;
}






