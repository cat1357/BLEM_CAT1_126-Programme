/*******************************
** 版权:   
** 文件名:
** 版本：
** 工作环境:
** 作者:      
** 生成日期:
** 功能:                          //WDTCTL = WDTPW | 0xff00;    //利用写入错误的数据进行复位；WDTPWx Watchdog timer password. Always read as 069h. Must be written as 05Ah, or a PUC will be generated.
** 相关文件:
** 修改日志:               
*****************************/
#include "hc32l12x_reg.h"
#include "BLEM_Def.h"
#include "BLEM.h"
#include "BLEMG.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"
#include "BLEM_sub.c"
#include "BLE_slave.h"

//in CommonSubModule.c
extern void Delayms(unsigned short n);
extern void Delay_5us(void);
extern void SetMclk_1M(void);
extern void SetMclk_4M(void);
extern void SetMclk_8M(void);
extern void SetMclk_16M(void);
extern unsigned short CountWordCheckSum(unsigned short* first_ptr,unsigned short word_len);
extern void RunCalendar(char* p);
//extern void RunTestCalendar(char* p);  // 2*2*2 秒钟表示1天！
extern void ByteToHexStr(char* source, char* dest, short sourceLen);
extern void HexStrToByte(char* source, char* dest, short sourceLen);
extern char IsEqualArray(char* a1, char* a2, char len);
extern void Copy(char* src,char* dst, short len);
extern void SetCSCTLx(char value);
extern void tea(unsigned char *source,unsigned char * dest,unsigned char * inkey, unsigned char flg);
extern short StringFind(const char *pSrc, const char *pDst);

//in LCDModule.c
extern void ClrLCDMem(void);
extern void DisplayInit(void);
extern void DisplayDec(unsigned long lValue,char cLen);
//extern void DisplayAllSeg(void);
//extern void DisplaySoftVersion(char Ver);
extern void DisplaySoftVerAndCaliber(char Ver,char Diameter);
//extern void DisplayBindingStep(char step);
//extern void DisplaySoftVerAndCaliber(char Ver,char Diameter);
extern void DisOn_batt(void);
extern void DisOff_batt(void); 
extern void DisBlink_batt(void);
extern void DisOn_purchase(void);
extern void DisOn_remain(void);
extern void DisOn_total(void);
extern void DisOn_please_buy(void);
extern void DisOn_exchange_batt(void);
//extern void DisOn_state(void);
extern void DisOn_unit_price(void);
//extern void DisOn_link(void);
//extern void DisOff_link(void);
extern void DisOn_step_v(void);
extern void DisOn_open(void);
//extern void DisOn_dot4(void);
//extern void DisOn_dot3(void);
//extern void DisOn_rssi_low(void);
//extern void DisOn_rssi_middle(void);
//extern void DisOn_rssi_high(void);

extern void DisOn_dot2(void);
extern void DisOn_dot1(void);
extern void DisOn_m3(void);
extern void DisOff_m3(void);
extern void DisOn_per(void);
extern void DisOff_per(void);
extern void DisOn_yuan(void);
extern void DisOn_false(void);
extern void DisOn_close(void);
extern void DisOn_minus(void);      /*符号“—”*/
extern void FlickerChrExchangeBatt(void);
extern void DisUsedChr(void);       /*显示用到的字符*/
extern void DisUplink(void);
extern void DisChrUplink(void);   
extern void DisDownlink(void);
//extern void DisChrBusy(void);
//extern void DisChrLinking(void);
//extern void DisChrSleep(void);
extern void DisChrBLE(void);
extern void DisplayRssiCat1Processed(char rssi, char processed);
extern void DisplayDate(char y,char m,char d);
extern void DisplayTime(char h,char m,char s);
extern void DisplayStepAndStepTotalV(unsigned int s1, unsigned int s2, unsigned long stV);
extern void DisplayStepAndPrice(unsigned int stepV_,unsigned int price);

//in MotorCtrlModule.c
extern void MotorPortInit(void);
extern char OpenMotor(unsigned short time, char arriveEmploy);
extern void CloseMotor(unsigned short time, char arriveEmploy);

//in FlashModule.c
extern void ClrFlashSeg(unsigned long FlashAdd);
extern void ReadFlash(char *ram_add, char *flash_add, short length);
extern void WriteFlash(char *ram_add, char *flash_add, short length);

//in SLE4442Module.c
extern void SLE4442_port_init(void);
extern unsigned long SLE4442_reset(void);
extern char SLE4442_PSC_verification(char psc1,char psc2,char psc3);
extern void SLE4442_read(char card_addr,char* ram_addr,char len);
extern void SLE4442_write(char card_addr,char* ram_addr,char len);

//in AdcModule.c
extern void AdcRegInit_VREF(short channel_x);
extern unsigned short AdcSimpleBatteryV(void);

//in Cat1UartModule.c
extern void Cat1UartPortInit(void);
extern void Cat1UartRxPrepare(char ackEnter);
extern void Cat1UartStop(void);
extern void Cat1Uart115200TxStr_(char* buf);
extern char Cat1UartTxStr_(char* buf);
extern char Cat1UartBuf[400];
extern char Cat1UartFlg;
extern char Cat1UartRxOk;     //收到数据置位为1
extern const char CAT1_UART_RX_OK;
extern const char CAT1_UART_TX_OK;

//in Cat1CmdModule.c
extern void CollatingCSQ(char* uartBuf, char* rssi);
extern void CollatingCGSN(char* uartBuf, char* imei);
extern char CollatingATI(char* uartBuf, char* moduleModel);
extern void CollatingCIMI(char* uartBuf, char* imsi);
extern void CollatingQISTATE_(char* uartBuf, char* socket_state);
extern void CollatingQIRD(char* uartBuf, char* length, char* dataOffset);
extern void CollatingCalendar(char* uartBuf, char* y, char* mo, char* d, char* h, char* mi, char* s);

//in UartModule.c
extern void BlePinReset(void);
extern void BleUartPortInit(void);
extern void BleUartRxPrepare(void);
extern void BleUartTxData_(char* data ,char len);
extern void BleUartStop(void);
//extern void BleUartLowPower(void);
extern char BleUartBuf[200];
extern char BleUartFlg;
extern const char BLE_UART_RX_OK;
extern unsigned short BleUartOffset;                   //数据的偏移量。

//in BLEMC_CAT1_136.c
void UplinkGatewayData(char* data, char len, unsigned short clientId);
void CardUplink(char bleSeg);
void ParseUartBuf(char offset);
void UartTx_AT_OPEN(char def);
char IsSucc_AT_OPEN(void);
void UartTx_AT_STATE_(void);
char IsSucc_AT_STATE_(void);
void UartTx_AT_SEND(char len);
char IsSucc_SEND_DATA(void);
void UartTx_SEND_DATA_QUERY(void);
void UartTx_AT_RD(void);
void UartTx_AT_CLOSE(void);
char IsSucc_AT_CLOSE(void);
void UartTx_AT_POWD(void);
///////////////////////////////////                                        
void main (void)
{   	
	/* 
    1）程序主频固定为4MHz，不能随意调整，如果调整，需重新匹配FLASH操作和Delayms()函数。
	2）RCL必须选择38.4K频率，因为LPUART要使用。
    */
		
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。

	Temp.L[0] = *(volatile unsigned long*)CAL_ADDR_38K4;   //高性能模式（HPM）：0x00101BAC-0x00101BAF
	Temp.L[1] = Temp.L[0] & 0x03ff;
	RCL_CR = (RCL_CR & ~0x03ff) | Temp.L[1];       //RCL_CR.TRIM有10个bit
	SYSCTRL2 = SYSCTRL_UNLOCK_KEY1;
	SYSCTRL2 = SYSCTRL_UNLOCK_KEY2;
	SYSCTRL0 |= RCL_EN;

	PERI_CLKEN0 |= CLK_GPIO;
	
	//
	/*端口初始化；参考手册中提示：请不要对不存在的端口进行配置*/
	/*PA*/
	PAADS |= 0xFFFF;             
	PADIR |= 0xFFFF;            
	NVIC_ISER |= IRQ_PORTA;     /* 中断#0 */
	NVIC_IPR0 |= BIT6 + BIT7;   /* IRQ_PORTA - 对应优先级3 */

	/*PB*/
	PBADS |= 0xFFFF;             
	PBDIR |= 0xFFFF;             
	NVIC_ISER |= IRQ_PORTB;     /* 中断#1 */
	NVIC_IPR0 |= BITE + BITF;   /* IRQ_PORTB - 对应优先级3 */

	/*PC*/
	PCADS |= 0xFFFF;             
	PCDIR |= 0xFFFF;             
	NVIC_ISER |= IRQ_PORTC;       /* 中断#2 */
	NVIC_IPR0 |= BIT16 + BIT17;   /* IRQ_PORTC - 对应优先级3 */
	
	/*PD*/
	PDADS |= 0x00FF;             //（PD00 - PD07）
	PDDIR |= 0x00FF;            
	NVIC_ISER |= IRQ_PORTD;       /* 中断#3 */
	NVIC_IPR0 |= BIT1E + BIT1F;   /* IRQ_PORTD - 对应优先级3 */
	
	//
    #if VOLUME_POWER_P
	VOLUME_POWER_PxADS &= ~VOLUME_POWER_P;     //数字端口
	VOLUME_POWER_PxDIR &= ~VOLUME_POWER_P;     //输出，dir设置和430的相反	
	VOLUME_POWER_PxBSET |= VOLUME_POWER_P;     //霍尔传感器供电	
    #endif
	
	VOLUME_SNSR_1_PxADS &= ~VOLUME_SNSR_1_P;
	VOLUME_SNSR_1_PxDIR |= VOLUME_SNSR_1_P;    //输入，dir设置和430的相反	
	//
	VOLUME_SNSR_2_PxADS &= ~VOLUME_SNSR_2_P;
    VOLUME_SNSR_2_PxDIR |= VOLUME_SNSR_2_P;

	#if KEY_POWER_P
	KEY_POWER_PxADS &= ~KEY_POWER_P;   
    KEY_POWER_PxDIR &= ~KEY_POWER_P;    
    KEY_POWER_PxBSET |= KEY_POWER_P;  //按键供电
    #endif
	
	VIEW_KEY_PxADS &= ~VIEW_KEY_P;    //数字端口
    VIEW_KEY_PxDIR |= VIEW_KEY_P;     //输入	
	#if !KEY_POWER_P                  //没有按键供电才设置上拉，有按键供电说明是触摸按键，不用上拉
	VIEW_KEY_PxPU |= VIEW_KEY_P;      //上拉
    #endif
	VIEW_KEY_Px_ICLR &= ~VIEW_KEY_P;
	VIEW_KEY_PxFIE |= VIEW_KEY_P;     //下降沿中断
	
    #if LEAK_SIGNAL_P
	LEAK_SIGNAL_PxADS &= ~LEAK_SIGNAL_P;     
	LEAK_SIGNAL_PxDIR |= LEAK_SIGNAL_P;     //输入
	LEAK_SIGNAL_PxPU |= LEAK_SIGNAL_P;      //上拉
	LEAK_SIGNAL_Px_ICLR &= ~LEAK_SIGNAL_P;
	LEAK_SIGNAL_PxFIE |= LEAK_SIGNAL_P;     //下降沿中断
    #endif

	#if OPERATE_CARD_P
	OPERATE_CARD_PxADS &= ~OPERATE_CARD_P;    //数字端口
	OPERATE_CARD_PxDIR |= OPERATE_CARD_P;     //输入，dir设置和430的相反
	OPERATE_CARD_PxPU |= OPERATE_CARD_P;      //上拉
	OPERATE_CARD_Px_ICLR &= ~OPERATE_CARD_P;
	OPERATE_CARD_PxFIE |= OPERATE_CARD_P;     //下降沿中断
    #endif

	short cnt = 0;        
	while(1)   
	{   //
		AdcRegInit_VREF(POWER_ADC_CHANNEL);
		Pres.Voltage_ = AdcSimpleBatteryV();      
		
        //#if DEBUG
		//DisplayDec(Pres.Voltage_,2);    
        //#endif
		
		Delayms(1000);   

		if(Pres.Voltage_ < POWER_ON_VOLT)      
		{
			cnt = 0; 
		}
		else
		{
			cnt++;
		}
	
		if(cnt == 0)
		{
			DisBlink_batt();
		}
		else if(cnt > 6)          
		{
			break;
		}
		else
		{
			DisplayDec(cnt * 11111111,8);    //实测,允许上电电压在5.2左右.
		}         
	}
	
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
	
	//#if DEBUG
	//ClrFlashSeg(FLASH_A);
	//ClrFlashSeg(FLASH_B);
	//#endif

    if(ValidateFlashData(FLASH_A))
    {   //
        ReadFlash((char*)&Pres.TotalV, (char*)FLASH_A, PRES_INFO_LEN);		
		if(ValidFlashVolData(FLASH_D))
		{
		    ReadFlash((char*)&Pres.TotalV, (char*)FLASH_D, PRES_VOL_DATA_LEN);							
		}
    }
    else if(ValidateFlashData(FLASH_B))
    {   //
        ReadFlash((char*)&Pres.TotalV, (char*)FLASH_B, PRES_INFO_LEN); 
		if(ValidFlashVolData(FLASH_D))
		{
		    ReadFlash((char*)&Pres.TotalV, (char*)FLASH_D, PRES_VOL_DATA_LEN);							
		}
    }
    else
    {   //第1次上电赋值。
        Pres.ReqInterval = (unsigned short)DFT_REQ_INTERVAL;
        Pres.OptionalFunc = DFT_OPTIONAL_FUNC;      //参数只设置1次.
        Pres.AskBuyV_ = DFT_ASK_BUY_V_;             
        Pres.OverdraftV_ = DFT_OVERDRAFT_V_;   
        Pres.AskBuyRMB_ = DFT_ASK_BUY_RMB_;  
        Pres.OverdraftRMB_ = DFT_OVERDRAFT_RMB_;     
        Pres.Step1V_ = DFT_STEP1_V_;                                       
        Pres.Step2V_ = DFT_STEP2_V_;           
        Pres.Price1Imp = DFT_PRICE1_IMP;
        Pres.Price2Imp = DFT_PRICE2_IMP;
        Pres.Price3Imp = DFT_PRICE3_IMP;   
		Pres.FlashCrc = CalCrc((char*)0x0000,FLASH_CRC_LEN);  //注意程序量不能超出FLASH_CRC_LEN长度！
        //
        InitPresInfo(); 
        DirectWriteFlashPresData();
    }
	
	//
	Pres.Module = DFT_MODULE;  //每次重新赋值，避免重flash读取，因为重烧程序，flash数据保持，可能会导致失真。
    
	//
    Pres.FalseStatus &= ~(POWER_LOW_2ND_F + POWER_LOW_1ST_F);
    ManagePresFalseStatus(2);     //上电二级管理
    Pres.FalseStatus &= ~(PROTECT_CLOSE_F + DISABLED_KEY_F);  //PROTECT_CLOSE_F标识在接口外管理,冷复位上电,认为是人工上电.
	//Pres.SystemStatus &= ~DISABLED_KEY_UPLINK_F;   //
	Pres.DetLinkElapsed = 0;  //复位后从新计时
	
	Temp.S[0] = CalCrc((char*)0x0000,FLASH_CRC_LEN);     //注意程序量不能超出FLASH_CRC_LEN长度！
	if(Temp.S[0] != Pres.FlashCrc)
	{
		Pres.FalseStatus |= FLASH_DATA_ERR_F;
		UpdateFlashPresData();
	}
	
	//	
	//if(RESET_FLAG == RST_IWDT)     //这里采用==，表示仅判断由WDT引起的复位
	//{
	//	//Pres.WDTRstCnt++;
	//	UpdateFlashPresData();		
	//}
	
	RESET_FLAG = 0;    //这里必须清0，才能和前面的==相匹配。

	//
	#if !DEBUG
	//15.4.2 配置 IWDT 为独立看门狗
	PERI_CLKEN0 |= CLK_IWDT;
	//步骤 1.向 IWDT_KR 寄存器写入 0xCCCC，使能 IWDT。
	IWDT_KR = 0xcccc;
	//步骤 2.向 IWDT_KR 寄存器写入 0x5555，解除寄存器写保护。
	IWDT_KR = 0x5555;
	//步骤 3.配置 IWDT_CR，选择看门狗的计数时钟频率、溢出后动作、DeepSleep 特性。	
	Temp.S[0] = 0x2000; 
	while(Temp.S[0]--){
		if((IWDT_SR & IWDT_CRF) == 0)
			break;
	}	
	IWDT_CR = IWDT_PRS2 + IWDT_PRS0;   //128分频，看门狗复位，DeepSleep模式下继续工作	
	//步骤 4.配置 IWDT_ARR，选择看门狗的溢出周期。
	IWDT_ARR = 0x0FFF;    //128分频，0x0fff参数对应的时间为：0.1*128*4096=52428.8 ms
	//步骤 5.等待 IWDT_SR.ARRF 为 0。		  
    Temp.S[0] = 0x2000; 
	while(Temp.S[0]--){
		if((IWDT_SR & IWDT_ARRF) == 0)
			break;	
	}
	//步骤 6.刷新计数器值为 IWDT_ARR 的值（IWDT_KR=0x0000AAAA）。
	IWDT_KR = 0xaaaa;
	//步骤 7.在计数值递减到 0 前，向 IWDT_KR 寄存器写入 0xAAAA，对 IWDT 进行重载。
    #endif

    if(JudgePresMotorStatus())
    {   
        OpenMotor(OPEN_MOTOR_TIME, Pres.OptionalFunc & MOTOR_ARRIVE_ENABLE);    
        Pres.SystemStatus |= MOTOR_STATE_OPEN_F;  
    }
    else
    {   
        CloseMotor(CLOSE_MOTOR_TIME, Pres.OptionalFunc & MOTOR_ARRIVE_ENABLE);
        Pres.SystemStatus &= ~MOTOR_STATE_OPEN_F;  
    }
	
	//LPTIM设置	
	PERI_CLKEN0 |= CLK_LPTIM0;	
	LPTIM0_CR = MD + TCK_SEL0 + TCK_SEL1 + LPTIM_IE;  //时钟选择RCL，允许中断.
	while(LPTIM0_CR & WT_FLAG)
	{		
		//LPTIM_ARR = 0xFFFF - 38400 + 0x0001;	     //定时时钟周期数为(0XFFFF-ARR+0X0001)  =  1秒	
		//LPTIM_ARR = 0xFFFF - 38400 / 2 + 0x0001;   //0.5秒	
		LPTIM0_ARR = 0xFFFF - 38400 / 8 + 0x0001;   //0.125秒
		break;		
	}
	
	NVIC_ISER |= IRQ_LPTIM0_1;     /* 中断#17 */
	NVIC_IPR4 |= BITE + BITF;      /* IRQ_LPTIM0_1 - 对应优先级3 */	
	
	LPTIM0_CR |= TR;  //开始运行
	
    #if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)
	BlePinReset();                         //通过引脚复位接口进行引脚初始化设置.
    BleProcess = BLE_CMD_RESET;   
    BleProcessed = BLE_CMD_RESET;          //初始设置模组处于非正常状态,避免连接等误判. 
    #endif

	Cat1Processed = POWERED_CLOSED_OR_CAT1_IDLE;    
	//Pres.Cat1ProcessedHist保留原来数据
	Cat1ReqTimer = MAX_REQ_INTERVAL_SEC;           //上报时间设置为ReqInterval最大可能值,条件许可情况下,即刻上传起始帧.
	Pres.UpLocation = COMPLETED_UP;                //当前无上报.

    MainLoopOption |= DO_BEEP_LONG;
    LCDis(VIEW_VERSION,PER_VIEW_DIS_SEC);         //上电显示版本号.
	
    while(1)
    {   
	    __asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
		
		if(MainLoopOption & DO_WDT_FEED)
		{   
			MainLoopOption &= ~DO_WDT_FEED;
			#if !DEBUG
			//步骤 7.在计数值递减到 0 前，向 IWDT_KR 寄存器写入 0xAAAA，对 IWDT 进行重载。
			WDTFeedCnt = 0;
			IWDT_KR = 0xaaaa;
            #endif
		}

        if(MainLoopOption & DO_POWER_ON)
        {
            MainLoopOption &= ~DO_POWER_ON;  
            
            if(Pres.FalseStatus & POWER_LOW_2ND_F)
            {
                Pres.FalseStatus &= ~(POWER_LOW_2ND_F + POWER_LOW_1ST_F);
                ManagePresFalseStatus(2);     //上电二级管理  
                //Pres.FalseStatus &= ~PROTECT_CLOSE_F ;  //非冷复位上电,为避免电压自动恢复上电,这里不清保护位.
				//Pres.SystemStatus &= ~DISABLED_KEY_UPLINK_F; 
				Pres.FalseStatus &= ~DISABLED_KEY_F ;  
                MainLoopOption |= DO_BEEP_LONG;
            }
        }
    
        if(MainLoopOption & DO_POWER_LOW_2ND)
        {
            MainLoopOption &= ~DO_POWER_LOW_2ND;  
            
            if((Pres.FalseStatus & POWER_LOW_2ND_F) == 0)
            {   //
				if(Pres.NewImp == 1)      
				{   //
					SavePresVolData();   //掉电仅保存FLASH_D区块
				}
                Pres.FalseStatus |= (POWER_LOW_2ND_F + POWER_LOW_1ST_F);
                MainLoopOption |= DO_BEEP_SHORT;
            }
        }
        
        if(MainLoopOption & DO_POWER_LOW_1ST)
        {  
            MainLoopOption &= ~DO_POWER_LOW_1ST;  
            
            if((Pres.FalseStatus & POWER_LOW_1ST_F) == 0)
            { 
                Pres.FalseStatus |= POWER_LOW_1ST_F;
                MainLoopOption |= DO_BEEP_SHORT;
            }
        }
        
        if(MainLoopOption & DO_MAGNET_ATTACK)
        {
            MainLoopOption &= ~DO_MAGNET_ATTACK;  
            
            if((Pres.FalseStatus & MAGNET_ATTACK_F) == 0)
            {   
                Pres.FalseStatus |= MAGNET_ATTACK_F;   
                MainLoopOption |= DO_BEEP_SHORT;
            } 
        }

        if(MainLoopOption & DO_SNSR_BREAK)
        {
            MainLoopOption &= ~DO_SNSR_BREAK;
            
            if((Pres.FalseStatus & SNSR_BREAK_F) == 0)
            { 
                Pres.FalseStatus |= SNSR_BREAK_F;
                MainLoopOption |= DO_BEEP_SHORT;       
            }
        }
        
        if(MainLoopOption & DO_LEAK_SIGN_CTRL)
        {
            MainLoopOption &= ~DO_LEAK_SIGN_CTRL;
            
            if((Pres.FalseStatus & CAP_LEAK_SIGN_F) == 0)
            { 
                Pres.FalseStatus |= CAP_LEAK_SIGN_F;
                MainLoopOption |= DO_BEEP_SHORT;
            }
        }
		         
        if(MainLoopOption & DO_KEY_SHORT_PRESS)
        {   //
            MainLoopOption &= ~DO_KEY_SHORT_PRESS;
            
            /* 剩余                                     
             - 购入                                    
             - 累计  ----（金额模式）                              
                 |          - 阶梯累计
              计 |          - 阶梯1单价1
              量 |          - 阶梯2单价2
              模 |          - 阶梯3单价3
              式 |          - 当前日期
			     |          - 当前时间								 
			- 表号H	-----							 
			- 表号L								
			- 版本号							  
			- 公司号	
			- 模组故障码  	  (故障规划在最后，便于出现故障时和剩余的循环显示）				  
			- 表故障码		（仅存在故障时显示，否则跳过）			  
			- 剩余								 
           */                                          
			
			switch(DisView)
			{
			case VIEW_REMAIN:
				LCDis(VIEW_PURCHASE,PER_VIEW_DIS_SEC);
				break;
			case VIEW_PURCHASE:             
				LCDis(VIEW_TOTAL,PER_VIEW_DIS_SEC);
				break;
			case VIEW_TOTAL:              
				if(Pres.RunningMode != VOLUME_MODE)
				{
					LCDis(VIEW_STEP_TOTAL,PER_VIEW_DIS_SEC);
				}
				else
				{
					if(ExistMeterIdH())
						LCDis(VIEW_METERID_H,PER_VIEW_DIS_SEC);
					else
						LCDis(VIEW_METERID_L,PER_VIEW_DIS_SEC);	
				} 
                break;  
		     case VIEW_STEP_TOTAL:
                LCDis(VIEW_STEP1_PRICE1,PER_VIEW_DIS_SEC);
                break;
            case VIEW_STEP1_PRICE1:
                LCDis(VIEW_STEP2_PRICE2,PER_VIEW_DIS_SEC);
                break;
            case VIEW_STEP2_PRICE2:
                LCDis(VIEW_STEP3_PRICE3,PER_VIEW_DIS_SEC);
                break;
            case VIEW_STEP3_PRICE3:
				LCDis(VIEW_DATE,PER_VIEW_DIS_SEC);
                break;
			case VIEW_DATE:
				LCDis(VIEW_TIME,PER_VIEW_DIS_SEC);
				break;
			case VIEW_TIME:
				if(ExistMeterIdH())
					LCDis(VIEW_METERID_H,PER_VIEW_DIS_SEC);
				else
					LCDis(VIEW_METERID_L,PER_VIEW_DIS_SEC);	
				break;	
			case VIEW_METERID_H:
				LCDis(VIEW_METERID_L,PER_VIEW_DIS_SEC);
				break;
			case VIEW_METERID_L:
				LCDis(VIEW_VERSION,PER_VIEW_DIS_SEC);
				break;
			case VIEW_VERSION:
				LCDis(VIEW_CLIENT_ID,PER_VIEW_DIS_SEC);
				break;
			case VIEW_CLIENT_ID:
				LCDis(VIEW_MODULE_ERRCODE,PER_VIEW_DIS_SEC);
				break;
			case VIEW_MODULE_ERRCODE:				
				if(GetFalseStatusView())   
					LCDis(VIEW_FALSE,PER_VIEW_DIS_SEC);
				else
					LCDis(VIEW_REMAIN,PER_VIEW_DIS_SEC);				
				break;
			default:             
				LCDis(VIEW_REMAIN,PER_VIEW_DIS_SEC);
				break;
			}

            //更改按键进行故障管理为长按进行故障管理,便于观察故障代码,且更安全.
            //ManagePresFalseStatus(2);     //短按二级管理
                                            //2021.12.28,鞍山实测发现,数据上行的大电流造成按键被干扰,从而清除了报警器故障,这个万万不可!
        }
         
        if(MainLoopOption & DO_KEY_LONG_PRESS)
        {   //
            MainLoopOption &= ~DO_KEY_LONG_PRESS;
            
            ManagePresFalseStatus(2);               //二级管理
            Pres.FalseStatus &= ~PROTECT_CLOSE_F ;  //PROTECT_CLOSE_F标识在接口外管理. 
			
			if(Pres.FalseStatus & DISABLED_KEY_F)	
			{   //长按按键休眠
				LCDis(VIEW_FALSE,PER_VIEW_DIS_SEC);   //按键被禁止，显示SLEEP
			}
			else
			{
				#if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)				
				if(BleProcess == BLE_IDLE && BleProcessing == BLE_IDLE && BleProcessed != BLE_IDLE)     
				{   //存在BLE_MODULE_ERR_F故障，且处于休眠状态，长按要进行一次初始化操作，看能否清故障
					BleProcess = BLE_CMD_RESET; 	
				}
                #endif
				
				Cat1ReqTimer = MAX_REQ_INTERVAL_SEC;      //上报时间设置为ReqInterval最大可能值,条件许可情况下,即刻上传起始帧.
				DisUplink(); 
				if(Cat1Process == POWERED_CLOSED_OR_CAT1_IDLE && Cat1Processing == POWERED_CLOSED_OR_CAT1_IDLE)
				{
					Pres.SystemStatus |= CAT1_UPLINKING_F;     //该标志置位期间，要显示增加模式
					LCDis(VIEW_CHR_UPLINK,PER_VIEW_DIS_SEC);   //如果是从模组关机状态启动的，进入增强显示模式
				}
				else
				{
				    LCDis(0,PER_VIEW_DIS_SEC);    //显示完上传指示后,刷新(维持)当前的显示. 		
				}
			}
        }

        if(MainLoopOption & DO_ONE_VALID_IMP)
        {
            static char ImpLeakCnt = 0; 
            static char saveAndRetCnt = 0;   //保存数据和无线返回计数。
            
            unsigned long step1V;
            unsigned long step1Step2V;
            long price1Imp;
            long price2Imp;
            long price3Imp;
            
            MainLoopOption &= ~DO_ONE_VALID_IMP;
			
			Pres.NewImp = 1;   //置位标识，表示存在新增的流量
            
            Pres.SmallImpCnt++;
            if(Pres.SmallImpCnt < ONE_TENTH_M3_IMP_CNT)
            {   //为了方便测试，未开户的表，每出现个脉冲，液晶关闭m3进行提示。
                #if !ENABLE_SMALL_IMP_CNT_VIEW      //0.01计数，不闪烁立方米
				if((Pres.SystemStatus & USER_USED_F) == 0){
					DisOff_m3();  //闪烁“m3",便于厂内测试.
				}			
				#endif
			}
            else
            {   //每0.1立方进行1次数据处理。
                Pres.SmallImpCnt = 0;    
                
                step1V = (unsigned long)Pres.Step1V_;
                step1V *= 10;   //统一单位。
                step1Step2V = (unsigned long)Pres.Step2V_;
                step1Step2V *= 10;  //统一单位。
                step1Step2V += step1V;
                price1Imp = Pres.Price1Imp * PULSE_EQUAL;
                price2Imp = Pres.Price2Imp * PULSE_EQUAL;
                price3Imp = Pres.Price3Imp * PULSE_EQUAL;
                
                Pres.TotalV += PULSE_EQUAL;                
                Pres.MonthlyV[0] += PULSE_EQUAL;   //当月月用量.
                saveAndRetCnt += PULSE_EQUAL;
                
                if(Pres.RunningMode == VOLUME_MODE)
                {
                    Pres.RemainX -= PULSE_EQUAL;
                }
                else
                {
					Pres.StepTotalV += PULSE_EQUAL;    //阶梯模式下才统计阶梯累计量
					//
                    if(Pres.StepTotalV <= step1V)
                    {
                        Pres.RemainX -= price1Imp;  
                    }
                    else if(Pres.StepTotalV <= step1Step2V)
                    {
                        Pres.RemainX -= price2Imp;  
                    }
                    else
                    {
                        Pres.RemainX -= price3Imp;
                    }
                }
                
                if((Pres.FalseStatus & ASK_BUY_F) == 0)
                {
                    if(arriveAskBuy())
                    {
                        Pres.FalseStatus |= ASK_BUY_F;
                    }
                }
                
                if((Pres.FalseStatus & REMAIN_RUN_OUT_OF_F) == 0)
                {
                    if(arriveOverdraft())
                    {
                        Pres.FalseStatus |= REMAIN_RUN_OUT_OF_F;
                    }
                }
                
                if(saveAndRetCnt >= 20 * PULSE_EQUAL)  
                {   //
                    saveAndRetCnt = 0;
                    UpdateFlashPresData();
                }
                      
                if((Pres.FalseStatus & ASK_BUY_F) 
                || (Pres.FalseStatus & REMAIN_RUN_OUT_OF_F))
                {
                    MainLoopOption |= DO_BEEP_SHORT;
                }
            
                /*阀门漏水的判断*/
                if(Pres.SystemStatus & MOTOR_STATE_OPEN_F)
                {
                    ImpLeakCnt = 0;
                }
                else
                {
                    ImpLeakCnt++;
                    if(ImpLeakCnt >= 5)
                    {
                        if((Pres.FalseStatus & VALVE_LEAK_F) == 0)
                        {   //第一次判断到阀门泄露。
                            Pres.FalseStatus |= VALVE_LEAK_F;
                        }                       
                        
                        CloseMotor(CLOSE_MOTOR_TIME, 0);
                        ImpLeakCnt = 0;
                    }
                }

                LCDis(VIEW_REMAIN,PER_VIEW_DIS_SEC);            
            }
        }   /*end if(MainLoopOption & DO_ONE_VALID_IMP)*/       

		//如果有BLE操作，CAT1模组就进行关机操作.
        #if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)
		if(BleProcess != BLE_IDLE)     
		{
			if(Cat1Process != POWERED_CLOSED_OR_CAT1_IDLE || Cat1Processing != POWERED_CLOSED_OR_CAT1_IDLE)
			{
				if(Cat1Process == EXE_AT_POWD || Cat1Processing == EXE_AT_POWD 
			    || Cat1Process == KEEP_POWER || Cat1Processing == KEEP_POWER 
			    || Cat1Process == POWERED_CLOSE)
				{
					__asm volatile ("NOP"); //关机过程中
				}
				else
				{
					Cat1Processed = POWERED_CLOSED_OR_CAT1_IDLE;    //不希望显示故障，当作正常退出
					Cat1Process = EXE_AT_POWD;                      //直接关机.
					Cat1ReqTimer = MAX_REQ_INTERVAL_SEC;            //上报时间设置为ReqInterval最大可能值,条件许可情况下,即刻上传起始帧.
				}
			}
		}
        #endif

		if(Cat1Process != POWERED_CLOSED_OR_CAT1_IDLE) 
        {
            switch(Cat1Process)
            {  
            case POWERED_OPEN:          
				CAT1VCC_CTRL_PxADS &= ~CAT1VCC_CTRL_P;        //数字端口
                CAT1VCC_CTRL_PxDIR &= ~CAT1VCC_CTRL_P;        //输出
				CAT1VCC_CTRL_PxBSET |= CAT1VCC_CTRL_P;        //模组电源控制，端口置高，电源芯片开启
                Cat1Processed = POWERED_CLOSED_OR_CAT1_IDLE;  //上电故障清除，重新测算
				//Pres.Cat1ProcessedHist保留原来数据
                break;
            case ON_PWRKEY_DOWN:  
				CAT1_PWRKEY_PxADS &= ~CAT1_PWRKEY_P;      //数字端口
				CAT1_PWRKEY_PxDIR &= ~CAT1_PWRKEY_P;      //输出
				CAT1_PWRKEY_PxBSET |= CAT1_PWRKEY_P;      //高电平打开PWRKEY引脚，相当于按下按键
                Cat1UartRxPrepare(1);                       //开机按键按下（按着）时,不同的CAT1模组，有不同的开机打印信息，这里只要接收到信息，就认为开机完成（按键可以弹起）
                break;
            case ON_PWRKEY_UP:  
				CAT1_PWRKEY_PxBCLR |= CAT1_PWRKEY_P;      //低电平关闭PWRKEY引脚，相当于弹起按键
			    CAT1_PWRKEY_PxADS |= CAT1_PWRKEY_P;       //模拟端口
				Cat1Process = EXE_AT_IPR_;   //改变当前指令为查询波特率指令
			case EXE_AT_IPR_:  
				Cat1UartTxStr_("AT+IPR?\r");      //查询波特率 
                Cat1UartRxPrepare(0);
                break;					
            case EXE_AT_IPR:  
                Cat1Uart115200TxStr_("AT+IPR=9600;&W\r");  //更改波特率并保存             
                Delayms(300);
                Cat1UartTxStr_("AT+IPR?\r");      //假设更改成功后，查询波特率                
                //Cat1UartTxStr_("AT+IPR=115200\r");  //更改波特率
                Cat1UartRxPrepare(0);
                break;
		    case EXE1_AT_IPR:  
                Cat1UartTxStr_("AT+IPR=9600;&W\r");  //更改波特率并保存                 
                Cat1UartRxPrepare(0);
                break;				
            case EXE_AT_CGSN:
                Cat1UartTxStr_("AT+CGSN=1\r");  
                Cat1UartRxPrepare(0); 
                break; 
			case EXE_ATE0:
                Cat1UartTxStr_("ATE0\r");  
                Cat1UartRxPrepare(0); 
                break;  	
			case EXE_ATI:
                Cat1UartTxStr_("ATI\r");  
                Cat1UartRxPrepare(0); 
                break;  				
            case EXE_AT_CPIN_:
                Cat1UartTxStr_("AT+CPIN?\r");  
                Cat1UartRxPrepare(0); 
                break;  
            case EXE_AT_CFUN_:
                Cat1UartTxStr_("AT+CFUN?\r");  
                Cat1UartRxPrepare(0); 
                break;  
            case EXE_AT_CIMI:
                Cat1UartTxStr_("AT+CIMI\r");    //获取IMSI号，（国际移动用户识别码）
                Cat1UartRxPrepare(0); 
                break;
            case EXE_AT_CGATT_:
                Cat1UartTxStr_("AT+CGATT?\r");   
                Cat1UartRxPrepare(0); 
                break;
            case EXE_AT_CGPADDR:
                Cat1UartTxStr_("AT+CGPADDR\r");    
                Cat1UartRxPrepare(0); 
                break;				
            case EXE_AT_CEREG_:
                Cat1UartTxStr_("AT+CEREG?\r");  
                Cat1UartRxPrepare(0); 
                break; 
			case EXE_AT_CSQ:
                Cat1UartTxStr_("AT+CSQ\r"); 
                Cat1UartRxPrepare(0); 
                break;			
			case EXE_AT_CCLK_:       //需要在确保信号已经联网的情况下再执行此步，
                Cat1UartTxStr_("AT+CCLK?\r"); 
                Cat1UartRxPrepare(0); 
                break;		
			case EXE_AT_OPEN: 	
				if(Pres.Endpoint.ip[0] == 0 && Pres.Endpoint.ip[1] == 0 && Pres.Endpoint.ip[2] == 0 && Pres.Endpoint.ip[3] == 0)   //new endpoint 未设置，直接采用def endpoint 
				{
					UartTx_AT_OPEN(1);   //STR_XXOPEN   
				}
				else
				{   //
					if(Pres.SystemStatus & GET_COULD_RSP_F)   //最近次收到云端应答，不管是new or def 的应答，都再次发new
					{
						UartTx_AT_OPEN(0);  //endpoint
					}
					else
					{
						if((Pres.NoCouldAckCnt % 2) == 0)
						{
							UartTx_AT_OPEN(0);  //endpoint
						}
						else
						{
							UartTx_AT_OPEN(1);  //STR_XXOPEN
						}
					}
				}

                Cat1UartRxPrepare(0); 
                break;  
			case EXE_AT_STATE_:	
				UartTx_AT_STATE_();
                Cat1UartRxPrepare(0); 
                break;                 
            case EXE_AT_SEND:  
				if(Pres.UpLocation == BLEM_DATA_UP || Pres.UpLocation == ADV_DATA_UP)
				{
					UartTx_AT_SEND(70);
				}
				else if(Pres.UpLocation == END_FRAME_UP)
				{
					char len = ValidDetPass() ? 70 : 16;    //DetPass[]数组有效，则结束帧上传DetPass[]
					UartTx_AT_SEND(len);
				}
				else
				{
					UartTx_AT_SEND(16);					
				}
                Cat1UartRxPrepare(0);    //收到“>” 符号则发送数据
                break;  
		    case EXE_SEND_DATA:  
				Pres.SystemStatus &= ~GET_COULD_RSP_F;                
                if(Pres.UpLocation == BLEM_DATA_UP)   
                {   //
                    Temp.S[0] = GetArrayClientId(&Buf.Data[0]);
                    UplinkGatewayData(&Buf.Data[0], DATA_BUF_LEN, Temp.S[0]);    
                }
                else if(Pres.UpLocation == ADV_DATA_UP)
                {
                    Pres.UpExplain = ADV_UPLINK;  
                    LoadBleUpInfo(ADV_SEG); 
                    UpdateFlashPresData();          //上报节点的数据必须保存.                         
                    Copy(&Pres.BleMac[0], &Buf.Array[0][0], 6);                   
                    Copy((char*)&BleUp.BleSegClientId, &Buf.Array[0][7], BLE_UP_INFO_LEN);  
                    Temp.S[0] = GetArrayClientId(&Buf.Array[0][0]);
                    UplinkGatewayData(&Buf.Array[0][0], DATA_BUF_LEN, Temp.S[0]); 
                }
				else if(Pres.UpLocation == END_FRAME_UP && ValidDetPass())   //如果存在有效的DetPass[],则上报DetPass[]
				{
					Pres.UpExplain = OPERATION_EXECUTED_SUCC;  
					LoadBleUpInfo(DET_PASS_SEG); 
					UpdateFlashPresData();          //上报节点的数据必须保存.                         
					Copy(&Pres.BleMac[0], &Buf.Array[0][0], 6);                   
					Copy((char*)&BleUp.BleSegClientId, &Buf.Array[0][7], BLE_UP_INFO_LEN);  
					Temp.S[0] = GetArrayClientId(&Buf.Array[0][0]);
					UplinkGatewayData(&Buf.Array[0][0], DATA_BUF_LEN, Temp.S[0]); 
				}
                else
                {
                    UplinkGatewayData(&Buf.Data[0], 0, Pres.ClientId);      //上行数据长度为0,Buf.Data[]仅借用,仅上行UpLocation和ClientId.
                } 
                Cat1UartRxPrepare(0);
				break;
		    case EXE_SEND_DATA_QUERY:	
				UartTx_SEND_DATA_QUERY();
                Cat1UartRxPrepare(0); 
                break;
            case EXE_AT_RD:               
				UartTx_AT_RD();
                Cat1UartRxPrepare(0); 
                break; 
            case EXE_AT_CLOSE:               
				UartTx_AT_CLOSE();
                Cat1UartRxPrepare(0); 
                break; 
            case EXE_AT_POWD:
				UartTx_AT_POWD();   
                Cat1UartRxPrepare(0); 
                break;
            case OFF_PWRKEY_DOWN:
				CAT1_PWRKEY_PxADS &= ~CAT1_PWRKEY_P;      //数字端口
				CAT1_PWRKEY_PxDIR &= ~CAT1_PWRKEY_P;      //输出
				CAT1_PWRKEY_PxBSET |= CAT1_PWRKEY_P;      //高电平打开PWRKEY引脚，相当于按下按键
                break;                
            case OFF_PWRKEY_UP:  
				CAT1_PWRKEY_PxBCLR |= CAT1_PWRKEY_P;      //低电平关闭PWRKEY引脚，相当于弹起按键
                CAT1_PWRKEY_PxADS |= CAT1_PWRKEY_P;       //模拟端口
				Cat1Process = KEEP_POWER;    
            case KEEP_POWER:
                //<<Lierda NT26-FCN&NT26-KCN系列模组_Q兼容指令_TCPIP应用指导_Rev1.0>> 推荐关机后维持电源12秒时间再下电
                break;
            case POWERED_CLOSE:     
				CAT1VCC_CTRL_PxBCLR |= CAT1VCC_CTRL_P;    //模组电源控制，端口置低，电源芯片关闭
                CAT1VCC_CTRL_PxADS |= CAT1VCC_CTRL_P;     //模拟端口 
				Cat1UartStop();                 
                Cat1Process = POWERED_CLOSED_OR_CAT1_IDLE; 
                Pres.UpLocation = COMPLETED_UP;					
				if(Cat1Processed != POWERED_CLOSED_OR_CAT1_IDLE)	
                {
					Pres.SystemStatus &= ~CAT1_UPLINKING_F;
                    LCDis(VIEW_MODULE_ERRCODE,PER_VIEW_DIS_SEC);   //如果当前显示VIEW_CHR_UPLINK，要通过此步退出 
                }
                break;
            default:
                //Cat1Process = POWERED_CLOSED_OR_CAT1_IDLE;  经过此处
                break;
            }

            if(Cat1Processing != Cat1Process)
            {
                Cat1Processing = Cat1Process;
                Cat1ProcessingTime = 0;
            }
            
            Cat1Process = POWERED_CLOSED_OR_CAT1_IDLE;
        }
        
        if(Cat1UartFlg == CAT1_UART_RX_OK) 
        {
			if(Cat1Processing == ON_PWRKEY_DOWN) 	
            {   
                Cat1Process = ON_PWRKEY_UP;   //在模组开机按键按着的时候，收到信息即认为开机完成，因为不同的模组有不同的开机打印信息，这里不逐一判断。
            }		
			else if(Cat1Processing == EXE_AT_IPR_ && strstr(Cat1UartBuf,"OK\r"))    
            {   
				Cat1Process = strstr(Cat1UartBuf,"+IPR: 0\r") ? EXE1_AT_IPR : strstr(Cat1UartBuf,"+IPR: 9600\r") ? EXE_ATE0 : EXE_AT_CGSN;  
            }
            else if((Cat1Processing == EXE_AT_IPR || Cat1Processing == EXE1_AT_IPR) && strstr(Cat1UartBuf,"OK\r"))
            {   //                 115200 -> 9600                   9600 -> 9600
				Cat1Process = EXE_ATE0; 
            }			
            if(Cat1Processing == EXE_AT_CGSN && strstr(Cat1UartBuf,"+CGSN:") && strstr(Cat1UartBuf,"OK\r"))
            {                                       //必须同时判断"+CGSN:",以排除收到复位响应的干扰. 
                //这里CGSN指令,目的不是用于获取IMEI号,而是用于排除NB模组的串口通讯是否正常.
                //如果能接收到"+CGSN:",则说明模组的TXD,RXD端口和MCU都正常连接.
                //如果模组的RXD不正常,TXD正常的情况下,在引脚复位的情况下,可能会收到复位信息.(NB862实测遇到过)    
				Cat1Process = EXE_ATE0;
            } 
			else if(Cat1Processing == EXE_ATE0 && strstr(Cat1UartBuf,"OK\r"))
            {                 
                Cat1Process = EXE_ATI; 
            }   
			else if(Cat1Processing == EXE_ATI && strstr(Cat1UartBuf,"OK\r"))
            {			
                if(CollatingATI(Cat1UartBuf, &Pres.ModuleModel))
				{
					Cat1Process = EXE_AT_CPIN_;   //获取到模组型号才可以进行下一步，否则就停了在EXE_ATI
				}
            }   
            else if(Cat1Processing == EXE_AT_CPIN_ && strstr(Cat1UartBuf,"+CPIN: READY") && strstr(Cat1UartBuf,"OK\r"))
            {
                 Cat1Process = EXE_AT_CFUN_;            
            }         
            else if(Cat1Processing == EXE_AT_CFUN_ && strstr(Cat1UartBuf,"+CFUN: 1") && strstr(Cat1UartBuf,"OK\r"))
            {   
                 Cat1Process = EXE_AT_CIMI;       
            } 
            else if(Cat1Processing == EXE_AT_CIMI && strstr(Cat1UartBuf,"OK\r"))
            {
                CollatingCIMI(Cat1UartBuf, &Pres.Imsi[0]);          //IMSI[460113196075980] 第4数字至第15数字,共6字节,以hex形式提取到imsi[], 前面的3个数字460是中国对应的移动国家码MCC，这里省略。                    
				if(Pres.MeterId != 0) 
				{
					Cat1Process = EXE_AT_CGATT_; 					
				}
				else
				{   //					
					#if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)    
					//存在BLE模组却未获取到表号，说明BLE模组故障，表号为0时，不去上报.
                    #else
					Copy(&Pres.Imsi[0], &Pres.BleMac[0], 6);     //不存在BLE模组，从IMSI获取Mac和初始MeterId
					//Temp.B[5] = Pres.Imsi[0];
					//Temp.B[4] = Pres.Imsi[1];
					Temp.B[3] = Pres.Imsi[2];
					Temp.B[2] = Pres.Imsi[3];
					Temp.B[1] = Pres.Imsi[4];
					Temp.B[0] = Pres.Imsi[5];   
					//Copy(&Temp.B[0], (char*)&Pres.MeterId, 6); //交换高低顺序，使默认表号和IMSI号一致（hex形式）
					Copy(&Temp.B[0], (char*)&Pres.MeterId, 4);   //交换高低顺序，使默认表号和IMSI号一致（hex形式）;为了配合ADV_SEG,表号范围缩短到4.25字节，这里取4字节作为默认表号 
					UpdateFlashPresData();  //表号的设置和以往（415芯片）保持一贯，不轻易调整. 
					Cat1Process = EXE_AT_CGATT_; 
					#endif
				}
            }        
            else if(Cat1Processing == EXE_AT_CGATT_ && strstr(Cat1UartBuf,"+CGATT: 1") && strstr(Cat1UartBuf,"OK\r"))
            {   
                Cat1Process = EXE_AT_CGPADDR;
            }  
            else if((Cat1Processing == EXE_AT_CGPADDR) && strstr(Cat1UartBuf,"OK\r"))
            {
				Cat1Process = EXE_AT_CEREG_;  
            }
			else if(Cat1Processing == EXE_AT_CEREG_ && strstr(Cat1UartBuf,"+CEREG: 0,1") && strstr(Cat1UartBuf,"OK\r"))
            {   
				Cat1Process = EXE_AT_CSQ; 
            }			
            else if((Cat1Processing == EXE_AT_CSQ) && strstr(Cat1UartBuf,"OK\r"))
            {
                CollatingCSQ(Cat1UartBuf, &Pres.Rssi);
				Cat1Process = EXE_AT_CCLK_; 					
            }
			else if((Cat1Processing == EXE_AT_CCLK_) && strstr(Cat1UartBuf,"OK\r"))     //在确认有模组成功联网后读取时间
            {
				if(Pres.OptionalFunc & AUTO_TIME_CAL_ENABLED){
				    CollatingCalendar(Cat1UartBuf, &Pres.Cal.year, &Pres.Cal.month, &Pres.Cal.day, &Pres.Cal.hour, &Pres.Cal.minute, &Pres.Cal.second);	
				}
				Cat1Process = EXE_AT_OPEN;
            }
			else if(Cat1Processing == EXE_AT_OPEN && strstr(Cat1UartBuf,"OK\r"))
		    //else if(Cat1Processing == EXE_AT_OPEN)
            {     
                Cat1UartRxPrepare(1);  //收到"OK\r"后;需要接收紧跟的"+QIOPEN: 0,0" 或"+QIOPEN: 0,563"; 或"+MIPOPEN: 0,0"; 故ackEnter为1，表示下次的接收收到回车即可，可以没有OK或ERROR
            }
			else if(Cat1Processing == EXE_AT_OPEN && IsSucc_AT_OPEN())   
			{   			
				Cat1Process = EXE_AT_STATE_; 
            }
			else if((Cat1Processing == EXE_AT_STATE_) && strstr(Cat1UartBuf,"OK\r") && IsSucc_AT_STATE_())	
            {   //
			    Cat1Process = EXE_AT_SEND;    //socket有效且socket_state为已连接,非已连接则直接退出，等下次读取进入
            }
            else if(Cat1Processing == EXE_AT_SEND && strstr(Cat1UartBuf,"\r\n>"))
            {                        
				Cat1Process = EXE_SEND_DATA;  
            }
            else if(Cat1Processing == EXE_SEND_DATA && strstr(Cat1UartBuf,"OK\r"))  //NT26,HM609A收到的是“SEND OK”; ML307L收到的是“OK”
            {   
				Cat1UartRxPrepare(1);  //收到"SEND OK\r"后，需要接收紧跟的"+QIURC: "recv",0"，表示收到服务器应答数据， 故ackEnter为1，表示下次的接收收到回车即可，可以没有OK或ERROR
            }
			else if(Cat1Processing == EXE_SEND_DATA && IsSucc_SEND_DATA())    //SEND DATA 发送完数据后，收到后台应答，表示发送成功			
            {   
				DisDownlink();
                Pres.SystemStatus &= ~CAT1_UPLINKING_F;
				LCDis(VIEW_REMAIN,PER_VIEW_DIS_SEC);      
                Cat1Process = EXE_AT_RD;  
            }
			else if(Cat1Processing == EXE_SEND_DATA_QUERY && strstr(Cat1UartBuf,"OK\r"))     //发送完数据后，虽未收到后台应答，但发射完成后发起的查询收到OK应答，也认为发送成功
            {   
				DisDownlink();
				Pres.SystemStatus &= ~CAT1_UPLINKING_F;  
				LCDis(VIEW_REMAIN,PER_VIEW_DIS_SEC);    
                Cat1Process = EXE_AT_RD;  
            }			
            else if((Cat1Processing == EXE_AT_RD) && strstr(Cat1UartBuf,"OK\r"))
            {   //收到下行数据。 
				char length,dataOffset;
				
				//_DINT();	
				__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
				
				CollatingQIRD(Cat1UartBuf, &length, &dataOffset);
				if(length == 0)     
				{   //
					Cat1Process = EXE_AT_RD;
				}
				else if(length == 4)     //应答帧
				{   //读回的数据： +LIPRD: 0,218.244.147.222,1025,4,0000,0
					LeftoverUpTime = 0;
					Pres.SystemStatus |= GET_COULD_RSP_F;
					Cat1Process = EXE_AT_RD;
				}
				else if(length == 54)    //透传数据帧
				{										  
					ParseUartBuf(dataOffset);
				}
				else if(length == 58)    //应答数据0000（4） + 透传数据帧（54）
				{
					LeftoverUpTime = 0;
					Pres.SystemStatus |= GET_COULD_RSP_F;
					
					dataOffset += 4;
					ParseUartBuf(dataOffset);
				}
				else if(length > 58)    //其它可能, 收到 +QIURC: "recv",0 + 应答数据0000（4） + 透传数据帧（54） 
				{   //
					LeftoverUpTime = 0;
					Pres.SystemStatus |= GET_COULD_RSP_F;
					
					int offset0000;
					offset0000 = StringFind(Cat1UartBuf,"0000");                   
					dataOffset = offset0000 + 1;					
				 	ParseUartBuf(dataOffset);
				}
				else
				{
					Cat1Process = EXE_AT_RD;
				}
				
				//收到应答，或者收到下行数据，都认为Cat1通信正常				
				Cat1Processed = POWERED_CLOSED_OR_CAT1_IDLE;    
            }           
            else if(Cat1Processing == EXE_AT_CLOSE && IsSucc_AT_CLOSE()) 
            {   
                Cat1Process = EXE_AT_POWD;  
            }
            else if(Cat1Processing == EXE_AT_POWD && strstr(Cat1UartBuf,"OK\r"))   
            {   
                //Cat1Processed = POWERED_CLOSED_OR_CAT1_IDLE;    //即使正常执行了关机指令，这里也不更改Cat1Processed
				//Pres.Cat1ProcessedHist保留原来数据
				Cat1Process = KEEP_POWER;  
            }
            //else
            //{   //
            //    //收到其它的信息,比如"ERROR","AT+MLWEVTIND=3"等,这里不操作,留待RET中重新执行,判断错误信息.
            //    _NOP();
            //}
        }
		
		#if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)
		if(BleProcess != BLE_IDLE)   
        {   
            switch(BleProcess)
            {
            case BLE_CMD_RESET:   
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = BLE_RESET_RESTORE_ID;
                BleFrame[3] = 0x01;				
                BleFrame[4] = 0x01;  //item: 00-复位重启设备（同复位按键功能）01-恢复出厂设置  	
				//U204前的版本，item=00，即复位重启设备。
				//有发现过一个BLE异常模组，复位未能修复故障，但恢复出厂值后，模组恢复正常，因此U204版本此处改恢复出厂值.
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();
                break;
            case BLE_PIN_RESET: 
                BlePinReset();    //对于低功耗蓝牙透传模组 E55 引脚复位无应答,复位指令后,跳过软件复位指令,直接后续动作.
            case GET_DEVICE_MAC:
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = GET_DEVICE_MAC_ID;
                BleFrame[3] = 0x01;
                BleFrame[4] = 0x03;  //item: 03-查询 MAC 地址
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();
                break;             
            case GET_DEVICE_NAME:
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = GET_DEVICE_NAME_ID;
                BleFrame[3] = 0x00;
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();
                break;
            case SET_DEVICE_NAME:
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = SET_DEVICE_NAME_ID;
                BleFrame[3] = DEVICE_NAME_LEN;
                Copy(&DEVICE_NAME[0], &BleFrame[4], DEVICE_NAME_LEN); 
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();
                break;
            case GET_ADV_INTERVAL:
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = GET_ADV_INTERVAL_ID;
                BleFrame[3] = 0x00;
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();
                break;
            case SET_ADV_INTERVAL:
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = SET_ADV_INTERVAL_ID;
                BleFrame[3] = 2;   //2byte      
                Temp.S[0] = DFT_E55_ADV_INTERVAL;  
                Copy(&Temp.B[0], &BleFrame[4], 2); 
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();
                break;
            case SET_RAW_DATA:
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = SET_RAW_DATA_ID;
                BleFrame[3] = 23;                                                    //len：     1字节，SaveFlag 和 ADVData 字节数之和，取值范围[4-29]；
                BleFrame[4] = 0x01;                                                  //SaveFlag：1字节，保存标志， 00 表示掉电不保存，01 表示掉电保存；
                BleFrame[5] = 21;                                                    //len:      1字节, Data数据长度, Data包含后续的 Type(1字节)+Value(x字节)
                BleFrame[6] = 0xff;                                                  //Type:     1字节, 是一个具有共用标准的取值，常用的几个如下：厂商自定义数据（0xFF）,不完全 16Bit 服务 UUID（0x02）、不完全 128Bit 服务 UUID（0x06）、设备全名（0x08）、设备简称（0x09）                     
                Pres.UpExplain = ADV_UPLINK;                                         //
                LoadBleUpInfo(ADV_SEG);                                              //Value:    20字节, 用户自定义数据, Seg-0段数据, 微信小程序能取到该数据,即advertisData参数.                     
				UpdateFlashPresData();    //设置广播数据后保存.
                Copy((char*)&BleUp.BleSegClientId, &BleFrame[7], BLE_UP_INFO_LEN); 
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();                 
                break;
			//case SET_DEVICE_STATE_OFF:                   
			//	BleFrame[0] = 0x01;
			//	BleFrame[1] = 0xfc;
			//	BleFrame[2] = SET_DEVICE_STATE_ID;  
			//	BleFrame[3] = 0x01;
			//	BleFrame[4] = 0x00;      //00-关闭蓝牙（断开连接（如果处于连接状态)，关闭广播）
			//	BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
			//	BleUartRxPrepare();
			//	break;               
			//case SET_DEVICE_STATE_ON:                   
			//	BleFrame[0] = 0x01;
			//	BleFrame[1] = 0xfc;
			//	BleFrame[2] = SET_DEVICE_STATE_ID;  
			//	BleFrame[3] = 0x01;
			//	BleFrame[4] = 0x01;      //01-开启蓝牙（开启广播（连接状态下无效））
			//	BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
			//	BleUartRxPrepare();
			//	break; 
			case SET_DEVICE_STATE_BROADCAST:                   
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = SET_DEVICE_STATE_ID;  
                BleFrame[3] = 0x01;
                BleFrame[4] = 0x02;      //02-切换到广播状态（连接状态无效，都切换到广播状态）
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();
                break; 				
            case TRANSMIT_DATA:  
                //低电平：指示模组处于连接状态  
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = TRANSMIT_DATA_ID;
                BleFrame[3] = BLE_UP_INFO_LEN;   //                
                LoadBleUpInfo(Pres.BleSeg);       
				UpdateFlashPresData();   //BLE上报之前保存
                Copy((char*)&BleUp.BleSegClientId, &BleFrame[4], BLE_UP_INFO_LEN); 
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();
                break;  
            case BLE_GO_LISTEN:               
                BleUartRxPrepare();                    
                BleProcess = BLE_IDLE; 
                break;    
            case GET_DEVICE_STATE:  
                BleFrame[0] = 0x01;
                BleFrame[1] = 0xfc;
                BleFrame[2] = GET_DEVICE_STATE_ID;
                BleFrame[3] = 0x00;
                BleUartTxData_(&BleFrame[0] ,BleFrame[3] + 4);   
                BleUartRxPrepare();
                break;   
            case BLE_GO_SLEEP:  
                BLE_PWRCTL_PxBSET |= BLE_PWRCTL_P;        //休眠控制引脚,置高：模组进入休眠状态                 
                BleUartStop();           
                BleProcess = BLE_IDLE;              
				if(BleProcessing == BLE_PIN_RESET)
				{
					BleProcessed = BLE_PIN_RESET;
					Pres.FalseStatus |= BLE_MODULE_ERR_F;
				}
				else
				{
					BleProcessed = BLE_IDLE;
					Pres.FalseStatus &= ~BLE_MODULE_ERR_F;
				}
                break;      
            default:
                //BleProcess = BLE_IDLE; 经过此处
                break;
            }

            if(BleProcessing != BleProcess)
            {
                BleProcessing = BleProcess;
                BleProcessingTime = 0;
            }

            BleProcess = BLE_IDLE;           
        }
        #endif

		#if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)
        if(BleUartFlg == BLE_UART_RX_OK) 
        {   
            //响应帧格式: 起始符[04 FC] 指令ID 指令长度 执行状态 应答数据
            switch(BleUartBuf[2]) //BleUartBuf[2]:指令ID
            {  
            case BLE_RESET_RESTORE_ID:
                { 
                if(BleUartBuf[4] != 0x00)  
                {   //
                    BleProcess = BLE_CMD_RESET;
                    break;
                }
                
                BleProcess = GET_DEVICE_MAC;
                break;
                }
            case GET_DEVICE_MAC_ID:
                { 
                if(BleUartBuf[4] != 0x00)  
                {   //
                    BleProcess = GET_DEVICE_MAC;
                    break;
                }
                
                Copy(&BleUartBuf[6], &Pres.BleMac[0], 6);     
                if(Pres.MeterId == 0)
                {
                    Copy(&Pres.BleMac[0], (char*)&Pres.MeterId, 4);     //为了配合ADV_SEG,表号范围缩短到4.25字节，这里取4字节作为默认表号,BleMac[4][5],在同一批次的基本相同，所以这里取[0]-[3]值       
					UpdateFlashPresData();     //MeterId初始化保存 
                }

                BleProcess = GET_DEVICE_NAME;
                break;
                }
            case GET_DEVICE_NAME_ID:
                { 
                if(BleUartBuf[4] != 0x00)  
                {   //
                    BleProcess = GET_DEVICE_NAME;
                    break;
                }
                
                if(!IsDefDeviceName((BleUartBuf[3] - 1), &BleUartBuf[5]))  //BleUartBuf[3]:指令长度, -1为减去1字节的'执行状态'.
                {   //
                    BleProcess = SET_DEVICE_NAME;
                    break;
                }

                BleProcess = GET_ADV_INTERVAL;  
                break;
                }
            case SET_DEVICE_NAME_ID:
                {
                if(BleUartBuf[4] != 0x00)  
                {   
                    BleProcess = SET_DEVICE_NAME;
                    break;
                }
                
                BleProcess = GET_DEVICE_NAME;
                break;
                }             
            case GET_ADV_INTERVAL_ID:
                { 
                if(BleUartBuf[4] != 0x00)  
                {   //
                    BleProcess = GET_ADV_INTERVAL;
                    break;
                }

                Copy(&BleUartBuf[5], &Temp.B[0], 2);
                if(Temp.S[0] != DFT_E55_ADV_INTERVAL)
                {
                    BleProcess = SET_ADV_INTERVAL;
                    break;
                }

                BleProcess = SET_RAW_DATA;
                break;
                }
            case SET_ADV_INTERVAL_ID:
                {
                if(BleUartBuf[4] != 0x00)  
                {   
                    BleProcess = SET_ADV_INTERVAL;
                    break;
                }
                
                BleProcess = GET_ADV_INTERVAL;
                break;
                }
            case SET_RAW_DATA_ID:
                {
                if(BleUartBuf[4] != 0x00)
                {   
                    BleProcess = SET_RAW_DATA;
                    break;
                }
                
                BleProcess = GET_DEVICE_STATE; 
                break;
                }              
            case SET_DEVICE_STATE_ID:
                {     
                BleProcess = GET_DEVICE_STATE;       //设置设备状态后,都重新查询设备状态.
                break;
                }
            case GET_DEVICE_STATE_ID:
                {   
                if(BleUartBuf[4] != 0x00)
                {   
                    BleProcess = GET_DEVICE_STATE;
                    break;
                }   
                    
                //说明：State 有三种，分别是：
                //00-空闲状态，没广播也没有连接
                //01-模组正在广播
                //02-模组处于连接状态 
				//if(BleUartBuf[5] == 0x00)  
				//{   //00 - 模组处理空闲状态（没广播也没有连接），自动广播禁用（未使能），则直接去休眠；自动广播使能，则打开设备状态，即开启蓝牙.
				//	BleProcess = SET_DEVICE_STATE_ON;
				//}
				//else if(BleUartBuf[5] == 0x01)
				//{   //01 - 模组正在广播，自动广播禁用（未使能），则关闭设备状态，即关闭蓝牙；自动广播使能，则直接去休眠；
				//	BleProcess = BLE_GO_SLEEP;  
				//}
				//else //if(BleUartBuf[5] == 0x02)  
				//{   //02 - 模组处于连接状态,自接关闭设备状态，即关闭蓝牙。后续会再次获取设备状态.
				//	BleProcess = SET_DEVICE_STATE_OFF;  
				//}

                if(BleUartBuf[5] == 0x01)
                {   //01 - 模组正在广播，自动广播禁用（未使能），则关闭设备状态，即关闭蓝牙；自动广播使能，则直接去休眠；
                    BleProcess = BLE_GO_SLEEP;  
                }
                else 
                {   
                    BleProcess = SET_DEVICE_STATE_BROADCAST;      //其它状态都切换到广播状态
                }
                break;
                }
            case TRANSMIT_DATA_ID:
                {
                if(BleUartBuf[4] != 0x00)    //数据没有发送成功,可能是掉线了,不应该重复发送.
                {   
                    BleProcess = GET_DEVICE_STATE;     
                    break;
                }

				BleProcess = BLE_GO_LISTEN;
                break;
                }
            case RECEIVED_DATA_ID:
                {    
                //接收数据格式: 04 FC 42 len Data  //-查询 MAC 地址:01 FC 18 01 03, MAC地址可以作为手持设备的ID.                  
                if(BleUartBuf[3] != BLE_DOWN_INFO_LEN)
                {   //              
                    BleProcess = GET_DEVICE_STATE;
                    break;
                }
                
                Copy(&BleUartBuf[4], (char*)&BleDown.ClientId, BLE_DOWN_INFO_LEN);  
                DecodeBleDownToPres();   //数据处理后，Pres.Explain，Pres.BleSeg会被赋值。
                
                if(Pres.BleSeg == PURCHASE_SEG)
                {
                    LCDis(VIEW_PURCHASE,PER_VIEW_DIS_SEC);    
                }
                else if(Pres.BleSeg == BASE_INFO_SEG)
                {
                    if(ExistMeterIdH())
                        LCDis(VIEW_METERID_H,PER_VIEW_DIS_SEC);
                    else
                        LCDis(VIEW_METERID_L,PER_VIEW_DIS_SEC);
                }
                else if(Pres.BleSeg == ACK_DET_SEG)   //应答探测器数据段，表示当前收到的是探测器上报
                {   //
					Pres.FalseStatus &= ~DET_OFFLINE_F;     //复位“报警器离线标志”，表示报警器在线。
					Pres.DetLinkElapsed = 0;  //清0时间

					if(Pres.DetLinkEvent == EVT_BINDING)
					{
						BindingAckCnt = DFT_BINDING_ACK_TIME;  //赋值没有响应的binding提示
					}

					if(Pres.DetLinkEvent == EVT_KEYALARM)
					{
						MainLoopOption |= DO_LEAK_SIGN_CTRL;   //已经绑定的表，无论是按键测试还是真实报警，执行统一的操作，测试和真实报警一致.
					}
                }
                BleProcess = TRANSMIT_DATA;                
                break;    
                }
            default:
                {
                break;
                }
            }
        }
        #endif
		
		if(MainLoopOption & DO_OPERATE_CARD)  
        {  
            MainLoopOption &= ~DO_OPERATE_CARD;
             
			#if OPERATE_CARD_P
            if(Pres.FalseStatus & POWER_LOW_2ND_F)
            {   
                LCDis(VIEW_POWER_2ND,PER_VIEW_DIS_SEC);
                MainLoopOption |= DO_BEEP_SHORT;
            }
            else
            {
                Temp.L[0] = SLE4442_reset();                  
                SLE4442_read(0x30,&Temp.B[0],CARD_ALL_DATA_LEN); 
                switch(Temp.S[0])
                {
                case INIT_CARD:
                    {
                    Temp.B[0] = SLE4442_PSC_verification(INIT_PWD0,INIT_PWD1,INIT_PWD2);  
                    if(Temp.B[0] != 1)
                    {   //密码错误
                        LCDis(VIEW_PWD_ERR,PER_VIEW_DIS_SEC);
                        MainLoopOption |= DO_BEEP_SHORT;
                        break;
                    }

                    InitPresInfo();     
                    
                    ManagePresFalseStatus(2);
                    Pres.FalseStatus &= ~PROTECT_CLOSE_F ;   //PROTECT_CLOSE_F标识在接口外管理    
                    
                    MainLoopOption |= DO_BEEP_LONG;                        
                    LCDis(VIEW_PURCHASE,PER_VIEW_DIS_SEC);
                    CardUplink(ADV_SEG); 
                    break;
                    }  
                case TEST_CARD:
                    {
                    //效验和判断
                    Temp.S[0x2d] = CountWordCheckSum((unsigned short*)&Temp.S[0],CARD_WHOLE_XOR_WORD_LEN);
                    if(Temp.S[0x2d] != Temp.S[0x2c])
                    {   //校验和错误。
                        //提示错误，退出卡操作。
                        LCDis(VIEW_XOR_ERR,PER_VIEW_DIS_SEC);
                        MainLoopOption |= DO_BEEP_SHORT;
                        break;
                    }
                                   
                    Temp.B[0] = SLE4442_PSC_verification(TEST_PWD0,TEST_PWD1,TEST_PWD2); 
                    if(Temp.B[0] != 1)
                    {   //密码错误
                        LCDis(VIEW_PWD_ERR,PER_VIEW_DIS_SEC);
                        MainLoopOption |= DO_BEEP_SHORT;
                        break;
                    }
                    
                    if(Pres.SystemStatus & USER_USED_F)
                    {   //用户卡开户，不允许测试卡测试。
                        LCDis(USER_CARD_USED,PER_VIEW_DIS_SEC);
                        MainLoopOption |= DO_BEEP_SHORT;
                        break;
                    }
                    
                    Pres.PurchaseX_ = Temp.S[0x10];
                    Pres.PurchaseX_ /= PULSE_VOLUME_MAPPING;                   
                    Pres.RemainX += Pres.PurchaseX_;       
                    
                    ManagePresFalseStatus(2);
                    Pres.FalseStatus &= ~PROTECT_CLOSE_F;   //PROTECT_CLOSE_F标识在接口外管理
                    
                    MainLoopOption |= DO_BEEP_LONG;
                    LCDis(VIEW_PURCHASE,PER_VIEW_DIS_SEC);
                    break;
                    }
                case USER_CARD:  
                    {
                    ManagePresFalseStatus(2);
                    Pres.FalseStatus &= ~PROTECT_CLOSE_F;   //PROTECT_CLOSE_F标识在接口外管理
                            
                    //
                    Pres.SystemStatus |= NEW_USER_CARD_F;    //默认为新系统制作的用户卡。
                    Temp.S[0x2e] = CalCrc(&Temp.B[0x00],CARD_INFO_CRC_LEN);
                    Temp.S[0x2f] = CalCrc(&Temp.B[0x28],CARD_READDATA_CRC_LEN);
                    if((Temp.S[0x2e] != Temp.S[0x05]) || (Temp.S[0x2f] != Temp.S[0x0a]))
                    {   //只读数据效验错误
                        Temp.S[0x2f] = CountWordCheckSum((unsigned short*)&Temp.S[0],CARD_WHOLE_XOR_WORD_LEN);
                        if(Temp.S[0x2f] != Temp.S[0x2c])
                        {   //整体数据效验错误
                            LCDis(VIEW_XOR_ERR,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
                        
                        //整体效验正确，按卡片为老上位机制作处理。
                        Pres.SystemStatus &= ~NEW_USER_CARD_F;  
                        
                        if(Pres.RunningMode != VOLUME_MODE)
                        {   //老系统卡片只能运行计量模式。
                            LCDis(VIEW_MODE_ERR,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
                    }
                    
                    Temp.B[0] = SLE4442_PSC_verification((Temp.B[0x2a] ^ USER_INIT_PWD0),
                                                         (Temp.B[0x29] ^ USER_INIT_PWD1),
                                                         (Temp.B[0x28] ^ USER_INIT_PWD2));  
                    if(Temp.B[0] != 1)
                    {   //密码错误
                        LCDis(VIEW_PWD_ERR,PER_VIEW_DIS_SEC);
                        MainLoopOption |= DO_BEEP_SHORT;
                        break;
                    }

                    if((Pres.SystemStatus & USER_USED_F) == 0)
                    {   //未开户，表示用户卡第一次使用。
                        if(Temp.S[0x01] > 0x0fff)
                        {   //兼容BLEM协议，公司号范围要求取值[0,0x0fff]
                            LCDis(VIEW_COMPID_ERR,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
						
						if(Temp.L[0x01] > 0x00ffffff)
                        {   //兼容BLEM协议，用户卡卡号的范围要求在[1,0x00ffffff]
							LCDis(VIEW_USERID_ERR,PER_VIEW_DIS_SEC);
							MainLoopOption |= DO_BEEP_SHORT;
							break;
                        }

                        InitPresInfo(); 
                        Copy(&Temp.B[0x02],(char*)&Pres.ClientId,2);
                        Copy(&Temp.B[0x04],(char*)&Pres.CardId,4); 
                    }
                    else
                    {   //以开户表，核对表号。
                        if(Temp.S[0x01] != Pres.ClientId)
                        {   //公司号错误，
                            LCDis(VIEW_COMPID_ERR,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }

                        if(Pres.CardId == 0)   //已开卡表,卡号为0,说明是无线开的卡.
                        {   //
                            if(Temp.S[0x16] > Pres.PurchaseTime)   //首次插卡进行卡号绑定,为防止已充值完成的卡片造成破坏,要求必需充值绑卡!
                            {   
								if(Temp.L[0x01] > 0x00ffffff)
								{   //兼容BLEM协议，用户卡卡号的范围要求在[1,0x00ffffff]
									LCDis(VIEW_USERID_ERR,PER_VIEW_DIS_SEC);
									MainLoopOption |= DO_BEEP_SHORT;
									break;
								}
								
                                Copy(&Temp.B[0x04],(char*)&Pres.CardId,4);
                            }
                            else
                            {
                                LCDis(VIEW_USERID_ERR,PER_VIEW_DIS_SEC);
                                MainLoopOption |= DO_BEEP_SHORT;
                                break;
                            }
                        }
                        else
                        {
                            if(Temp.L[0x01] != Pres.CardId)
                            {   //卡号不匹配
                                LCDis(VIEW_USERID_ERR,PER_VIEW_DIS_SEC);
                                MainLoopOption |= DO_BEEP_SHORT;
                                break;
                            }
                        }
                    }

                    if((Pres.SystemStatus & NEW_USER_CARD_F)    //新卡
                    && (Pres.RunningMode == VOLUME_MODE)        //当前表上模式为计量
                    && (Temp.B[0x3a] != VOLUME_MODE))            //卡上模式为非计量
                    {   //从计量模式转换为阶梯模式                   
                        if(Temp.S[0x16] <= Pres.PurchaseTime)
                        {
                            LCDis(PURCHASE_TIME_ERR,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
                        
                        Copy(&Temp.B[0x30],(char*)&Pres.Price1Imp,2);
                        Copy(&Temp.B[0x32],(char*)&Pres.Price2Imp,2);
                        Copy(&Temp.B[0x34],(char*)&Pres.Price3Imp,2);
                        Copy(&Temp.B[0x36],(char*)&Pres.Step1V_,2);
                        Copy(&Temp.B[0x38],(char*)&Pres.Step2V_,2);
                        
                        //把当前的剩余量转换到剩余金额
                        //剩余金额 = 剩余量 * 单价1；
                        //为了避免数据剩余金额过大溢出，和剩余金额过大液晶会显示不全的问题
                        //对剩余量和单价1都规定范围，要求：剩余量 < 10000立方；单价1 < 100元（不能等于哦，等于会异常）
                        if((Pres.RemainX >= 100000) || (Pres.Price1Imp >= 10000))
                        {                        //默认长度为16bit，如果相乘的结果会溢出的话，应该先规定长度。
                            LCDis(VIEW_P_OR_V_OVER,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
                        
                        Pres.RemainX = Pres.RemainX * (long)Pres.Price1Imp;
						Pres.RunningMode = Temp.B[0x3a];
						 
						Pres.PrevStepTotalV = Pres.StepTotalV;   //阶梯结算
				        Pres.StepTotalV = 0;  
				        Copy(&Pres.Cal.year, &Pres.StepStart.year, 3);
                    }
                    else if((Pres.SystemStatus & NEW_USER_CARD_F)     //新卡
                         && (Pres.RunningMode != VOLUME_MODE)         //当前表上模式为非计量
                         && (Temp.B[0x3a] == VOLUME_MODE))             //当前卡上模式为计量
                    {   //从阶梯模式转换为计量模式。
                        if(Temp.S[0x16] <= Pres.PurchaseTime)
                        {
                            LCDis(PURCHASE_TIME_ERR,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }

                        //把当前的剩余金额转换到剩余量。
                        //剩余量 = 剩余金额 / 单价1；(单价1为表内的价格，而非卡内的）
                        //转换过程中，不足0.1立方对应的金额数会被丢弃。  
                        Pres.RemainX = Pres.RemainX / (long)Pres.Price1Imp;
                        Pres.RunningMode = Temp.B[0x3a];
						
						Pres.PrevStepTotalV = Pres.StepTotalV;    //阶梯结算
				        Pres.StepTotalV = 0;  
				        Copy(&Pres.Cal.year, &Pres.StepStart.year, 3);   
                    }
                    else
                    {   //老系统卡片，或者新卡模式未发生调整。
                        if(Pres.RunningMode != VOLUME_MODE)
                        {   //金额模式
                            if((Pres.SystemStatus & NEW_USER_CARD_F) == 0)
                            {   //金额模式下，如果为旧卡，认为模式错误。
                                LCDis(VIEW_MODE_ERR,PER_VIEW_DIS_SEC);
                                MainLoopOption |= DO_BEEP_SHORT;
                                break;
                            }
                            
                            if(Temp.S[0x16] > Pres.PurchaseTime)
                            {   //购买次数符合。
                                if(Pres.RunningMode != Temp.B[0x3a])
                                {   //月阶梯和年阶梯互转
									Pres.RunningMode = Temp.B[0x3a];
									
									Pres.PrevStepTotalV = Pres.StepTotalV;    //阶梯结算
				                    Pres.StepTotalV = 0;  
				                    Copy(&Pres.Cal.year, &Pres.StepStart.year, 3); 
                                }

                                Copy(&Temp.B[0x30],(char*)&Pres.Price1Imp,2);
                                Copy(&Temp.B[0x32],(char*)&Pres.Price2Imp,2);
                                Copy(&Temp.B[0x34],(char*)&Pres.Price3Imp,2);
                                Copy(&Temp.B[0x36],(char*)&Pres.Step1V_,2);
                                Copy(&Temp.B[0x38],(char*)&Pres.Step2V_,2);
                            }
                        }
                    }
                    
                    if(Temp.S[0x16] > Pres.PurchaseTime)
                    {   //卡上次数大于表内次数，进行充值操作。
                        if(Pres.SystemStatus & NEW_USER_CARD_F)
                        {   //新卡。
                            if((Temp.B[0x09] != PURCHASING_MARK) 
                            && (Temp.B[0x09] != PURCHASED_MARK))
                            {   //新卡或不是确定充值完成的用户卡，都改写成充值进行中。
                                Temp.B[0x09] = PURCHASING_MARK;
                                SLE4442_write(0x39,&Temp.B[0x09],1); 
                            
                                Temp.B[0x09] = PURCHASED_MARK;
                                SLE4442_read(0x39,&Temp.B[0x09],1); 
                                if(Temp.B[0x09] != PURCHASING_MARK)
                                {   //卡已经拔走。
                                    LCDis(VIEW_CARD_REMOVE,PER_VIEW_DIS_SEC);
                                    MainLoopOption |= DO_BEEP_SHORT;
                                    break;
                                }
                            }
                        
                            if(Temp.B[0x09] == PURCHASING_MARK)    
                            {   //购买次数判断。
                                if(Pres.RunningMode == VOLUME_MODE)
                                {   //计量模式。
                                    Copy(&Temp.B[0x3c],(char*)&Pres.PurchaseX_,4);
                                    Pres.PurchaseX_ /= PULSE_VOLUME_MAPPING; 
                                    Pres.RemainX += Pres.PurchaseX_;
                                    Pres.PurchaseTime = Temp.S[0x16];     
                                }
                                else
                                {   //金额模式。                      
                                    Copy(&Temp.B[0x40],(char*)&Pres.PurchaseX_,4);    //金额模式,卡协议输入和BLEM协议输入的单位不一致.
                                    Pres.RemainX += Pres.PurchaseX_;                   //
                                    Pres.PurchaseX_ /= 1000;                           //单位统一 
                                    Pres.PurchaseTime = Temp.S[0x16];
                                }
                            }
                        }
                        else
                        {   //旧卡。
                            Copy(&Temp.B[0x18],(char*)&Pres.PurchaseX_,4);
                            Pres.PurchaseX_ /= PULSE_VOLUME_MAPPING;

                            Temp.L[0x06] = 0;
                            SLE4442_write(0x48,&Temp.B[0x18],4);
                            Temp.L[0x06] = 0x11111111;
                            SLE4442_read(0x48,&Temp.B[0x18],4);
                            if(Temp.L[0x06] != 0)
                            {   //购买区清零失败，可能卡已经拔走。
                                Pres.PurchaseX_ = 0;   
                                LCDis(VIEW_CARD_REMOVE,PER_VIEW_DIS_SEC);
                                MainLoopOption |= DO_BEEP_SHORT;
                                break;
                            }
                            //加入购买量。
                            Pres.RemainX += Pres.PurchaseX_;
                            Pres.PurchaseTime = Temp.S[0x16];
                        }
                    }
                        
                    //用户卡相应数据的返回。
                    SLE4442_read(0x30,&Temp.B[0],CARD_ALL_DATA_LEN); 
                    
                    //if((Temp.B[0x09] != PURCHASED_MARK) || (Temp.L[0x06] != 0))
                    //{
                    Temp.B[0x09] = PURCHASED_MARK;
                    SLE4442_write(0x39,&Temp.B[0x09],1);
                  
                    Temp.L[0x06] = 0;   //清旧购入区数据。
                    SLE4442_write(0x48,&Temp.B[0x18],4);
                    //}

                    //if(Pres.RunningMode == VOLUME_MODE)
                    //{
                    //    Temp.L[0x18] = Pres.RemainX;
                    //    Temp.L[0x18] *= PULSE_VOLUME_MAPPING;
                    //    Copy(&Temp.B[0x60],&Temp.B[0x20],4);
                    //}
                    //else
                    //{                    
                    //    Copy((char*)&Pres.RemainX,&Temp.B[0x10],4);
                    //}
                    
                    //Temp.L[0x18] = Pres.TotalV;
                    //Temp.L[0x18] *= PULSE_VOLUME_MAPPING;
                    //Copy(&Temp.B[0x60],&Temp.B[0x1c],4);                   
                    //Copy((char*)&Pres.FalseStatus,&Temp.B[0x24],2);                   
                    Temp.S[0x2c] = CountWordCheckSum((unsigned short*)&Temp.S[0x00],CARD_WHOLE_XOR_WORD_LEN);
                    //SLE4442_write(0x40,&Temp.B[0x10],4);   //Pres.RemainRMB
                    //SLE4442_write(0x4c,&Temp.B[0x1c],4);   //Pres.TotalVolume
                    //SLE4442_write(0x50,&Temp.B[0x20],4);   //Pres.RemainVolume
                    //SLE4442_write(0x54,&Temp.B[0x24],2);   //Pres.FalseStatus
                    SLE4442_write(0x88,&Temp.B[0x58],2);   //校验值。
                    
                    //
                    ManagePresFalseStatus(2);
                    Pres.FalseStatus &= ~PROTECT_CLOSE_F;   //PROTECT_CLOSE_F标识在接口外管理  
                    
                    if((Pres.SystemStatus & USER_USED_F) == 0)
                    {
                        Pres.SystemStatus |= USER_USED_F;
						if(Pres.RunningMode != VOLUME_MODE)
						{
							Pres.StepTotalV = 0; 
							Copy(&Pres.Cal.year, &Pres.StepStart.year, 3);
						}
                        CardUplink(ADV_SEG);                    //开户操作上报基础信息段，表号，卡号，BleMac[]三者一起带入,
                    }
                    else
                    {
                        CardUplink(USER_CARD_SEG);  
                    }

                    MainLoopOption |= DO_BEEP_LONG;
                    LCDis(VIEW_PURCHASE,PER_VIEW_DIS_SEC);
                    break;
                    }
                case MANAGE_CARD:
                    {
                    if(Pres.SystemStatus & MOTOR_STATE_OPEN_F)
                    {   //阀门开启的状态下，置位管理卡关阀功能。
                        Pres.FalseStatus |= MANAGE_CLOSE_F;
                    }
                    else
                    {   //精简下边的程序:
                        ManagePresFalseStatus(1);
                        Pres.FalseStatus &= ~PROTECT_CLOSE_F;   //PROTECT_CLOSE_F标识在接口外管理
                    }

                    MainLoopOption |= DO_BEEP_LONG;
                    LCDis(VIEW_VERSION,PER_VIEW_DIS_SEC);
                    break;
                    }
                case EXCHANGE_CARD:
                    {
                    Temp.S[0x2d] = CountWordCheckSum((unsigned short*)&Temp.S[0],CARD_WHOLE_XOR_WORD_LEN);
                    if(Temp.S[0x2d] != Temp.S[0x2c])
                    {   //校验和错误。
                        //提示错误，退出卡操作。
                        LCDis(VIEW_XOR_ERR,PER_VIEW_DIS_SEC);
                        MainLoopOption |= DO_BEEP_SHORT;
                        break;
                    }
                    
                    Temp.B[0] = SLE4442_PSC_verification(EXCHANGE_PWD0,EXCHANGE_PWD1,EXCHANGE_PWD2);
                    if(Temp.B[0] != 1)
                    {   //密码错误
                        LCDis(VIEW_PWD_ERR,PER_VIEW_DIS_SEC);
                        MainLoopOption |= DO_BEEP_SHORT;
                        break;
                    }
                       
                    //判断控制字节。
                    if(Temp.B[0x2e] == 0x00)
                    {   //把表中数据换到卡中。
                        if((Pres.SystemStatus & USER_USED_F) == 0)
                        {   //未开户表。
                            LCDis(VIEW_NOT_REG,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
                       
                        if(Temp.S[0x01] != Pres.ClientId)
                        {   //公司号不对应。
                            LCDis(VIEW_COMPID_ERR,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
                        
                        if(Pres.RunningMode == VOLUME_MODE)
                        {
                            Temp.L[0x18] = Pres.RemainX;
                            Temp.L[0x18] *= PULSE_VOLUME_MAPPING;
                            SLE4442_write(0x4c,&Temp.B[0x60],4);                            
                            Temp.L[0x18] = 0;
                            SLE4442_write(0x48,&Temp.B[0x60],4);   //清表内剩余金额区数据.
                        }
                        else
                        {                    
                            SLE4442_write(0x48,(char*)&Pres.RemainX,4);  
                            Temp.L[0x18] = 0;
                            SLE4442_write(0x4c,&Temp.B[0x60],4);   //清表内剩余量区数据，防止换出的数据插入老表的隐患。                          
                            SLE4442_write(0x60,(char*)&Pres.Price1Imp,2);
                            SLE4442_write(0x62,(char*)&Pres.Price2Imp,2);
                            SLE4442_write(0x64,(char*)&Pres.Price3Imp,2);
                            SLE4442_write(0x66,(char*)&Pres.Step1V_,2);
                            SLE4442_write(0x68,(char*)&Pres.Step2V_,2);

                            Temp.L[0x18] = Pres.StepTotalV;
                            Temp.L[0x18] *= PULSE_VOLUME_MAPPING;
                            SLE4442_write(0x70,&Temp.B[0x60],4);
                        }

                        Temp.L[0x18] = Pres.TotalV;
                        Temp.L[0x18] *= PULSE_VOLUME_MAPPING;
                        SLE4442_write(0x50,&Temp.B[0x60],4);
                        
                        SLE4442_write(0x58,(char*)&Pres.PurchaseTime,2);
                        SLE4442_write(0x5f,(char*)&Pres.RunningMode,1);

                        SLE4442_write(0x74,(char*)&Pres.CardId,4);
                        SLE4442_write(0x7c,(char*)&Pres.CardId,4);    //74和7c位置都为用户卡号，用来标识是BLEMC换出到卡的数据，区分于和老系统换出到卡的数据.

                        //改写表控制字节。
                        Temp.B[0x2e] = 0x11;   //0x11表示换出卡。
                        SLE4442_write(0x5e,&Temp.B[0x2e],1);
                        SLE4442_read(0x30,&Temp.B[0],CARD_ALL_DATA_LEN);   //校验数据区间 0x30 ~ 0x89
                        
                        Temp.S[0x2c] = CountWordCheckSum((unsigned short*)&Temp.S[0],CARD_WHOLE_XOR_WORD_LEN);
                        SLE4442_write(0x88,&Temp.B[0x58],2);  //校验和写入。
                        Temp.B[0x2e] = 0x00;
                        SLE4442_read(0x5e,&Temp.B[0x2e],1);
                        if(Temp.B[0x2e] != 0x11)
                        {   //换数据到卡的中间过程有误，或者是提前拔卡。
                            LCDis(VIEW_CARD_REMOVE,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }

                        //清空表数据。
                        InitPresInfo();                         
                        ManagePresFalseStatus(2);
                        Pres.FalseStatus &= ~PROTECT_CLOSE_F;   //PROTECT_CLOSE_F标识在接口外管理                       
                        MainLoopOption |= DO_BEEP_LONG;
                        LCDis(VIEW_PURCHASE,PER_VIEW_DIS_SEC);
                        CardUplink(ADV_SEG);             
                    }
                    else if(Temp.B[0x2e] == 0x11)
                    {   //把卡中数据换入表中。
                        if(Pres.SystemStatus & USER_USED_F)
                        {   //以开户表。
                            LCDis(USER_CARD_USED,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
                        
                        //改写表控制字节。
                        Temp.B[0x2e] = 0x00;   //0x00表示换入卡。
                        SLE4442_write(0x5e,&Temp.B[0x2e],1);
                        Temp.B[0x2e] = 0x11;
                        SLE4442_read(0x5e,&Temp.B[0x2e],1);
                        if(Temp.B[0x2e] != 0x00)
                        {   //提前拔卡。
                            LCDis(VIEW_CARD_REMOVE,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
                        
                        if(Temp.S[0x01] > 0x0fff)
                        {   //兼容BLEM协议，公司号范围要求取值[0,0xfff]
                            LCDis(VIEW_COMPID_ERR,PER_VIEW_DIS_SEC);
                            MainLoopOption |= DO_BEEP_SHORT;
                            break;
                        }
						
						if(Temp.L[0x11] > 0x00ffffff)
                        {   //兼容BLEM协议，用户卡卡号的范围要求在[1,0x00ffffff]
							LCDis(VIEW_USERID_ERR,PER_VIEW_DIS_SEC);
							MainLoopOption |= DO_BEEP_SHORT;
							break;
                        }
						
                        //考虑从老的计量表换入数据到BLEMC的可能性，暂时不考虑从老的阶梯表直接换数据到BLEMC的情况.
                        if(Temp.L[0x11] != Temp.L[0x13])   
                        {   //[11h],[13h]都为用户卡号，不等表示转移卡中的数据为老系统（计量表）数据.
                            Copy(&Temp.B[0x02],(char*)&Pres.ClientId,2);
                            Pres.RunningMode = VOLUME_MODE;
                            Copy(&Temp.B[0x1c],(char*)&Pres.RemainX,4);
                            Pres.RemainX /= PULSE_VOLUME_MAPPING;
                            //Copy(&Temp.B[0x20],(char*)&Pres.TotalV,4);     //为了使基表机械数据对应，此参数不导入。                           
                            Copy(&Temp.B[0x28],(char*)&Pres.PurchaseTime,2);
                            Copy(&Temp.B[0x44],(char*)&Pres.CardId,4);
                        }
                        else
                        {   //[11h],[13h]都为用户卡号，相等表示转移卡中的数据为BLEMC转出数据.
                            Copy(&Temp.B[0x02],(char*)&Pres.ClientId,2);
                            Copy(&Temp.B[0x2f],(char*)&Pres.RunningMode,1);                        
                            if(Pres.RunningMode == VOLUME_MODE)
                            {
                                Copy(&Temp.B[0x1c],(char*)&Pres.RemainX,4);
                                Pres.RemainX /= PULSE_VOLUME_MAPPING;
                            }
                            else
                            {                    
                                Copy(&Temp.B[0x18],(char*)&Pres.RemainX,4);                                  
                                Copy(&Temp.B[0x30],(char*)&Pres.Price1Imp,2);
                                Copy(&Temp.B[0x32],(char*)&Pres.Price2Imp,2);
                                Copy(&Temp.B[0x34],(char*)&Pres.Price3Imp,2);
                                Copy(&Temp.B[0x36],(char*)&Pres.Step1V_,2);
                                Copy(&Temp.B[0x38],(char*)&Pres.Step2V_,2);                       
                                Copy(&Temp.B[0x40],(char*)&Pres.StepTotalV,4);
                                Pres.StepTotalV /= PULSE_VOLUME_MAPPING;
                            }
                            
                            //Copy(&Temp.B[0x20],(char*)&Pres.TotalV,4);     //为了使基表机械数据对应，此参数不导入。
                            Copy(&Temp.B[0x28],(char*)&Pres.PurchaseTime,2);
                            Copy(&Temp.B[0x44],(char*)&Pres.CardId,4);
                        }
                        
                        //写校验数据。
                        SLE4442_read(0x30,&Temp.B[0],CARD_ALL_DATA_LEN);   //校验数据区间 0x30 ~ 0x89
                        Temp.S[0x2c] = CountWordCheckSum((unsigned short*)&Temp.S[0],CARD_WHOLE_XOR_WORD_LEN);
                        SLE4442_write(0x88,&Temp.B[0x58],2);   //校验和写入。

                        //换入数据成功，相当于开户。
                        Pres.PurchaseX_ = 0;
                        Pres.SystemStatus |= USER_USED_F;
						if(Pres.RunningMode != VOLUME_MODE)
						{
							Pres.StepTotalV = 0;  
							Copy(&Pres.Cal.year, &Pres.StepStart.year, 3);
						}
						
                        ManagePresFalseStatus(2);
                        Pres.FalseStatus &= ~PROTECT_CLOSE_F;   //PROTECT_CLOSE_F标识在接口外管理                 
                        MainLoopOption |= DO_BEEP_LONG;
                        LCDis(VIEW_PURCHASE,PER_VIEW_DIS_SEC);
                        CardUplink(ADV_SEG);             //开户操作上报基础信息段，表号，卡号，BleMac[]三者一起带入,
                    }
                    else
                    {   //错误的控制字节数据。
                        LCDis(VIEW_ERR_CARD,PER_VIEW_DIS_SEC);
                        MainLoopOption |= DO_BEEP_SHORT;
                    }
                    break;
                    }
                default:
                    {
                    LCDis(VIEW_ERR_CARD,PER_VIEW_DIS_SEC);
                    MainLoopOption |= DO_BEEP_SHORT;
                    break;
                    }
                }

                SLE4442_port_init();
            }
            #endif
		} 
		
		if(MainLoopOption & DO_REFESH_DISPLAY)
        {   //
            MainLoopOption &= ~DO_REFESH_DISPLAY;  

            switch(DisView)
            {
            case VIEW_REMAIN:
                {
                if(Pres.RunningMode == VOLUME_MODE)
                {   //计量模式
                    #if ENABLE_SMALL_IMP_CNT_VIEW
                    if(Pres.RemainX < 0)
                    {
                        Temp.L[0] = (unsigned long)Pres.RemainX;
                        Temp.L[0] = 0x100000000 - Temp.L[0];
                        Temp.L[0] *= 10;
                        Temp.L[0] += Pres.SmallImpCnt;
                        DisplayDec(Temp.L[0],3);
                        DisOn_minus();
                    }
                    else if(Pres.RemainX == 0)
                    {
                        Temp.L[0] = 0;
                        Temp.L[0] += Pres.SmallImpCnt;
                        DisplayDec(Temp.L[0],3);
                        DisOn_minus();
                    }
                    else
                    {
                        Temp.L[0] = (unsigned long)Pres.RemainX;                        
                        Temp.L[0] *= 10;
                        Temp.L[0] -= Pres.SmallImpCnt;
                        DisplayDec(Temp.L[0],3);                         
                    }                     
                    DisOn_dot2();                  
                    #else
                    if(Pres.RemainX < 0)
                    {
                        Temp.L[0] = (unsigned long)Pres.RemainX;
                        Temp.L[0] = 0x100000000 - Temp.L[0];
                        DisplayDec(Temp.L[0],2);
                        DisOn_minus();
                    }
                    else if(Pres.RemainX == 0)
                    {
                        DisplayDec(0,2); 
                    }
                    else
                    {
                        Temp.L[0] = (unsigned long)Pres.RemainX;
                        DisplayDec(Temp.L[0],2);  
                    }                  
                    DisOn_dot1();
                    #endif                    
                    DisOn_m3();
                }
                else
                {   //阶梯模式
                    if(Pres.RemainX < 0)
                    {
                        Temp.L[0] = (unsigned long)Pres.RemainX;
                        Temp.L[0] = 0x100000000 - Temp.L[0];
                        Temp.L[0] /= 10;
                        DisplayDec(Temp.L[0],3);
                        DisOn_minus();
                    }
                    else
                    {
                        Temp.L[0] = (unsigned long)Pres.RemainX;
                        Temp.L[0] /= 10;
                        DisplayDec(Temp.L[0],3);     
                    }
                    DisOn_dot2();
                    DisOn_yuan(); 
                }
                    
                DisOn_remain();
                DisCommonInfo();   //"阀开","阀关"在液晶屏显示有滞后性,仅在剩余屏显示
				DisCat1Rssi(Pres.Rssi, Cat1Processed);
                break;
                }               
            case VIEW_TOTAL:
                {   
                #if ENABLE_SMALL_IMP_CNT_VIEW
                Temp.L[0] = Pres.TotalV;
                Temp.L[0] *= 10;
                Temp.L[0] += Pres.SmallImpCnt;
                DisplayDec(Temp.L[0],3);
                DisOn_dot2();
                #else
                Temp.L[0] = Pres.TotalV;
                DisplayDec(Temp.L[0],2);
                DisOn_dot1();                         
                #endif
                DisOn_total();
                DisOn_m3();     
                //DisCommonInfo();    //"阀开","阀关"在液晶屏显示有滞后性,仅在剩余屏显示
				//DisCat1Rssi(Pres.Rssi, Cat1Processed);
                break;
                }           
            case VIEW_PURCHASE: 
                {                      
                if(Pres.RunningMode == VOLUME_MODE)
                {   //计量模式
                    #if ENABLE_SMALL_IMP_CNT_VIEW
                    Temp.L[0] = Pres.PurchaseX_;
                    Temp.L[0] *= 10;
                    DisplayDec(Temp.L[0],3);
                    DisOn_dot2();
                    #else
                    Temp.L[0] = Pres.PurchaseX_;
                    DisplayDec(Temp.L[0],2);
                    DisOn_dot1();                 
                    #endif
                    DisOn_m3(); 
                }
                else
                {   //阶梯模式
                    Temp.L[0] = Pres.PurchaseX_;    //阶梯模式,充值输入的数据单位为元,需要x1000进行单位匹配.
                    Temp.L[0] *= 100;                                // Temp.L[0] *= 1000; Temp.L[0] /= 10; 
                    DisplayDec(Temp.L[0],3);
                    DisOn_dot2();
                    DisOn_yuan(); 
                } 
                DisOn_purchase();
                //DisCommonInfo();  //"阀开","阀关"在液晶屏显示有滞后性,仅在剩余屏显示
				//DisCat1Rssi(Pres.Rssi, Cat1Processed);
                break;
                }
            case VIEW_FALSE:
                {
                Temp.L[0] = GetFalseStatusView();  
                DisplayDec(Temp.L[0],8);
				if(Temp.L[0] != 0)    //舒总要求，存在故障才点亮异常字符
				{
					DisOn_false();
				}
                break;
                }
            case VIEW_METERID_H:
                {   
                DisMeterIdH();
                break;                      
                }
            case VIEW_METERID_L:
				{
                DisMeterIdL();	
                break;
                }
            case VIEW_METERID_ALWAYS:   
                {			
                DisMeterIdL();	
                break;
                }
            case VIEW_CLIENT_ID:
                {
                DisplayDec(Pres.ClientId, 5);  
                break;    
                }
            case VIEW_VERSION:
                {
				DisplaySoftVerAndCaliber(SOFT_VERSION, PRES_NOM_FLOW);
                break;
                }
            case VIEW_MODULE_ERRCODE:
                {
				DisplayRssiCat1Processed(Pres.Rssi, Cat1Processed); 
				if(Cat1Processed != POWERED_CLOSED_OR_CAT1_IDLE)   
                    DisOn_false();	  
                break;
                }		
			case VIEW_CHR_UPLINK:
                {
                DisChrUplink();
                break;
                }
		    case VIEW_BLE_LINK:
                {
                DisChrBLE();
                break;
                }
			case VIEW_BLE_BINDING:
                {
			    DisChrBLE();
                break;
                }
            case VIEW_LCD_OFF:
                {       
				ClrLCDMem();
		        LCD_CR0 &= ~LCD_EN; 
		        PERI_CLKEN0 &= ~CLK_LCD;	
                break;
                } 
			case VIEW_DATE:
                {
                DisplayDate(Pres.Cal.year,Pres.Cal.month,Pres.Cal.day);
                break;
                }
            case VIEW_TIME:
                {
                DisplayTime(Pres.Cal.hour,Pres.Cal.minute,Pres.Cal.second);
                break;
                }
            case VIEW_STEP_TOTAL:
                {
                DisplayStepAndStepTotalV(Pres.Step1V_,Pres.Step2V_,Pres.StepTotalV);
                break;
                }
            case VIEW_STEP1_PRICE1:
                {
                DisplayStepAndPrice(Pres.Step1V_,Pres.Price1Imp);
                break;
                }
            case VIEW_STEP2_PRICE2:
                {
                DisplayStepAndPrice(Pres.Step2V_,Pres.Price2Imp);
                break;         
                }
            case VIEW_STEP3_PRICE3:
                {
                DisplayStepAndPrice(0,Pres.Price3Imp);
                break;
                }
            default:
                {
                DisplayDec(DisView,1);
                DisOn_false();
                break;
                }
            }
		}

        if(JudgePresMotorStatus())
        {   //阀门状态符合开条件
            if((Pres.SystemStatus & MOTOR_STATE_OPEN_F) == 0)
            {
                if(OpenMotor(OPEN_MOTOR_TIME, Pres.OptionalFunc & MOTOR_ARRIVE_ENABLE))
                {
                    Pres.SystemStatus |= MOTOR_STATE_OPEN_F;
					Cat1ReqTimer = MAX_REQ_INTERVAL_SEC;      //阀门状态变化，发起上报
                }
                else
                {   //开阀过程中检测到低压，要立即关阀。
                    Delayms(250);   //因为电机有惯性，做个小延时，让电机停住后再关阀，否则有损耗电容电量，单片机容易复位。
                    CloseMotor(CLOSE_MOTOR_TIME, Pres.OptionalFunc & MOTOR_ARRIVE_ENABLE);
                    Pres.SystemStatus &= ~MOTOR_STATE_OPEN_F;
                    Pres.FalseStatus |= (POWER_LOW_2ND_F + POWER_LOW_1ST_F);
                }  
            }
        }
        else
        {   //阀门状态符合关条件
            if((Pres.SystemStatus & MOTOR_STATE_OPEN_F) != 0)
            {
                CloseMotor(CLOSE_MOTOR_TIME, Pres.OptionalFunc & MOTOR_ARRIVE_ENABLE);
                Pres.SystemStatus &= ~MOTOR_STATE_OPEN_F;
				Cat1ReqTimer = MAX_REQ_INTERVAL_SEC;      //阀门状态变化，发起上报
            }
        }
       
		if(MainLoopOption & DO_BINDING_ACK)
        {
            MainLoopOption &= ~DO_BINDING_ACK;
			//
			#if BUZZER_P
			BUZZER_PxADS &= ~BUZZER_P;  //数字端口
			BUZZER_PxDIR &= ~BUZZER_P;  //输出
			BUZZER_PxBSET |= BUZZER_P;
            Delayms(100);
			BUZZER_PxBCLR |= BUZZER_P;
			BUZZER_PxADS |= BUZZER_P;  //模拟端口
			#endif
			
			#if LED_P
			LED_PxADS &= ~LED_P;  //数字端口
			LED_PxDIR &= ~LED_P;  //输出
            LED_PxBSET |= LED_P;
            Delayms(100);
            LED_PxBCLR |= LED_P;	
			LED_PxADS |= LED_P;  //模拟端口
            #endif
			
			LCDis(VIEW_BLE_BINDING,PER_VIEW_DIS_SEC);
        }
				
		if(MainLoopOption & DO_BEEP_SHORT)
        {
            MainLoopOption &= ~(DO_BEEP_SHORT + DO_BEEP_LONG);
             
            #if BUZZER_P
			BUZZER_PxADS &= ~BUZZER_P;  //数字端口
			BUZZER_PxDIR &= ~BUZZER_P;  //输出
			BUZZER_PxBSET |= BUZZER_P;
            Delayms(100);
			BUZZER_PxBCLR |= BUZZER_P;
            Delayms(100);
			BUZZER_PxBSET |= BUZZER_P;
            Delayms(100);
			BUZZER_PxBCLR |= BUZZER_P;	
			Delayms(100);      //延时，电压恢复
			BUZZER_PxADS |= BUZZER_P;  //模拟端口
            #endif
            
            #if LED_P
			LED_PxADS &= ~LED_P;  //数字端口
			LED_PxDIR &= ~LED_P;  //输出
            LED_PxBSET |= LED_P;
            Delayms(100);
            LED_PxBCLR |= LED_P;
            Delayms(100);
            LED_PxBSET |= LED_P;
            Delayms(100);
            LED_PxBCLR |= LED_P;
			LED_PxADS |= LED_P;  //模拟端口
            #endif
        }
        
        if(MainLoopOption & DO_BEEP_LONG)
        {
            MainLoopOption &= ~DO_BEEP_LONG;

            #if BUZZER_P
			BUZZER_PxADS &= ~BUZZER_P;  //数字端口
			BUZZER_PxDIR &= ~BUZZER_P;  //输出
			BUZZER_PxBSET |= BUZZER_P;
            Delayms(420); 
			BUZZER_PxBCLR |= BUZZER_P;
			Delayms(200);      //延时，电压恢复
			BUZZER_PxADS |= BUZZER_P;  //模拟端口
            #endif
            
            #if LED_P
			LED_PxADS &= ~LED_P;  //数字端口
			LED_PxDIR &= ~LED_P;  //输出
            LED_PxBSET |= LED_P;
            Delayms(420);
            LED_PxBCLR |= LED_P; 
			LED_PxADS |= LED_P;  //模拟端口
            #endif
        }
		
		__asm("CPSIE I");   //需要开中断,否则进不了RTC

        if(MainLoopOption == 0 && Cat1Process == POWERED_CLOSED_OR_CAT1_IDLE && BleProcess == BLE_IDLE)   
        {
            #if !DEBUG
	        SCB_SCR |= SLEEPONEXIT + SLEEPDEEP;        //退出中断服务时，自动进入休眠模式，且是深度休眠模式			
			__asm("WFI");
			#else
			DeepSleep = 1;
			while(1)
			{
				if(DeepSleep == 0)
				{
					break;					
				}
			}			
			#endif
        }		
    }
}

///////////////////////////////
void LPTIM0_1_IRQHandler(void)
{
	LPTIM0_ICLR &= ~ICLR_OV;   //中断标志清除
	
    if((VOLUME_SNSR_1_PxIN & VOLUME_SNSR_1_P) == 0 && (VOLUME_SNSR_2_PxIN & VOLUME_SNSR_2_P) == 0)   
    {   //同时吸合,磁攻击判断.
        if((Pres.FalseStatus & MAGNET_ATTACK_F) == 0)
        {
            Pres.Attack++;
            if(Pres.Attack > SNSR_ATTACK_TIME)  //磁攻击判断时间, 这里为1秒,(bt为每秒中断), 注意: 此时间必须小于最大流速下单干簧管1次闭合状态的时间.!! 
            {   
                Pres.Attack = 0;
                MainLoopOption |= DO_MAGNET_ATTACK;
            } 
        }            
    }
    else
    {   //单干簧管有效吸合的判断
        /*__________
             x's    |_____x's_____  
        > x's 的高电平 + >x's的低电平 == 一有效脉冲。
        *******************************************/
        #define SNSR_1_OPEN    0x01   //snsr1断开。
        #define SNSR_1_CLOSE   0x02   //snsr1吸合。
        #define SNSR_2_OPEN    0x04   //snsr2断开。
        #define SNSR_2_CLOSE   0x08   //snsr2吸合。
        
        //不同模块需要设置的监测时间不同，下面定义放到XXXX_Def.h文件中。      
        static char SnsrStatus = 0;
        static char snsr1_open_time = 0;
        static char snsr1_close_time = 0;
        static char snsr2_open_time = 0;
        static char snsr2_close_time = 0;
        static char snsr1_imp_cnt = 0;      //有效脉冲计数。
        static char snsr2_imp_cnt = 0;
        
        static char snsr1_valid_time = SNSR_MIN_VALID_TIME;
        static char snsr2_valid_time = SNSR_MIN_VALID_TIME;   
        
        //
        Pres.Attack = 0;
        //
        
        if((VOLUME_SNSR_1_PxIN & VOLUME_SNSR_1_P) == 0)
        {   //干簧管吸合状态。
            snsr1_close_time++;
            snsr1_open_time = 0;
            if(snsr1_close_time >= SNSR_VALID_CLOSE_TIME)
            {
                SnsrStatus |= SNSR_1_CLOSE;
                //干簧管吸合后的下一个动作，有效弹开2秒。
                SnsrStatus &= ~SNSR_1_OPEN;
            }
        }
        else
        {   //干簧管弹开状态。
            snsr1_open_time++;
            snsr1_close_time = 0;
            if(snsr1_open_time >= SNSR_VALID_OPEN_TIME)    
                SnsrStatus |= SNSR_1_OPEN;
        }
        
        if(snsr1_valid_time > SNSR_MIN_VALID_TIME)
            ;  //数据不变，防止溢出。
        else
            snsr1_valid_time++;
        
        if(((SnsrStatus & SNSR_1_OPEN) != 0)
        && ((SnsrStatus & SNSR_1_CLOSE) != 0))
        {   //snsr1有效吸合。
            SnsrStatus &= ~(SNSR_1_OPEN + SNSR_1_CLOSE);
            snsr1_open_time = 0;
            snsr1_close_time = 0;
            
            if(snsr1_valid_time > SNSR_MIN_VALID_TIME)
                snsr1_imp_cnt++;
            
            snsr1_valid_time = 0;
            Pres.SystemStatus |= VOLUME_SNSR_SIGN_F;   //正常计数.
        }
        
        if((VOLUME_SNSR_2_PxIN & VOLUME_SNSR_2_P) == 0)
        {   //干簧管吸合状态。
            snsr2_close_time++;
            snsr2_open_time = 0;
            if(snsr2_close_time >= SNSR_VALID_CLOSE_TIME)
            {
                SnsrStatus |= SNSR_2_CLOSE;
                //干簧管吸合后的下一个动作，有效弹开2秒。
                SnsrStatus &= ~SNSR_2_OPEN;
            }
        }
        else
        {   //干簧管弹开状态。
            snsr2_open_time++;
            snsr2_close_time = 0;
            if(snsr2_open_time >= SNSR_VALID_OPEN_TIME)
                SnsrStatus |= SNSR_2_OPEN;
        }
        
        if(snsr2_valid_time > SNSR_MIN_VALID_TIME)
            ;  //数据不变，防止溢出。
        else
            snsr2_valid_time++;

        if(((SnsrStatus & SNSR_2_OPEN) != 0)
        && ((SnsrStatus & SNSR_2_CLOSE) != 0))
        {   //snsr2有效吸合。
            SnsrStatus &= ~(SNSR_2_OPEN + SNSR_2_CLOSE);
            snsr2_open_time = 0;
            snsr2_close_time = 0;
            
            if(snsr2_valid_time > SNSR_MIN_VALID_TIME)
                snsr2_imp_cnt++;
            
            snsr2_valid_time = 0;
            
            if(Pres.SystemStatus & VOLUME_SNSR_SIGN_F)   //正常计数.
            {
                Pres.SystemStatus &= ~VOLUME_SNSR_SIGN_F;   
                MainLoopOption |= DO_ONE_VALID_IMP;  
                snsr1_imp_cnt = 0;
                snsr2_imp_cnt = 0;
            }
        }
        
        //干簧管坏的判断。
        if((snsr1_imp_cnt >= SNSR_BREAK_IMP_CNT) 
        || (snsr2_imp_cnt >= SNSR_BREAK_IMP_CNT))
        {
            if(((Pres.FalseStatus & SNSR_BREAK_F) == 0))
            {
                MainLoopOption |= DO_SNSR_BREAK;  //单根干簧管连续5个脉冲，视为另一干簧管断裂。
            }
            snsr1_imp_cnt = 0;
            snsr2_imp_cnt = 0;
        }  
    }  

    //按键处理
    static char pressCnt = 0;           /*记录按键按下时间,用于判断长按,短按*/
    if((Pres.SystemStatus & KEY_PRESSING_F) == 0)
    {
        pressCnt = 0;
    }
    else
    {   //           
        if(VIEW_KEY_PxIN & VIEW_KEY_P)
        {   //电平为高,按键弹开.
            Pres.SystemStatus &= ~KEY_PRESSING_F;
            pressCnt = 0;
            MainLoopOption |= DO_KEY_SHORT_PRESS;    
        }
        else
        {   //电平为低,按键还按着.
            pressCnt++;                
			if(pressCnt > 23)     //bt为0.125秒中断,24为长按3秒.
            {
                Pres.SystemStatus &= ~KEY_PRESSING_F;
                MainLoopOption |= DO_KEY_LONG_PRESS;        
            }
        }      
    }
	
	#if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)
	if(BleProcessed == BLE_IDLE)   //模组处于正常状态.	
	{
		if((Pres.SystemStatus & BLE_CONNECTING_F) == 0)   //模组处于断开状态
		{
			if((BLE_CONN_IND_PxIN & BLE_CONN_IND_P) == 0)  //出现CONN_IND低电平,表示BLE开始连接
			{
				Pres.SystemStatus |= BLE_CONNECTING_F;  
				BLE_PWRCTL_PxBCLR |= BLE_PWRCTL_P;		    //休眠控制引脚,置低：唤醒模组，并且不允许模组进入休眠状态  
				
				LCDis(VIEW_BLE_LINK,PER_VIEW_DIS_SEC);    
				//
				BleProcess = BLE_GO_LISTEN; 
				Pres.ConnectingTimer = 0;     //从新开始计时.
			}			
		}
		else
		{   //
			if(BLE_CONN_IND_PxIN & BLE_CONN_IND_P)  //连接状态,出现CONN_IND高电平,表示BLE断开连接
			{
				Pres.SystemStatus &= ~BLE_CONNECTING_F; 
				BleProcess = SET_RAW_DATA;          //连接过程可能进行了充值,初始化等操作,所以断开连接需要及时刷新rawData.
			}
			else
			{
				Pres.ConnectingTimer++;
				if(Pres.ConnectingTimer >= DFT_CONNECTED_LIMIT)
				{
					Pres.ConnectingTimer = 0;    //这里必须清0，否则，可能出现每秒钟进入 BleProcess = SET_RAW_DATA;
					BleProcess = SET_RAW_DATA;   //连接过程可能进行了充值,初始化等操作,所以断开连接需要及时刷新rawData.
				}
				else
				{
					static unsigned short prev_offset = 0;                   					
					if(BleUartOffset > 1)  //接收到起始符后，如果相邻两次进入bt，BleUartOffset无进展，说明停滞。
					{
						if(prev_offset != BleUartOffset)
						{
							prev_offset = BleUartOffset;
						}
						else
						{
							if(BleUartFlg != BLE_UART_RX_OK)
							{
							    prev_offset = 0;
							    BleUartRxPrepare();
							}
						}
					}
				}
			}
		}
	}
    #endif

	if(DisView == VIEW_CHR_UPLINK)
	{
		LCDis(VIEW_CHR_UPLINK,PER_VIEW_DIS_SEC);			
	}

    static char rtcCnt = 0;   
    rtcCnt++;     
	if(rtcCnt > 7)    //RTC每1/8秒进1次中断.必须为每秒进入处理,内部运行软时钟和计数reqInterval.	
    {   //
        rtcCnt = 0;   //每秒钟处理数据.

		/*WDT Feed*/ 
        #if !DEBUG
		WDTFeedCnt++;
		if(WDTFeedCnt >= WDT_FEED_INTERVAL)
		{
			MainLoopOption |= DO_WDT_FEED;			
		}
        #endif
		
		/*探测器绑定应答*/
		if(BindingAckCnt > 0)
		{
			BindingAckCnt--;
			MainLoopOption |= DO_BINDING_ACK;		
		}

		if(Cat1Process == POWERED_CLOSED_OR_CAT1_IDLE && Cat1Processing != POWERED_CLOSED_OR_CAT1_IDLE)    
        {   //指令执行中
            char second;            
            Cat1ProcessingTime++;        
            second = Cat1ProcessingTime;  

		    if(Cat1Processing == EXE_SEND_DATA)
            {   //                    
                second %= SEND_INTERVAL;     
            }               
            else
            {
                second %= THE_REST_INTERVAL;     
            }    

            if(second == 0)
            {
                Cat1Process = Cat1Processing;  
            }
            
            switch(Cat1Processing)
            { 
            case POWERED_OPEN:
                if(Cat1ProcessingTime >= 2)     //供电后2秒，去开机 《Lierda_NT26-KCN%20B系列硬件设计手册_Rev1.8.pdf》：在拉低PWRKEY引脚之前，需保证VBAT电压稳定，建议从VBAT上电到拉低PWRKEY引脚之间的时间间隔不少于30ms
                {   //
                    Cat1Process = ON_PWRKEY_DOWN;  //去按下开机按键
                }    
                break;  
            case ON_PWRKEY_DOWN:
                if(Cat1ProcessingTime >= 5)         //《Lierda NT26-FCN&NT26-KCN系列模组_Q兼容指令_TCPIP应用指导_Rev1.0》：建议开机流程：PWRKEY拉低2’s后再拉高
                {   //                              //《BJHH?HM609A系列_TCP(IP)应用指导_V1.0(1).pdf》：建议开机流程：PWRKEY拉低2’s后再拉高
                    Cat1Process = ON_PWRKEY_UP;     //《硬件兼容性手册_ML307系列适用_V3.4.0.pdf》，将PWR_ON/OFF引脚拉低2s ~ 3.5s
                }                                   // 综合考虑，这里选择 >= 5
                break;              
            case EXE_AT_IPR_:
                if(Cat1ProcessingTime >= 20)         
                {   //   			
					if((Pres.SystemStatus & USER_USED_F) == 0)  //未开户表，考虑是模块首次上电，因串口波特率不匹配，正常会进入到这，然后去改波特率
					{   
						Cat1Process =  EXE_AT_IPR;      /*115200 -> 9600*/						
					}
					else
					{   //已开户表，波特率查询错误，应该是模组未能正常开机导致，这里进行重复操作
					    if(LeftoverUpTime > 0)   
                        {   //
                            LeftoverUpTime--;							
							Cat1Process = POWERED_OPEN;  //直接再次发送.
                        }
                        else
                        {   //重复都未成功，考虑会否开户后更改了模组？以及考虑报故障一致性，去执行更改波特率，如果过串口故障，模组硬件故障等停在更改波特率
							Cat1Process =  EXE_AT_IPR;      /*115200 -> 9600*/	
                        }						
					}					
                }    
                break;
            case EXE_AT_IPR:
			case EXE1_AT_IPR:
                if(Cat1ProcessingTime >= 15)         
                {   //
                    Cat1Processed = Cat1Processing;   
					Pres.Cat1ProcessedHist = Cat1Processed;   
					Cat1Process = OFF_PWRKEY_DOWN; 
                }    
                break;
            case EXE_AT_CGSN:    
                if(Cat1ProcessingTime >= 15)         
                {   //
                    Cat1Processed = Cat1Processing;  
					Pres.Cat1ProcessedHist = Cat1Processed;   
					Cat1Process = OFF_PWRKEY_DOWN;   //不能正常接收CGSN，很可能是串口通讯问题，不执行关机指令，直接通过PWRKEY按键关机  
                }
                break;				
			case EXE_ATI:    
                if(Cat1ProcessingTime >= 15)         
                {   //
                    Cat1Processed = Cat1Processing;   
					Pres.Cat1ProcessedHist = Cat1Processed;   
					Cat1Process = OFF_PWRKEY_DOWN;   //不能识别模组的具体型号，不执行关机指令，直接通过PWRKEY按键关机  
                }
                break;	
            case EXE_AT_CPIN_:  
            case EXE_AT_CFUN_:       
                if(Cat1ProcessingTime >= 25)              //AT+CPIN? 最大响应时间为25秒
                {   //
                    Cat1Processed = Cat1Processing;     
					Pres.Cat1ProcessedHist = Cat1Processed;   
					Cat1Process = (Cat1UartRxOk == 1) ? EXE_AT_POWD : OFF_PWRKEY_DOWN;   //串口正常的情况下，指定时间未能收到预期应答，则直接关机，如果是串口通讯问题，复位或关机    
				}
                break;          
            case EXE_AT_CGATT_:    
            case EXE_AT_CEREG_:
                if(Cat1ProcessingTime >= 70)               //最大响应时间为70秒
                {   //
                    Cat1Processed = Cat1Processing;   
					Pres.Cat1ProcessedHist = Cat1Processed;   
					Cat1Process = (Cat1UartRxOk == 1) ? EXE_AT_POWD : OFF_PWRKEY_DOWN;   //串口正常的情况下，指定时间未能收到预期应答，则直接关机，如果是串口通讯问题，复位或关机   
				}
                break;    
			case EXE_AT_SEND:
                if(Cat1ProcessingTime >= THE_REST_INTERVAL - 1)    // EXE_AT_QISEND指令不进行重复操作，因为重复可能把“AT+QISEND=0,xx”当作数据发送了。 
                {   //
                    Cat1Process = EXE_SEND_DATA;    
                }                 
                break; 			
            case EXE_SEND_DATA:
                if(Cat1ProcessingTime >= SEND_INTERVAL - 1)       // EXE_SEND_DATA指令不进行重复操作，因为重复可能把下发的数据当作无效指令忽略    
                {   //                                            
					Cat1Process = EXE_SEND_DATA_QUERY;      //仿真测试中，容易出现收不到"SEND OK"应答，进入到此处，通过查询指令进行恢复。
				}    
                break;	
		    case EXE_SEND_DATA_QUERY:	
				if(Cat1ProcessingTime >= 25)
                {   //
                    Cat1Processed = Cat1Processing;   
					Pres.Cat1ProcessedHist = Cat1Processed;   
					Cat1Process = (Cat1UartRxOk == 1) ? EXE_AT_POWD : OFF_PWRKEY_DOWN;   //串口正常的情况下，指定时间未能收到预期应答，则直接关机，如果是串口通讯问题，复位或关机 
				}                 
                break;
            case EXE_AT_RD:
                if(Cat1ProcessingTime >= 15)    
                {   //数据上报完成.
                    if((Pres.SystemStatus & GET_COULD_RSP_F) == 0)
                    {   //未收到云端应答.
                        //如果此步模组死机了，可以在下步骤的EXE_AT_LIPSEND发现，这里就不考虑对模组进行复位
                        if(LeftoverUpTime > 0)   
                        {   //
                            LeftoverUpTime--;
                            Cat1Process = EXE_AT_SEND;  //直接再次发送.
                        }
                        else
                        {
							Cat1Processed = Cat1Processing;  
							Pres.Cat1ProcessedHist = Cat1Processed;   
                            Cat1Process = EXE_AT_POWD; 
							
							//本次上报无云端应答
							Pres.NoCouldAckCnt++;
                        }
                    }
                    else
                    {   //收到云端应答，说明数据成功上报。
                        if(Pres.UpLocation == END_FRAME_UP)
                        {
                            Cat1Process = EXE_AT_CLOSE;

							//收到云端应答
							ClearDetPass();    //最近次的报警器透传数据已经成功上报，则清零，避免重复上报.
							Pres.NoCouldAckCnt = 0;
							Pres.Cat1ProcessedHist = POWERED_CLOSED_OR_CAT1_IDLE;    //收到应答，说明故障已经上报给云端，这里要清0
                        }
                        else
                        {
                            Pres.UpLocation =  END_FRAME_UP;
                            LeftoverUpTime = DFT_RELINK_TIME;
                            Cat1Process = EXE_AT_SEND;
                        }
                    }                                              
                }  
                break;
            case EXE_AT_POWD:
                if(Cat1ProcessingTime >= 15)    
                {   //
                    Cat1Process = POWERED_CLOSE;       //指令关机没有收到预期的“POWERED DOWN”，认为已经成功关机，不能再按键关机，否则可能出现重复开机的情况，而且15秒时间，已经过了推荐的供电维持时间，可以直接下电。
                }    
                break;  
            case OFF_PWRKEY_DOWN:              //《Lierda_NT26-KCN%20B系列硬件设计手册_Rev1.8.pdf》在开机状态下，拉低PWRKEY持续650ms后释放            ；  模组内部进行系统关机，从PWRKEY拉低到关机完成时间约2s；
                if(Cat1ProcessingTime >= 5)    //《硬件兼容性手册_ML307系列适用_V3.4.0.pdf》将PWR_ON/OFF引脚拉低3.5s ~ 4s
                {   //
                    Cat1Process = OFF_PWRKEY_UP;          
                }    
                break;  
            case KEEP_POWER:
                if(Cat1ProcessingTime >= 12)     //<<Lierda NT26-FCN&NT26-KCN系列模组_Q兼容指令_TCPIP应用指导_Rev1.0>> 推荐关机后维持电源12秒时间再下电
                {   //
                    Cat1Process = POWERED_CLOSE;    
                }    
                break; 
			//case EXE_ATE0:         	
            //case EXE_AT_CIMI:        
            //case EXE_AT_CGPADDR:    
            //case EXE_AT_CSQ:     
			//case EXE_AT_QIOPEN:
            //case EXE_AT_QISTATE_: 
            default: 
                if(Cat1ProcessingTime >= 15)
                {   //
                    Cat1Processed = Cat1Processing;   
					Pres.Cat1ProcessedHist = Cat1Processed;   
					Cat1Process = (Cat1UartRxOk == 1) ? EXE_AT_POWD : OFF_PWRKEY_DOWN;   //串口正常的情况下，指定时间未能收到预期应答，则直接关机，如果是串口通讯问题，复位或关机  
                }                 
                break;
            }
        }
         		
		#if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)
		if(BleProcess == BLE_IDLE && BleProcessing != BLE_IDLE)
		{
			char second;
		   
			BleProcessingTime++;        
			second = BleProcessingTime;  
			
			second %= 5;    //其余的实测都是秒回数据,且也是支持重复执行的,这里设置5秒,                                  
							//时间太短,会过于频繁执行BLE_GO_LISTEN
			if(second == 0)
			{
				BleProcess = BleProcessing;  
			}
			
			if(BleProcessingTime >= 15)
			{               
				BleProcess = (BleProcessing == BLE_PIN_RESET) ? BLE_GO_SLEEP : (BleProcessing == BLE_CMD_RESET) ? BLE_PIN_RESET : BLE_CMD_RESET;                   
			}
		}
		#endif
	
		if(Cat1Process == POWERED_CLOSED_OR_CAT1_IDLE && Cat1Processing == POWERED_CLOSED_OR_CAT1_IDLE 
		&& BleProcess == BLE_IDLE && BleProcessing == BLE_IDLE && Pres.Module != 0) 
		{   //                                               //通过Pres.Module != 0，确认Pres数据有效，而并非是初始化后的原始数据。              
			static unsigned short adv_timer = 0;
			adv_timer++;
			if(adv_timer >= DFT_RAW_INTERVAL)	
			{   //
				adv_timer = 0;  				
				#if (BLE_LPUART0_TX_P | BLE_LPUART1_TX_P)
				BleProcess = (BleProcessed == BLE_IDLE) ? SET_RAW_DATA : BLE_CMD_RESET; 
                #endif
			} 
			else
			{   //故障变化或者到点
				Cat1ReqTimer++;
				if(Pres.FalseStatusMi != Pres.FalseStatus  //故障变化，ADV_DATA_UP上报会同步故障状态
				|| Cat1ReqTimer > ((unsigned long)Pres.ReqInterval * 60))  //到点
				{   //
					Pres.FalseStatusMi = Pres.FalseStatus;  
					Cat1ReqTimer = 0;  
					//广播数据在NB发送数据前实时装载,如在此处装载,可能出现MeterId还未生成的情况.
					Pres.UpLocation = ADV_DATA_UP;          
					LeftoverUpTime = DFT_RELINK_TIME;             
					Cat1Process = POWERED_OPEN;         
				}
				
				//探测器触发计时，是空闲计时，即，CAT1或BLE工作过程不统计时间.
				Pres.DetLinkElapsed++;	
                //#if DEBUG
				//if(((Pres.FalseStatus & DET_OFFLINE_F) == 0) && (Pres.DetLinkElapsed > (unsigned long)Pres.DetPara.UnlinkTrigger * 60))  //测试状态，参数值1表示1分钟	
                //#else
				if(((Pres.FalseStatus & DET_OFFLINE_F) == 0) && (Pres.DetLinkElapsed > (unsigned long)Pres.DetPara.UnlinkTrigger * 3600))  //每小时
                //#endif
				{
					Pres.FalseStatus |= DET_CHECKIN_ERR_F;			
				}
				else
				{
					Pres.FalseStatus &= ~DET_CHECKIN_ERR_F;	
				}
			}               
		}    

        RunCalendar(&Pres.Cal.year); 

        if(Pres.Cal.second == 0)
        {   //每分钟0秒处理事项			
			//禁止按键上报功能时间控制
			if(Pres.FalseStatus & DISABLED_KEY_F)	
			{   //
				DisabledKeyCnt++;
				if(DisabledKeyCnt >= DISABLED_KEY_TIME)
				{
					Pres.FalseStatus &= ~DISABLED_KEY_F;
				}
			}
			
			//为预防按键死机,每分钟校准按键.
			#if KEY_POWER_P
			if(Pres.SystemStatus & KEY_PRESSING_F)
			{
				if((VIEW_KEY_PxIN & VIEW_KEY_P) == 0)
				{   //连续的2分钟的第0秒都被按着,认定为触摸按键故障,进行重启.
					KEY_POWER_PxBCLR |= KEY_POWER_P;
					Delayms(150);    //根据TTP223E-BA6(Yongjia(永嘉)).pdf文件，deepseek推荐延时100-150ms        
					KEY_POWER_PxBSET |= KEY_POWER_P;
				}
				else
				{
					Pres.SystemStatus &= ~KEY_PRESSING_F;
				}
			}
			else
			{
				if((VIEW_KEY_PxIN & VIEW_KEY_P) == 0)    
					Pres.SystemStatus |= KEY_PRESSING_F;    //低电平表示按键被按着.
				else
					Pres.SystemStatus &= ~KEY_PRESSING_F;
			}
			#endif

			if(Pres.Cal.minute == 0 && Pres.Cal.hour == 0)
			{   //每天0：0：0处理事项，、
				//1）存在新增的流量，则保存
				if(Pres.NewImp == 1)   //定时保存，减少掉电保存的机率，提高程序可靠性     
				{   //
				    UpdateFlashPresData();    
				}
				
				//2）阶梯结算
				//默认时钟正常的情况，年阶梯每年的1月1日，月阶梯是每月的1日，但考虑个别表，结算日未正常上电，在非结算日换上电池，如果日期已经跨结算日，程序不是立即结算，而是推迟到下一个0时0分0秒结算 
				if((Pres.RunningMode == YEAR_STEP_MODE && Pres.Cal.year > Pres.StepStart.year) /*跨年*/
				|| (Pres.RunningMode == MONTH_STEP_MODE && (Pres.Cal.year > Pres.StepStart.year || (Pres.Cal.year == Pres.StepStart.year && Pres.Cal.month > Pres.StepStart.month)))) /*跨年 || 跨月*/
				{   //
					Pres.PrevStepTotalV = Pres.StepTotalV;
					Pres.StepTotalV = 0;
					Copy(&Pres.Cal.year, &Pres.StepStart.year, 3);
					UpdateFlashPresData();				
				}
			}
			
			if(Pres.Cal.minute == 0 && Pres.Cal.hour == 0 && Pres.Cal.day == 1)
			{   //每月1号的0时0分0秒，月数据保存    
				Pres.MonthlyV[6] = Pres.MonthlyV[5];
				Pres.MonthlyV[5] = Pres.MonthlyV[4];
				Pres.MonthlyV[4] = Pres.MonthlyV[3];
				Pres.MonthlyV[3] = Pres.MonthlyV[2];
				Pres.MonthlyV[2] = Pres.MonthlyV[1];
				Pres.MonthlyV[1] = Pres.MonthlyV[0];
				Pres.MonthlyV[0] = 0;    
				UpdateFlashPresData();
			}
        }

		//电压的测量和判断
	    AdcRegInit_VREF(POWER_ADC_CHANNEL);
		Pres.Voltage_ = AdcSimpleBatteryV(); 
		//
		if(((Pres.FalseStatus & POWER_LOW_1ST_F) == 0) 
        && ((Pres.FalseStatus & POWER_LOW_2ND_F) == 0))
        {
            static char down = 0;  
			static char low1 = 0;

            DisOff_batt();
			if(Pres.Voltage_ < POWER_DOWN_VOLT)
			{
				down++;
			}
			else
			{
				down = 0;
			}

			if(Pres.Voltage_ < POWER_LOW1_VOLT) 
			{
				low1++;
			}
			else
			{
				low1 = 0;
			}
			
			if(down > 1)     
			{
				down = 0;
				low1 = 0;
				MainLoopOption |= DO_POWER_LOW_2ND;
			}
            else if(low1 > 60)   
            {
                down = 0;
				low1 = 0;
                MainLoopOption |= DO_POWER_LOW_1ST;
            }
        }
        else if(((Pres.FalseStatus & POWER_LOW_1ST_F) != 0) 
        && ((Pres.FalseStatus & POWER_LOW_2ND_F) == 0))
        {
			static char down = 0;  
			static char low2 = 0;

			DisBlink_batt();
    
            if(Pres.Voltage_ < POWER_DOWN_VOLT)
			{
				down++;
			}
			else
			{
				down = 0;
			}

			if(Pres.Voltage_ < POWER_LOW2_VOLT) 
			{
				low2++;
			}
			else
			{
				low2 = 0;
			}
			
            if(down > 1 || low2 > 60)       
            {
				down = 0;
                low2 = 0;
                MainLoopOption |= DO_POWER_LOW_2ND;
            }
        }
        else
        {   
			static char on = 0;    
      
			if(Pres.Voltage_ < POWER_ON_VOLT)  
			{
				on = 0; 
				DisBlink_batt();
			}
			else
			{
				on++;
				DisOn_batt();
			} 
			
			if(on > 11)
			{
				on = 0;
				MainLoopOption |= DO_POWER_ON;
			}	
			else if(on > 4)  //为了避免电池回升造成旧电池重新上电，这里去开启CAT1模组上报，以增加整机功耗。  
			{
				Cat1ReqTimer = MAX_REQ_INTERVAL_SEC;    //上报时间设置为ReqInterval最大可能值,条件许可情况下,即刻上传起始帧.
			}			
        }  

        /*液晶的循环显示*/
        if(DisTimer != 0)  
        {
            DisTimer--;
        }
        else
        {   			
			//本来舒总提议，去掉常规的逐屏显示，但后续考虑，为了方便用户手机录屏，液晶还是规划整套循环显示.
			/* 剩余                                     
             - 购入                                    
             - 累计  ----（金额模式）                              
                 |          - 阶梯累计
              计 |          - 阶梯1单价1
              量 |          - 阶梯2单价2
              模 |          - 阶梯3单价3
              式 |          - 当前日期
			     |          - 当前时间								 
			- 表号H	-----							 
			- 表号L								
			- 版本号							  
			- 公司号	
			- 模组故障码  	  (故障规划在最后，便于出现故障时和剩余的循环显示）				  
			- 表故障码		（仅存在故障时显示，否则跳过）			  
			- 剩余								 
           */                                          
			
			switch(DisView)
			{
			case VIEW_REMAIN:
				if(Pres.SystemStatus & CAT1_UPLINKING_F)
				{
					LCDis(VIEW_CHR_UPLINK,PER_VIEW_DIS_SEC);				
				}			
				else if(Cat1Processed != POWERED_CLOSED_OR_CAT1_IDLE) 
				{
					LCDis(VIEW_MODULE_ERRCODE,PER_VIEW_DIS_SEC);   
				}
				else if(Pres.ClientId == 0 && Pres.TotalV == 0 && Pres.RemainX == 0)   
				{       //未开户的表长显表号
					LCDis(VIEW_METERID_ALWAYS,PER_VIEW_DIS_SEC); 
				}
				else if((Pres.ClientId != 0 && ((Pres.FalseStatus & ~DET_OFFLINE_F) != 0))  //已经开户的表，排除 - 报警器离线
				|| ((Pres.FalseStatus & ~(DET_OFFLINE_F | ASK_BUY_F | REMAIN_RUN_OUT_OF_F)) != 0))  //未开户的表，排除 - 报警器离线 | 到达提示量充值量 | 到达允许透支量
				{      
					LCDis(VIEW_FALSE,PER_VIEW_DIS_SEC);					
				}
				else if(Pres.FalseStatus & ASK_BUY_F || Pres.OptionalFunc & LCD_DIS_ON_CEASELESS)
				{
					LCDis(VIEW_REMAIN,PER_VIEW_DIS_SEC); 
				}
				else   
				{
					LCDis(VIEW_LCD_OFF,250); 
				}
				break;				
			case VIEW_LCD_OFF:
				LCDis(VIEW_LCD_OFF,250);    //250秒刷新1次.
				break;
			case VIEW_METERID_ALWAYS:
				if(Pres.SystemStatus & CAT1_UPLINKING_F)
				{
					LCDis(VIEW_CHR_UPLINK,PER_VIEW_DIS_SEC);				
				}	
				else if(Cat1Processed != POWERED_CLOSED_OR_CAT1_IDLE)	
				{
					LCDis(VIEW_MODULE_ERRCODE,PER_VIEW_DIS_SEC);   
				}
				else if((Pres.FalseStatus & ~(DET_OFFLINE_F | ASK_BUY_F | REMAIN_RUN_OUT_OF_F)) != 0)   //报警器离线 | 到达提示充值量 | 到达允许透支量
				{
					LCDis(VIEW_FALSE,PER_VIEW_DIS_SEC);					
				}
				else
				{
					LCDis(VIEW_METERID_ALWAYS,PER_VIEW_DIS_SEC);  
				}
				break;  
			case VIEW_PURCHASE:             
				LCDis(VIEW_TOTAL,PER_VIEW_DIS_SEC);
				break;
			case VIEW_TOTAL:              
				if(Pres.RunningMode != VOLUME_MODE)
				{
					LCDis(VIEW_STEP_TOTAL,PER_VIEW_DIS_SEC);
				}
				else
				{
					if(ExistMeterIdH())
						LCDis(VIEW_METERID_H,PER_VIEW_DIS_SEC);
					else
						LCDis(VIEW_METERID_L,PER_VIEW_DIS_SEC);	
				} 
                break;  
		     case VIEW_STEP_TOTAL:
                LCDis(VIEW_STEP1_PRICE1,PER_VIEW_DIS_SEC);
                break;
            case VIEW_STEP1_PRICE1:
                LCDis(VIEW_STEP2_PRICE2,PER_VIEW_DIS_SEC);
                break;
            case VIEW_STEP2_PRICE2:
                LCDis(VIEW_STEP3_PRICE3,PER_VIEW_DIS_SEC);
                break;
            case VIEW_STEP3_PRICE3:
				LCDis(VIEW_DATE,PER_VIEW_DIS_SEC);
                break;
			case VIEW_DATE:
				LCDis(VIEW_TIME,PER_VIEW_DIS_SEC);
				break;
			case VIEW_TIME:
				if(ExistMeterIdH())
					LCDis(VIEW_METERID_H,PER_VIEW_DIS_SEC);
				else
					LCDis(VIEW_METERID_L,PER_VIEW_DIS_SEC);	
				break;	
			case VIEW_METERID_H:
				LCDis(VIEW_METERID_L,PER_VIEW_DIS_SEC);
				break;
			case VIEW_METERID_L:
				LCDis(VIEW_VERSION,PER_VIEW_DIS_SEC);
				break;
			case VIEW_VERSION:
				LCDis(VIEW_CLIENT_ID,PER_VIEW_DIS_SEC);
				break;
			case VIEW_CLIENT_ID:
				LCDis(VIEW_MODULE_ERRCODE,PER_VIEW_DIS_SEC);
				break;
			case VIEW_MODULE_ERRCODE:				
				if(GetFalseStatusView())   
					LCDis(VIEW_FALSE,PER_VIEW_DIS_SEC);
				else
					LCDis(VIEW_REMAIN,PER_VIEW_DIS_SEC);
				break;
			default:             
				LCDis(VIEW_REMAIN,PER_VIEW_DIS_SEC);
				break;
			}
        }
	}

    if(MainLoopOption != 0 || Cat1Process != POWERED_CLOSED_OR_CAT1_IDLE || BleUartFlg == BLE_UART_RX_OK || BleProcess != BLE_IDLE)   
    {
		SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT;  需要返回主程序去处理.
		DeepSleep = 0;
    } 
}

//////////////////////////
void PORTA_IRQHandler(void)
{
	#if OPERATE_CARD_P
	#if !(OPERATE_CARD_Px_STAT - PA_STAT)
	if(Pres.OptionalFunc & CARD_OPERATE_ENABLE 
    && OPERATE_CARD_Px_STAT & OPERATE_CARD_P)
    {   
        char cnt = 0;
        //连续50ms电平为高，则为高电平。
        while(1)
        {
            Delayms(1);
            if(OPERATE_CARD_PxIN & OPERATE_CARD_P)
            {   //引脚电平为高，视为干扰。
                break;
            }
            else
            {   //连续100ms低电平，
                cnt++;
                if(cnt > 50)
                {   //
                    MainLoopOption |= DO_OPERATE_CARD; 
                    break;
                }
            }
        }        
    }
	
	OPERATE_CARD_Px_ICLR &= ~OPERATE_CARD_P;    //清除中断标志
    #endif
    #endif

	#if !(VIEW_KEY_Px_STAT - PA_STAT)
    if(VIEW_KEY_Px_STAT & VIEW_KEY_P)
    {
        char cnt = 0;
        while(1)
        {
            Delayms(1);
            if(VIEW_KEY_PxIN & VIEW_KEY_P)
            {   //引脚电平为高，视为干扰。
                break;
            }
            else
            {   //连续100ms低电平，
                cnt++;
                if(cnt > 100)
                {   //
                    Pres.SystemStatus |= KEY_PRESSING_F;
                    break;
                }
            }
        }        
    } 
  
	VIEW_KEY_Px_ICLR &= ~VIEW_KEY_P;    //清除中断标志
    #endif
	
    if(MainLoopOption != 0)
    {
        SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT;
		DeepSleep = 0;
    }   
}

//////////////////////////
void PORTB_IRQHandler(void)
{
	#if !(VIEW_KEY_Px_STAT - PB_STAT)
    if(VIEW_KEY_Px_STAT & VIEW_KEY_P)
    {
        char cnt = 0;
        while(1)
        {
            Delayms(1);
            if(VIEW_KEY_PxIN & VIEW_KEY_P)
            {   //引脚电平为高，视为干扰。
                break;
            }
            else
            {   //连续100ms低电平，
                cnt++;
                if(cnt > 100)
                {   //
                    Pres.SystemStatus |= KEY_PRESSING_F;
                    break;
                }
            }
        }        
    } 
  
	VIEW_KEY_Px_ICLR &= ~VIEW_KEY_P;    //清除中断标志
    #endif
	 
	//if(MainLoopOption != 0)
	//{
	//	SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
	//  DeepSleep = 0;
	//}       
}

///////////////////////////////
void PORTC_IRQHandler(void)
{
	#if OPERATE_CARD_P
	#if !(OPERATE_CARD_Px_STAT - PC_STAT)
	if(Pres.OptionalFunc & CARD_OPERATE_ENABLE 
	&& OPERATE_CARD_Px_STAT & OPERATE_CARD_P)
	{   
		char cnt = 0;
		//连续50ms电平为高，则为高电平。
		while(1)
		{
			Delayms(1);
			if(OPERATE_CARD_PxIN & OPERATE_CARD_P)
			{   //引脚电平为高，视为干扰。
				break;
			}
			else
			{   //连续100ms低电平，
				cnt++;
				if(cnt > 50)
				{   //
					MainLoopOption |= DO_OPERATE_CARD; 
					break;
				}
			}
		}        
	}
	
	OPERATE_CARD_Px_ICLR &= ~OPERATE_CARD_P;    //清除中断标志
	#endif
    #endif

    #if LEAK_SIGNAL_P
	#if !(LEAK_SIGNAL_Px_STAT - PC_STAT)
	if(Pres.OptionalFunc & LEAK_PORT_ENABLE 
	&& LEAK_SIGNAL_Px_STAT & LEAK_SIGNAL_P)
	{   
		char cnt = 0;
		//连续50ms电平为高，则为高电平。
		while(1)
		{
			Delayms(1);
			if(LEAK_SIGNAL_PxIN & LEAK_SIGNAL_P)
			{   //引脚电平为高，视为干扰。
				break;
			}
			else
			{   //连续100ms低电平，
				cnt++;
				if(cnt > 220)
				{   //
					MainLoopOption |= DO_LEAK_SIGN_CTRL;  
					break;
				}
			}
		}        
	}
	
	LEAK_SIGNAL_Px_ICLR &= ~LEAK_SIGNAL_P;    //清除中断标志
	#endif
    #endif
	 
    if(MainLoopOption != 0)
    {
        SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT; 
		DeepSleep = 0;
    }   
}

///////////////////////////////
void PORTD_IRQHandler(void)
{    
    #if OPERATE_CARD_P
	#if !(OPERATE_CARD_Px_STAT - PD_STAT)
	if(Pres.OptionalFunc & CARD_OPERATE_ENABLE 
	&& OPERATE_CARD_Px_STAT & OPERATE_CARD_P)
	{   
		char cnt = 0;
		//连续50ms电平为高，则为高电平。		
		while(1)
		{
			Delayms(1);
			if(OPERATE_CARD_PxIN & OPERATE_CARD_P)
			{   //引脚电平为高，视为干扰。
				break;
			}
			else
			{   //连续100ms低电平，
				cnt++;
				if(cnt > 50)
				{   //
					MainLoopOption |= DO_OPERATE_CARD; 
					break;
				}
			}
		}        
	}
	
	OPERATE_CARD_Px_ICLR &= ~OPERATE_CARD_P;    //清除中断标志
	#endif
    #endif
	
	
	#if !(VIEW_KEY_Px_STAT - PD_STAT)
    if(VIEW_KEY_Px_STAT & VIEW_KEY_P)
    {
        char cnt = 0;
        while(1)
        {
            Delayms(1);
            if(VIEW_KEY_PxIN & VIEW_KEY_P)
            {   //引脚电平为高，视为干扰。
                break;
            }
            else
            {   //连续100ms低电平，
                cnt++;
                if(cnt > 100)
                {   //
                    Pres.SystemStatus |= KEY_PRESSING_F;
                    break;
                }
            }
        }        
    } 
  
	VIEW_KEY_Px_ICLR &= ~VIEW_KEY_P;    //清除中断标志
    #endif

	if(MainLoopOption != 0)
	{
		SCB_SCR &= ~SLEEPONEXIT;  //LPM3_EXIT;
		DeepSleep = 0;
	}   
}

/****************************
Function:     
Description: 液晶公共信息的显示   
Input:                       
Return:      
Others:     
********************************/
void CardUplink(char bleSeg)
{
    Pres.UpExplain = OPERATION_EXECUTED_SUCC;   
    LoadBleUpInfo(bleSeg);     
    UpdateFlashPresData();

    Copy(&Pres.BleMac[0], &Buf.Data[0], 6);                   
    Copy((char*)&BleUp.BleSegClientId, &Buf.Data[7], BLE_UP_INFO_LEN);   

    Pres.UpLocation = BLEM_DATA_UP;
    LeftoverUpTime = DFT_RELINK_TIME; 
    Cat1Process = POWERED_OPEN;     
}

/****************************
Function:  UplinkGatewayData   
Description:  加密模式和明文模式的partnerId不同。
Input:                       
Return:      
Others:  

* 测试用例1：设备向平台上报数据 - deviceReq
* byte[0]表示deviceReq,必须为0x00
* byte[1]为cmd，cmd = 0表示携带Connectivity.
* 1) 00 00 00 01 00 02 00 03    //cmd = 0；需要解码Connectivity信息，signalStrength = 1；linkQuality = 2；cellId = 3；
* 2） 00 01 11 22 33 44 55 66 77 88 99 00 aa bb cc dd ee ff   //cmd != 0；返回Information字符串11223344556677889900aabbccddeeff
********************************/
void UplinkGatewayData(char* data, char len, unsigned short clientId)
{
    //char totalLen;
    char buf[8];  
    short offset;
    
    //buf[0x00] = 0x00;                              //deviceReq          
    //buf[0x02] = 0x0f;                              //partnerId固定参数0x0f, 为BleGateway协议.
    //buf[0x03] = 0xff;                              //(不可更改）BLEM2无BLE模组，BleProcessed传入0xff表示， 后台通过判断该参数，过滤出BLEM2，不存储tb_blemgatewaydata表。  
    //buf[0x00] = 0x00;      //预留参数，预留partnerId
	
	buf[0x00] = Pres.Cat1ProcessedHist;              //返回近一次的故障代码，便于后台观察
    buf[0x01] = Pres.UpLocation; 
    Copy((char*)&clientId, &buf[2], 2);   
    Copy((char*)&Pres.Imsi[2], &buf[4], 4);           //NB表有通讯携带的deviceId参数，所以无需Imsi[2.3.4.5]，但UDP模式下，无deviceId参数，需要自身携带识别码。
	offset = 0;
	
    ByteToHexStr(buf, &Cat1UartBuf[offset], 8);   
    offset += 8 * 2;

    if(len > 0)
    {   //
        ByteToHexStr(data, &Cat1UartBuf[offset], len);  
        offset += len * 2;  
    }
    
    Cat1UartBuf[offset] = '\"';
    offset++;

    Cat1UartBuf[offset] = '\r';   //
    offset++;
    
    Cat1UartBuf[offset] = '\0';   //确保有结束符.
    offset++;

	Cat1UartTxStr_(Cat1UartBuf);
}

/****************************
Function:  ParseUartBuf   
Description: 解析UartBuf[]中的报文数据   
Input:                       
Return:      
Others:     
********************************/
void ParseUartBuf(char offset)
{
    HexStrToByte(&Cat1UartBuf[offset], (char*)&NbDown.Sort, DATA_BUF_LEN * 2);    //UDP平台后台                      
	if(NbDown.Sort != SORT_PASS_DATA)
	{
		Cat1Process = EXE_AT_RD;
	}
	else
	{   //
		Copy(&NbDown.Info[0], (char*)&BleDown.ClientId, BLE_DOWN_INFO_LEN);  
		DecodeBleDownToPres();             //解码BleDown中的数据,解码结果通过Pres.DownlinkAck,Pres.BleSeg体现.             
		LoadBleUpInfo(Pres.BleSeg);        //把解码后对应的Seg,导入到BleUp.
		UpdateFlashPresData();             //
		
		Copy(&Pres.BleMac[0], &Buf.Data[0], 6);                   
		Copy((char*)&BleUp.BleSegClientId, &Buf.Data[7], BLE_UP_INFO_LEN);   

		Pres.UpLocation = BLEM_DATA_UP;
		LeftoverUpTime = DFT_RELINK_TIME;
		Cat1Process = EXE_AT_SEND;    
		
		if(Pres.BleSeg == PURCHASE_SEG)
		{
			LCDis(VIEW_PURCHASE,PER_VIEW_DIS_SEC);    
		}
		else if(Pres.BleSeg == BASE_INFO_SEG)
		{
			if(Pres.MeterId > 99999999)
				LCDis(VIEW_METERID_H,PER_VIEW_DIS_SEC);
			else
				LCDis(VIEW_METERID_L,PER_VIEW_DIS_SEC);
		} 
	}    
}

/****************************
Function:  UartTx_AT_OPEN   
Description:  根据模块型号发送对应的AT+OPEN指令   
Input:                       
Return:      
Others:     
********************************/
void UartTx_AT_OPEN(char def)
{
	if(def)   
	{   //采用默认字符串 STR_XXOPEN
		if(Pres.ModuleModel == MODEL_ML307R)
		{
			Cat1UartTxStr_(STR_MIPOPEN);   //ML307R模组
		}
		else
		{
			Cat1UartTxStr_(STR_QIOPEN);   //NT26, HM609A		
		}		
	}
	else     
	{   //采用Pres.Endpoint参数
		if(Pres.ModuleModel == MODEL_ML307R)
		{
			sprintf(Temp.B,"AT+MIPOPEN=0,\"UDP\",\"%d.%d.%d.%d\",%d,60,3\r",Pres.Endpoint.ip[0], Pres.Endpoint.ip[1], Pres.Endpoint.ip[2], Pres.Endpoint.ip[3], Pres.Endpoint.port); 
		}
		else
		{
			sprintf(Temp.B,"AT+QIOPEN=1,0,\"UDP\",\"%d.%d.%d.%d\",%d,0,0\r",Pres.Endpoint.ip[0], Pres.Endpoint.ip[1], Pres.Endpoint.ip[2], Pres.Endpoint.ip[3], Pres.Endpoint.port); 		
		}
		
        Cat1UartTxStr_(Temp.B);
	}
}

/****************************
Function:  IsSucc_AT_OPEN   
Description:  根据模块型号发送对应的AT+OPEN指令   
Input:                       
Return:      
Others:     
********************************/
char IsSucc_AT_OPEN(void)
{
	if(Pres.ModuleModel == MODEL_ML307R)
	{
		if((strstr(Cat1UartBuf,"+MIPOPEN: 0,0") || strstr(Cat1UartBuf,"+CME ERROR: 552") ))    //552 TCP/IP 已被使用      0 操作成功
		{
			return 1;		
		}
	}
	else
	{
		if((strstr(Cat1UartBuf,"+QIOPEN: 0,0") || strstr(Cat1UartBuf,"+QIOPEN: 0,563")))       //563 标识被占用          0 操作成功
		{
			return 1;		
		}				
	}
	
	return 0;
}
/****************************
Function:  UartTx_AT_STATE_   
Description:  根据模块型号发送对应的AT+STATE?指令   
Input:                       
Return:      
Others:     
********************************/
void UartTx_AT_STATE_(void)
{
	if(Pres.ModuleModel == MODEL_ML307R)
	{
		Cat1UartTxStr_("AT+MIPSTATE?\r");    //ML307R模组
	}
	else
	{
		Cat1UartTxStr_("AT+QISTATE?\r");    //NT26, HM609A		
	}		
}

/****************************
Function:  IsSucc_AT_STATE_   
Description:  AT+xxSTATE? 指令返回已连接则为成功 
Input:                       
Return:      
Others:     
********************************/
char IsSucc_AT_STATE_(void)
{
	if(Pres.ModuleModel == MODEL_ML307R)
	{
		if(strstr(Cat1UartBuf,"CONNECTED"))    
		{
			return 1;		
		}
	}
	else
	{
		char socket_state;
		CollatingQISTATE_(Cat1UartBuf, &socket_state);     // Temp.B[0]取回socket_state
		if(socket_state == 2)   // 2 "Connected"(已连接)
		{
			return 1;
		}
	}
	
	return 0;
}

/****************************
Function:  UartTx_AT_SEND_   
Description:  根据模块型号发送对应的AT+SEND指令   
Input:                       
Return:      
Others:     
********************************/
void UartTx_AT_SEND(char len)
{
	if(len == 16)
	{
		if(Pres.ModuleModel == MODEL_ML307R)
		{
			Cat1UartTxStr_("AT+MIPSEND=0,16\r");   //ML307R模组
		}
		else
		{
			Cat1UartTxStr_("AT+QISEND=0,16\r");    //NT26, HM609A		
		}		
	}
	else if(len == 70)
	{
		if(Pres.ModuleModel == MODEL_ML307R)
		{
			Cat1UartTxStr_("AT+MIPSEND=0,70\r");   //ML307R模组
		}
		else
		{
			Cat1UartTxStr_("AT+QISEND=0,70\r");    //NT26, HM609A		
		}		
	}		
}

/****************************
Function:  IsSucc_SEND_DATA   
Description:  AT+xxSTATE? 指令返回已连接则为成功 
Input:                       
Return:      
Others:     
********************************/
char IsSucc_SEND_DATA(void)
{	
	if(Pres.ModuleModel == MODEL_ML307R)
	{
		if(strstr(Cat1UartBuf,"+MIPURC:"))  //[2025-05-25_20:10:22]+MIPURC: "rudp",0,1  
		{
			return 1;		
		}
	}
	else
	{
		if(strstr(Cat1UartBuf,"+QIURC:"))    //[2025-05-25 20:07:02]+QIURC: “reev”,0  
		{
			return 1;		
		}
	}
	
	return 0;
}

/****************************
Function:  UartTx_SEND_DATA_QUERY   
Description:  根据模块型号发送对应的发送查询指令 
Input:                       
Return:      
Others:     
********************************/
void UartTx_SEND_DATA_QUERY(void)
{
	if(Pres.ModuleModel == MODEL_ML307R)
	{
		Cat1UartTxStr_("AT+MIPSACK=0\r");    //ML307R模组
	}
	else
	{
		Cat1UartTxStr_("AT+QISEND=0,0\r");     //NT26, HM609A		
	}		
}

/****************************
Function:  UartTx_AT_RD   
Description:  根据模块型号发送对应的AT+RD指令   
Input:                       
Return:      
Others:     
********************************/
void UartTx_AT_RD(void)
{
	if(Pres.ModuleModel == MODEL_ML307R)
	{
		Cat1UartTxStr_("AT+MIPRD=0,1\r");    //ML307R模组
	}
	else
	{
		Cat1UartTxStr_("AT+QIRD=0\r");    //NT26, HM609A		
	}		
}
/****************************
Function:  UartTx_AT_CLOSE   
Description:  根据模块型号发送对应的AT+CLOSE指令   
Input:                       
Return:      
Others:     
********************************/
void UartTx_AT_CLOSE(void)
{
	if(Pres.ModuleModel == MODEL_ML307R)
	{
		Cat1UartTxStr_("AT+MIPCLOSE=0\r");    //ML307R模组
	}
	else
	{
		Cat1UartTxStr_("AT+QICLOSE=0\r");    //NT26, HM609A		
	}		
}

/****************************
Function:  IsSucc_AT_CLOSE   
Description:  
Input:                       
Return:      
Others:     
********************************/
char IsSucc_AT_CLOSE(void)
{	
	if(Pres.ModuleModel == MODEL_ML307R)
	{
		//[2025-07-17_08:14:43]
		//[2025-07-17_08:14:43]OK
		//
		//[2025-07-17_08:14:43]+MIPCLOSE: 0
		//[2025-07-17_08:14:45]
		//[2025-07-17_08:14:45]+CME ERROR: 551
		//[2025-07-17_08:14:46]
		//[2025-07-17_08:14:46]+CME ERROR: 551
		//[2025-07-17_08:14:48]
		//[2025-07-17_08:14:48]+CME ERROR: 551		
		if(strstr(Cat1UartBuf,"OK\r") || strstr(Cat1UartBuf,"+CME ERROR: 551"))    //551 TCP/IP 未被使用
		{
			return 1;		
		}
	}
	else if(Pres.ModuleModel == MODEL_NT26)
	{
		// 在QIOPEN的情况下，实测AT+QICLOSE=0 指令，多次重复执行指令，首次收到应答为OK，后续为ERROR
		//[2025-07-17_08:11:25]OK
		//[2025-07-17_08:11:26]
		//[2025-07-17_08:11:26]ERROR
		//[2025-07-17_08:11:27]
		//[2025-07-17_08:11:27]ERROR
		if(strstr(Cat1UartBuf,"OK\r") || strstr(Cat1UartBuf,"ERROR\r"))    
		{
			return 1;		
		}
	}
	else if(Pres.ModuleModel == MODEL_HM609A_EC801E)	
	{
		// 在QIOPEN的情况下，实测AT+QICLOSE=0 指令，多次重复执行指令，收到的应答都是OK
		//[2025-07-17_08:07:01]OK
		//[2025-07-17_08:07:07]
		//[2025-07-17_08:07:07]OK
		//[2025-07-17_08:07:07]
		//[2025-07-17_08:07:07]OK
		if(strstr(Cat1UartBuf,"OK\r"))    
		{
			return 1;		
		}
	}
		
	return 0;
}
/****************************
Function:  UartTx_AT_POWD   
Description:  根据模块型号发送对应的关机指令   
Input:                       
Return:      
Others:     
********************************/
void UartTx_AT_POWD(void)
{
	if(Pres.ModuleModel == MODEL_HM609A_EC801E)	
	{
		Cat1UartTxStr_("AT+QPOWD\r");   //HM609A | EC801E			
	}
	
	if(Pres.ModuleModel == MODEL_NT26)
	{
		Cat1UartTxStr_("AT+LPOWD\r");    //NT26	
	}
	
	if(Pres.ModuleModel == MODEL_ML307R)
	{
		Cat1UartTxStr_("AT+MPOF=0\r");   //ML307R
	}
}





	


                   
