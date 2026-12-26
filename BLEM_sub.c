/*******************************
** 版权:   
** 文件名:
** 版本：
** 工作环境:
** 作者:      
** 生成日期:
** 功能:
** 相关文件:
** 修改日志:  
*****************************/

//in LCDModule.c
extern void DisplayDec(unsigned long lValue,char cLen);
extern void DisOn_please_buy(void);
extern void DisOn_open(void);
extern void DisOn_close(void);
extern void DisOn_rssi_low(void);
extern void DisOn_rssi_middle(void);
extern void DisOn_rssi_high(void);

//in CommonSubModule.c
extern void ByteToHexStr(char* source, char* dest, short sourceLen);
extern void Copy(char* src,char* dst, short len);
extern void tea(unsigned char *source,unsigned char * dest,unsigned char * inkey, unsigned char flg);
extern char IsEqualArray(char* a1, char* a2, char len);
extern void Delayms(unsigned short n);
extern unsigned short CalCrc(char *ptr, unsigned short len);

//in FlashModule.c
extern void ClrFlashSeg(unsigned long FlashAdd);
extern void ReadFlash(char *ram_add, char *flash_add, short length);
extern void WriteFlash(char *ram_add, char *flash_add, short length);


/****************************
Function:  validDetPass   
Description:  判断Pres.DetPass[]中的数据是否为探测器端上报的数据，根据前6byte数据是否为0判断，非0，则可能为DetMac[],否则为无效数据   
Input:                       
Return:      
Others:     
********************************/
char ValidDetPass(void)
{
	if(Pres.DetPass[0] == 0 
	&& Pres.DetPass[1] == 0 
	&& Pres.DetPass[2] == 0 
	&& Pres.DetPass[3] == 0 
	&& Pres.DetPass[4] == 0 
	&& Pres.DetPass[5] == 0)
	{
		return 0;		
	}
	else
	{
		return 1;		
	}
}

/****************************
Function:  clearDetPass   
Description:  清数组中的Mac为0，从而使数据失效。  
Input:                       
Return:      
Others:     
********************************/
void ClearDetPass(void)
{
	Pres.DetPass[0] = 0; 
	Pres.DetPass[1] = 0; 
	Pres.DetPass[2] = 0; 
	Pres.DetPass[3] = 0; 
	Pres.DetPass[4] = 0; 
	Pres.DetPass[5] = 0;	
}

/****************************
Function:   TouchKeyReset  
Description: 触摸按键重启  
Input:                            
Return:      
Others:     
********************************/
void TouchKeyReset(void)
{
    #if KEY_POWER_P
	KEY_POWER_PxBCLR |= KEY_POWER_P;
    Delayms(50);
	KEY_POWER_PxBSET |= KEY_POWER_P;
    #endif
}

/****************************
Function:     
Description: 检测flash中的数据和对应的效验和是否正确。  
Input:                            
Return:      正确返回1，错误返回0。
Others:     
********************************/
char ValidateFlashData(unsigned long FlashAdd)
{
    unsigned short check_sum;
    check_sum = CalCrc((char*)FlashAdd,(PRES_INFO_LEN - 2)); 
    if(check_sum != *(unsigned short*)(FlashAdd + PRES_INFO_LEN - 2))
    {
        return 0; 
    }
    return 1;    
}

/****************************
Function:     
Description: 有效的FlashVolData数据  
Input:                            
Return:      正确返回1，错误返回0。
Others:     
********************************/
char ValidFlashVolData(unsigned long FlashAdd)
{
	unsigned short check_sum;
    check_sum = CalCrc((char*)FlashAdd,(PRES_VOL_DATA_LEN - 2)); 
    if(check_sum != *(unsigned short*)(FlashAdd + PRES_VOL_DATA_LEN - 2))
    {
        return 0;     //FLASH中的crc错误
    }
	
	if(*(unsigned long*)FLASH_D < Pres.TotalV)
	{
		return 0;	 //FLASH中的累计小于Pres	
	}

	if((*(unsigned long*)FLASH_D == Pres.TotalV) && (*(char*)(FLASH_D + 4) <= Pres.SmallImpCnt))
	{
	    return 0;	 //FLASH中的累计小于等于Pres		
	}
	
    return 1;    
}

/****************************
Function:    arriveAskBuy  
Description: 
Input:                       
Return:      
Others:     
********************************/
char arriveAskBuy(void)
{
    long tmp;   
    if(Pres.RunningMode == VOLUME_MODE)
    {   //当前为计量模式。 
        if(Pres.AskBuyV_ == 0x00 || Pres.AskBuyV_ == 0xff)    // =0x00,0xff表示不设置报警值.
        {
            return 0;
        }

        tmp = (long)Pres.AskBuyV_;
        tmp *= 10;   //单位调整。
    }
    else   //
    {
        if(Pres.AskBuyRMB_ == 0x00 || Pres.AskBuyRMB_ == 0xff)    // =0x00,0xff表示不设置报警值.
        {
            return 0;
        }
              
        tmp = (long)Pres.AskBuyRMB_;
        tmp *= 1000;   //单位调整。
    }
    
    if(Pres.RemainX > tmp)
    {   //
        return 0;
    }
    else
    {
        return 1;
    }   
}

/****************************
Function:    arriveOverdraft  
Description: 
Input:                       
Return:      
Others:     
********************************/
char arriveOverdraft(void)
{
    long tmp;

    if(Pres.RunningMode == VOLUME_MODE)
    {   //计量模式
        if(Pres.OverdraftV_ == 0xff)    // =0xff表示可以无限透支.
        {
            return 0;
        }

        tmp = (long)((long)Pres.OverdraftV_ * 10);
        tmp += Pres.RemainX;

    }
    else 
    {   //金额模式
        if(Pres.OverdraftRMB_ == 0xff)    // =0xff表示可以无限透支.
        {
            return 0;
        }

        tmp = (long)((long)Pres.OverdraftRMB_ * 1000);
        tmp += Pres.RemainX;
    }
       
    if(tmp > 0)    //还有允许透支
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

/****************************
Function:  updateAskBuyOverdraftFlg   
Description: 
Input:                       
Return:      
Others:  
********************************/
void refreshAskBuyOverdraftFlg(void)
{
    if(arriveAskBuy())
    {
        Pres.FalseStatus |= ASK_BUY_F;
    }
    else
    {
        Pres.FalseStatus &= ~ASK_BUY_F;
    }

    if(arriveOverdraft())
    {
        Pres.FalseStatus |= REMAIN_RUN_OUT_OF_F;
    }
    else
    {
        Pres.FalseStatus &= ~REMAIN_RUN_OUT_OF_F;
    }
}

/****************************
Function:     DirectWriteFlashPresData 
Description: 初始化flash a,flash b所有数据为0。
Input:                            
Return:      
Others:     
********************************/
void DirectWriteFlashPresData(void)
{   
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
    
    Pres.CheckSum = CalCrc((char*)&Pres.TotalV,PRES_INFO_LEN - 2);    

    ClrFlashSeg(FLASH_A);
    WriteFlash((char*)&Pres.TotalV,(char*)FLASH_A,PRES_INFO_LEN); 
       
    if(! ValidateFlashData(FLASH_A))
	{
		Pres.FalseStatus |= FLASH_DATA_ERR_F;		
	}
	else
    {   //在FLASH_A正确的情况下，可以保存数据到FLASH_B.
        ClrFlashSeg(FLASH_B);
        WriteFlash((char*)&Pres.TotalV,(char*)FLASH_B,PRES_INFO_LEN);
		
		if(! ValidateFlashData(FLASH_B))
		{
			Pres.FalseStatus |= FLASH_DATA_ERR_F;			
		}
		else
		{   //在FLASH_A,FLASH_B都正确的情况下，FLASH_D也进行初始化			
			Pres.VolDataCrc = CalCrc((char*)&Pres.TotalV,PRES_VOL_DATA_LEN - 2);
			if(*(unsigned long*)FLASH_D == 0xffffffff)  //0xffffffff表示本数据块已经进行了清0处理
			{
				WriteFlash((char*)&Pres.TotalV,(char*)FLASH_D,PRES_VOL_DATA_LEN); 
			}
			else
			{
				ClrFlashSeg(FLASH_D);
				WriteFlash((char*)&Pres.TotalV,(char*)FLASH_D,PRES_VOL_DATA_LEN); 
			}
		}
    }
}

/****************************
Function:     
Description:   
Input:                       
Return:      
Others:     
********************************/
void UpdateFlashPresData(void)
{
    //低压情况下，不保存数据。
    if(Pres.FalseStatus & POWER_LOW_2ND_F)
    {
        return;
    }
    
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
    
	Pres.NewImp = 0;     //保存前复位新增流量标识，用于表示当前的流量数据已经保存
	
    Pres.CheckSum = CalCrc((char*)&Pres.TotalV,PRES_INFO_LEN - 2);
    
    if(ValidateFlashData(FLASH_A))
    {   //在FLASH_A正确的情况下，可以保存数据到FLASH_B.
        ClrFlashSeg(FLASH_B);
        WriteFlash((char*)&Pres.TotalV,(char*)FLASH_B,PRES_INFO_LEN);
        //数据的备份。
        if(ValidateFlashData(FLASH_B))
        {
            ClrFlashSeg(FLASH_A);
            WriteFlash((char*)&Pres.TotalV,(char*)FLASH_A,PRES_INFO_LEN); 
			
			//数据成功保存，清FLASH_D
			if(*(unsigned long*)FLASH_D != 0xffffffff)   
			{
				ClrFlashSeg(FLASH_D);				
			}
        }
    }
    else if(ValidateFlashData(FLASH_B))
    {   //在FLASH_B正确的情况下，可以保存数据到FLASH_A.
        ClrFlashSeg(FLASH_A);
        WriteFlash((char*)&Pres.TotalV,(char*)FLASH_A,PRES_INFO_LEN); 
        //数据的备份。
        if(ValidateFlashData(FLASH_A))
        {
            ClrFlashSeg(FLASH_B);
            WriteFlash((char*)&Pres.TotalV,(char*)FLASH_B,PRES_INFO_LEN);
			
			//数据成功保存，清FLASH_D
			if(*(unsigned long*)FLASH_D != 0xffffffff)   
			{
				ClrFlashSeg(FLASH_D);				
			}
        }
    }
    else
    {
        Pres.FalseStatus |= FLASH_DATA_ERR_F;
    }
}

/****************************
Function:     
Description:   
Input:                       
Return:      
Others:     
********************************/
void SavePresVolData(void)
{
    //低压情况下，不保存数据。
    if(Pres.FalseStatus & POWER_LOW_2ND_F)
    {
        return;
    }
    
	__asm("CPSID I");    //用于关闭全局中断，屏蔽所有可屏蔽中断。
    
	//Pres.NewImp = 0;     //仅在UpdateFlashPresData方法中清0，
	
    Pres.VolDataCrc = CalCrc((char*)&Pres.TotalV,PRES_VOL_DATA_LEN - 2);

	if(*(unsigned long*)FLASH_D == 0xffffffff)  //0xffffffff表示本数据块已经进行了清0处理
	{
		WriteFlash((char*)&Pres.TotalV,(char*)FLASH_D,PRES_VOL_DATA_LEN); 
	}
	else
	{
		ClrFlashSeg(FLASH_D);
        WriteFlash((char*)&Pres.TotalV,(char*)FLASH_D,PRES_VOL_DATA_LEN); 
	}
}

/****************************
Function:    JudgePresMotorStatus  
Description: 判断当前马达状态，存在以下1种情况则马达状态为关。  
Input:                       
Return:      返回0，表示状态应该为关，返回1，应为开。
Others:     
********************************/
char JudgePresMotorStatus(void)
{
    if(Pres.FalseStatus & REMAIN_RUN_OUT_OF_F)            //表内的剩余量（金额）用完。
    {   
        return 0;
    }
    
    //if(Pres.OptionalFunc & CHOOSE_ASK_BUY_CLOSE           //选择提示值关阀
    //&& (Pres.FalseStatus & ASK_BUY_F) != 0                //到达提示值
    //&& (Pres.SystemStatus & MANAGE_ASK_BUY_F) == 0)       //未进行管理
    //{   
    //    return 0;  
    //}

    //if(Pres.OptionalFunc & POWER_LOW_1ST_CLOSE            //选择1级低压关阀功能.
    //&& (Pres.FalseStatus & POWER_LOW_1ST_F) != 0
    //&& (Pres.SystemStatus & MANAGE_POWER_LOW_1ST_F) == 0)
    //{   
    //    return 0;  
    //}
    
    if(Pres.OptionalFunc & POWER_LOW_2ND_CLOSE 
    && Pres.FalseStatus & POWER_LOW_2ND_F)
    {
        return 0;
    }
    
    //if(Pres.OptionalFunc & SNSR_BREAK_CLOSE 
    //&& (Pres.FalseStatus & SNSR1_BREAK_F || Pres.FalseStatus & SNSR2_BREAK_F))
    //{
    //    return 0;
    //}
    
    if(Pres.OptionalFunc & SNSR_BREAK_CLOSE && Pres.FalseStatus & SNSR_BREAK_F)
    {
        return 0;
    }

    if(Pres.OptionalFunc & MAGNET_ATTACK_CLOSE 
    && Pres.FalseStatus & MAGNET_ATTACK_F)  
    {
        return 0;   
    }   

    if(Pres.FalseStatus & PROTECT_CLOSE_F    
    || Pres.FalseStatus & MANAGE_CLOSE_F
    || Pres.FalseStatus & FLASH_DATA_ERR_F
    || Pres.FalseStatus & CAP_LEAK_SIGN_F
    || Pres.FalseStatus & VALVE_LEAK_F)
    {
        return 0;    
    }
    
    return 1;
}

/****************************
Function:  ManagePresFalseStatus   
Description: 管理当前的故障信息,分1级管理和2级管理.
             1级管理为管理员管理,类似刷管理卡.
Input:                       
Return:      
Others:  
********************************/
void ManagePresFalseStatus(char level)
{   //   
    refreshAskBuyOverdraftFlg();   //刷新ASK_BUY_F,REMAIN_RUN_OUT_OF_F
    
	//if(Pres.FalseStatus & MAGNET_ATTACK_F)
	//{   //
	//	if(((VOLUME_SNSR_1_PxIN & VOLUME_SNSR_1_P) != 0)
	//	|| ((VOLUME_SNSR_2_PxIN & VOLUME_SNSR_2_P) != 0))
	//	{   //不同时吸合
	//		Pres.FalseStatus &= ~MAGNET_ATTACK_F;
	//	}
	//}
    
    //Pres.FalseStatus &= ~PROTECT_CLOSE_F ;   //PROTECT_CLOSE_F标识在接口外管理. 
    //Pres.FalseStatus &= ~(VALVE_LEAK_F + CAP_LEAK_SIGN_F);	
	Pres.FalseStatus &= ~VALVE_LEAK_F;	

	#if LEAK_SIGNAL_P
	if(LEAK_SIGNAL_PxIN & LEAK_SIGNAL_P)
    {   
        Pres.FalseStatus &= ~CAP_LEAK_SIGN_F;    //在报警器电平恢复的情况下才允许清故障。
    }
	#else
	Pres.FalseStatus &= ~CAP_LEAK_SIGN_F;	     //蓝牙报警器直接清故障
    #endif
	
	if(Pres.FalseStatus & DET_CHECKIN_ERR_F)    //存在打卡超时故障，按键可以清此故障。（因为报警器可能不存在）
	{
		Pres.FalseStatus |= DET_OFFLINE_F;      //设置为下线状态
		Pres.FalseStatus &= ~DET_CHECKIN_ERR_F;
	}
	
    if(level == 0x01)
    {   //管理等级为1,表示刷管理卡,或则管理指令.
        Pres.FalseStatus &= ~(//BLE_MODULE_ERR_F           //一级管理也可清蓝牙模组故障！  (前期可能考虑BLE模组可开启，可关闭，所以可清，现在调整为蓝牙故障，一级管理不可清）
							  SNSR_BREAK_F 
                            + MAGNET_ATTACK_F            //一级管理,无论当前是否同时吸合,都能清故障.
                            + POWER_LOW_1ST_F
                            + POWER_LOW_2ND_F            //管理卡清二级低压！！
                            + MANAGE_CLOSE_F);
        
        if(Pres.FalseStatus & FLASH_DATA_ERR_F)
        {
            Pres.FalseStatus &= ~FLASH_DATA_ERR_F;
			Pres.FlashCrc = CalCrc((char*)0x0000,FLASH_CRC_LEN); 
            DirectWriteFlashPresData();
        }
    } 
    
    //故障管理不能导致阀门开启,故障管理如果导致阀门开启,则管理后自动设置保护关阀标识.   
    if((Pres.SystemStatus & MOTOR_STATE_OPEN_F) == 0)
    {   //当前阀门状态为关.
        if(JudgePresMotorStatus())
        {   //清掉电标志后会导致阀门开启,需要设置保护关阀标志,预防阀门被主动开启,同时也防止阀门被不停开关.
            Pres.FalseStatus |= PROTECT_CLOSE_F;   
        }
    }
}


/****************************
Function:     
Description: 初始化当前的数据
Input:       刷初始化卡，或转移卡转移后调用。                     
Return:      
Others:     
********************************/
void InitPresInfo(void)
{  
    Pres.TotalV = 0; 
    Pres.RemainX = 0;
    Pres.SmallImpCnt = 0;  
    
    Pres.StepTotalV = 0;
    Pres.PrevStepTotalV = 0;
	Pres.StepStart.year = 0;
	Pres.StepStart.month = 0;     //测试情况下，年月可能被改.

    Pres.CardId = 0;

    Pres.PurchaseX_ = 0;
    Pres.PurchaseTime = 0;        
    Pres.DownlinkTime = 0; 
	
	Pres.MonthlyV[0] = 0;
	Pres.MonthlyV[1] = 0;
	Pres.MonthlyV[2] = 0;
	Pres.MonthlyV[3] = 0;
	Pres.MonthlyV[4] = 0;
	Pres.MonthlyV[5] = 0;
	Pres.MonthlyV[6] = 0;
	
	Pres.DetPara.LinkInterval = 6;
	Pres.DetPara.UnlinkTrigger = 24;
	//Pres.DetLinkElapsed = 0;
	Pres.UmuTelegramSeq = 0;

    Pres.PrevClientId = Pres.ClientId;   //ClientId改变前,记录当前的数据.
    Pres.ClientId = 0;                   //PrevClientId和ClientId不一致,后台会通过PrevClientId清理库中的tb_nb5meterdata数据.   
    Pres.RunningMode = VOLUME_MODE;      //裸表默认为计量模式。

    Pres.FalseStatus = DET_OFFLINE_F;    //默认报警器离线状态
    //Pres.SystemStatus &= ~(USER_USED_F + DISABLED_KEY_UPLINK_F);
	Pres.SystemStatus &= ~USER_USED_F;
    
    refreshAskBuyOverdraftFlg();   //剩余,运行模式发送变化,需要刷新ASK_BUY_F和REMAIN_RUN_OUT_OF_F.
	
	ClearDetPass();    //
}

/****************************
Function:  LoadBleUpInfo   
Description: 把Pres的数据装载到BleUpInfo中,便于BLE上行数据或者写入到RawData.
Input:                       
Return:      
Others:  
********************************/
void LoadBleUpInfo(char bleSeg)   //136上报需要携带HC32L136标志，后台区分解码ADC值.
{
    unsigned short comb;
    
    comb = bleSeg;   
    comb = comb << 12;         //往高位移12位.
    comb |= Pres.ClientId;  
     
    BleUp.BleSegClientId = comb; 

    for(char i = 0; i < 16; i++)
    {
        BleUp.Data[i] = 0;  //初始化BleUp.Data[],确保所有预留值都默认为0.
    }

    switch(bleSeg)
    {
    case ADV_SEG:  
		{
        Temp.L[0] = Pres.TotalV;
        Temp.B[3] = Pres.Rssi;
        Copy(&Temp.B[0], (char*)&BleUp.Data[0], 4);                    //unsigned long RssiTotalV;    
        Temp.L[0] = Pres.RemainX & 0x0FFFFFFF;        
        #if ENABLE_SMALL_IMP_CNT_VIEW          //如果液晶显示百分位小数，则需要把SmallImpCnt带回后台，确保液晶展示和后台数据一致。
        Temp.B[7] = Pres.SmallImpCnt << 4;     //往高位移4位(0.5byte).
        Temp.B[3] |= Temp.B[7];        
        #endif
        Copy(&Temp.B[0], (char*)&BleUp.Data[4], 4);                   //long SmallImpRemainX;  SmallImp -0.5b; RemainX -3.5b 
		Temp.S[0] = Pres.FalseStatus; 
		Temp.S[0] &= 0xFFF0;  
        if(Pres.RunningMode == MONTH_STEP_MODE)
        {
            Temp.S[0] |= BIT2;   //月阶梯对应BIT2.
        }
        else if(Pres.RunningMode == YEAR_STEP_MODE)
        {
            Temp.S[0] |= BIT1;   //年阶梯对应BIT1
        }
        
        if((Pres.SystemStatus & MOTOR_STATE_OPEN_F) == 0)
        {
            Temp.S[0] |= BIT0;   //阀门关闭的情况下,置位BIT0.   
        }
        Copy(&Temp.B[0], (char*)&BleUp.Data[8], 2);                 //unsigned short FalseStatusRunningModeCloseBit; 
        Copy((char*)&Pres.MeterId, (char*)&BleUp.Data[10], 6);     //char MeterId[6]; 
        
        if(Pres.MeterId <= 0x3FFFFFFFF)
        {
            Temp.S[0] = Pres.Voltage_;  
            Temp.S[0] = Temp.S[0] << 2;     //往高位移2位
			
            Temp.S[0] |= BITF;              //置位最高bit，表示ADV_NEW_SEG
			Temp.S[0] |= BITE;              //置位次高bit，表示对应HC32L136芯片，HC32L136芯片中的ADC测电压处理，有别于430芯片，Voltage_中为实际电压值（x100）

			//在BLEM_CAT1_415协议中，BITD，BITC对应的是Pres.ModuleModel，返回的是模组型号
			//对于HC32L136程序，统一对应FalseStatus中的低位
			//if(Pres.FalseStatus & DET_CHECKIN_ERR_F)
			//{
			//	Temp.S[0] |= BITD;          
			//}
			//
			//if(Pres.FalseStatus & BLE_MODULE_ERR_F)
			//{
			//	Temp.S[0] |= BITC;          
			//}
			
			//BITD，BITC组合：   
			//0b00表示未启用，有一次有效上报后，才启用
			//0b01表示正常，
			//0b10表示离线，离线
			//0b11 表示异常 
			if(Pres.FalseStatus & BLE_MODULE_ERR_F)
			{
				Temp.S[0] |= BITD + BITC;          
			}
			else if(Pres.FalseStatus & DET_CHECKIN_ERR_F)
			{
				Temp.S[0] |= BITD; 
			}
			else if((Pres.FalseStatus & DET_OFFLINE_F) == 0)
			{
				Temp.S[0] |= BITC; 
			}

			//
            BleUp.Data[14] |= Temp.B[0];        
            BleUp.Data[15] = Temp.B[1];   
        }        
        break;
		}
    case BASE_INFO_SEG:
		{
		Copy((char*)&Pres.ReqInterval, (char*)&BleUp.Data[0], 2);   //unsigned short ReqInterval;  
        Copy((char*)&Pres.PrevClientId, (char*)&BleUp.Data[2], 2);  //unsigned short PrevClientId;   
        BleUp.Data[4] = SOFT_VERSION;                               //char SoftVersion; 
        BleUp.Data[5] = Pres.UpExplain;                             //char UpExplain;      
        //BleUp.Data[6] = Pres.Module;                              //char Module;
		BleUp.Data[6] = DFT_MODULE;                                 //直接匹配原始数据
        Copy((char*)&Pres.CardId, (char*)&BleUp.Data[7], 3);        //unsigned long CardId;     低位三字节上报        
        Copy((char*)&Pres.MeterId, (char*)&BleUp.Data[10], 6);      //char MeterId[6]; 
        break;
		}
    case STEP_PARA_SEG:
		{
        Copy((char*)&Pres.DownlinkTime, (char*)&BleUp.Data[0], 2);   //unsigned short DownlinkTime;  
        Copy((char*)&Pres.Step1V_, (char*)&BleUp.Data[2], 2);        //unsigned short Step1V_;  
        Copy((char*)&Pres.Step2V_, (char*)&BleUp.Data[4], 2);        //unsigned short Step2V_;  
        Copy((char*)&Pres.Price1Imp, (char*)&BleUp.Data[6], 2);      //unsigned short Price1Imp;  
        Copy((char*)&Pres.Price2Imp, (char*)&BleUp.Data[8], 2);      //unsigned short Price2Imp;  
        Copy((char*)&Pres.Price3Imp, (char*)&BleUp.Data[10], 2);     //unsigned short Price3Imp;  
        BleUp.Data[12] = Pres.UpExplain;                               //char UpExplain;		
        break;
		}
    case ALARM_PARA_SEG:
		{
        Temp.L[0] = Pres.TotalV;                                    
        Temp.B[3] = Pres.UpExplain;
        Copy(&Temp.B[0], (char*)&BleUp.Data[0], 4);                   //unsigned long UpExplainTotalV;  
        Temp.L[0] = Pres.RemainX & 0x0FFFFFFF;        
        #if ENABLE_SMALL_IMP_CNT_VIEW          //如果液晶显示百分位小数，则需要把SmallImpCnt带回后台，确保液晶展示和后台数据一致。
        Temp.B[7] = Pres.SmallImpCnt << 4;     //往高位移4位(0.5byte).
        Temp.B[3] |= Temp.B[7];        
        #endif
        Copy(&Temp.B[0], (char*)&BleUp.Data[4], 4);                   //long SmallImpRemainX;  SmallImp -0.5b; RemainX -3.5b
        Copy((char*)&Pres.DownlinkTime, (char*)&BleUp.Data[8], 2);   //unsigned short DownlinkTime;   
		Temp.S[0] = Pres.FalseStatus;
		Temp.S[0] &= 0xFFF0;      
        if(Pres.RunningMode == MONTH_STEP_MODE)
        {
            Temp.S[0] |= BIT2;   //月阶梯对应BIT2.
        }
        else if(Pres.RunningMode == YEAR_STEP_MODE)
        {
            Temp.S[0] |= BIT1;   //年阶梯对应BIT1
        }
        
        if((Pres.SystemStatus & MOTOR_STATE_OPEN_F) == 0)
        {
            Temp.S[0] |= BIT0;   //阀门关闭的情况下,置位BIT0.   
        }
        Copy(&Temp.B[0], (char*)&BleUp.Data[10], 2);                 //unsigned short FalseStatusRunningModeCloseBit; 
        BleUp.Data[12] = Pres.AskBuyV_;                                //char AskBuyV_;  
        BleUp.Data[13] = Pres.AskBuyRMB_;                              //char AskBuyRMB_; 
        BleUp.Data[14] = Pres.OverdraftV_;                             //char OverdraftV_;
        BleUp.Data[15] = Pres.OverdraftRMB_;                           //char OverdraftRMB_;
        break;   
		}
    case CAL_DATA_SEG:
		{
        Copy((char*)&Pres.DownlinkTime, (char*)&BleUp.Data[0], 2);   //unsigned short DownlinkTime; 
        Copy((char*)&Pres.Cal.year, (char*)&BleUp.Data[2], 6);       //Calendar Cal;  
		Copy((char*)&Pres.StepTotalV, (char*)&BleUp.Data[8], 4);     //unsigned long StepTotalV;   
		Copy((char*)&Pres.PrevStepTotalV, (char*)&BleUp.Data[12], 4);//unsigned long PrevStepTotalV; 
		//StepStart 由2byte组成，由于要兼容以往的协议，这两个字节需要分开下发，分别为 Hbyte和Lbyte,具体如下：
		//StepStart.year		                                |     StepStart.day                   |     StepStart.month
		//BITF	BITE	BITD	BITC	BITB	BITA	BIT9	|BIT8	BIT7	BIT6	BIT5	BIT4  |	BIT3	BIT2	BIT1	BIT0
		Temp.S[0] = Pres.StepStart.year;
		Temp.S[0] = Temp.S[0] << 9;           //往高位移9位
		Temp.S[1] = Pres.StepStart.day;
		Temp.S[1] = Temp.S[1] << 4;           //往高位移4位			
		Temp.S[2] = Pres.StepStart.month;			
		Temp.S[0] |= Temp.S[1];
		Temp.S[0] |= Temp.S[2];
		BleUp.Data[11] = Temp.B[0];           
		BleUp.Data[15] = Temp.B[1];
        break;
		}
    case MANAGE_SEG: 
		{
        Temp.L[0] = Pres.TotalV;
        Temp.B[3] = Pres.UpExplain;
        Copy(&Temp.B[0], (char*)&BleUp.Data[0], 4);                   //unsigned long UpExplainTotalV;    
        Temp.L[0] = Pres.RemainX & 0x0FFFFFFF;        
        #if ENABLE_SMALL_IMP_CNT_VIEW          //如果液晶显示百分位小数，则需要把SmallImpCnt带回后台，确保液晶展示和后台数据一致。
        Temp.B[7] = Pres.SmallImpCnt << 4;     //往高位移4位(0.5byte).
        Temp.B[3] |= Temp.B[7];        
        #endif
        Copy(&Temp.B[0], (char*)&BleUp.Data[4], 4);        //long SmallImpRemainX;  SmallImp -0.5b; RemainX -3.5b
        Copy((char*)&Pres.DownlinkTime, (char*)&BleUp.Data[8], 2);   //unsigned short DownlinkTime;     
		Temp.S[0] = Pres.FalseStatus;
		Temp.S[0] &= 0xFFF0;        
        if(Pres.RunningMode == MONTH_STEP_MODE)
        {
            Temp.S[0] |= BIT2;   //月阶梯对应BIT2.
        }
        else if(Pres.RunningMode == YEAR_STEP_MODE)
        {
            Temp.S[0] |= BIT1;   //年阶梯对应BIT1
        }
        
        if((Pres.SystemStatus & MOTOR_STATE_OPEN_F) == 0)
        {
            Temp.S[0] |= BIT0;   //阀门关闭的情况下,置位BIT0.   
        }
        Copy(&Temp.B[0], (char*)&BleUp.Data[10], 2);                 //unsigned short FalseStatusRunningModeCloseBit; 

        Copy((char*)&Pres.Voltage_, (char*)&BleUp.Data[12], 2);      //unsigned short Voltage;   
		BleUp.Data[13] |= BIT7;   //Data[13]最高位为HC32L136标识，置位该标识，后台才按Voltage_解码（否则按430的ADC值解码）
        Copy((char*)&Pres.OptionalFunc, (char*)&BleUp.Data[14], 2);  //unsigned short OptionalFunc; 
        break;
		}
    case PURCHASE_SEG:
		{
        Temp.L[0] = Pres.TotalV;
        Temp.B[3] = Pres.UpExplain;
        Copy(&Temp.B[0], (char*)&BleUp.Data[0], 4);                  //unsigned long UpExplainTotalV; 
        Temp.L[0] = Pres.RemainX & 0x0FFFFFFF;        
        #if ENABLE_SMALL_IMP_CNT_VIEW          //如果液晶显示百分位小数，则需要把SmallImpCnt带回后台，确保液晶展示和后台数据一致。
        Temp.B[7] = Pres.SmallImpCnt << 4;     //往高位移4位(0.5byte).
        Temp.B[3] |= Temp.B[7];        
        #endif
        Copy(&Temp.B[0], (char*)&BleUp.Data[4], 4);        //long SmallImpRemainX;  SmallImp -0.5b; RemainX -3.5b
        Copy((char*)&Pres.DownlinkTime, (char*)&BleUp.Data[8], 2);  //unsigned short DownlinkTime;   
		Temp.S[0] = Pres.FalseStatus;
		Temp.S[0] &= 0xFFF0;       
        if(Pres.RunningMode == MONTH_STEP_MODE)
        {
            Temp.S[0] |= BIT2;   //月阶梯对应BIT2.
        }
        else if(Pres.RunningMode == YEAR_STEP_MODE)
        {
            Temp.S[0] |= BIT1;   //年阶梯对应BIT1
        }
        
        if((Pres.SystemStatus & MOTOR_STATE_OPEN_F) == 0)
        {
            Temp.S[0] |= BIT0;   //阀门关闭的情况下,置位BIT0.   
        }
        Copy(&Temp.B[0], (char*)&BleUp.Data[10], 2);                 //unsigned short FalseStatusRunningModeCloseBit;         
        Copy((char*)&Pres.PurchaseX_, (char*)&BleUp.Data[12], 2);  //unsigned short PurchaseX_;   
        Copy((char*)&Pres.PurchaseTime, (char*)&BleUp.Data[14], 2);//unsigned short PurchaseTime;  
        break;  
		}
    case MONTHLY_STR_SEG:
		{
        Copy((char*)&Pres.Cal.year, (char*)&BleUp.Data[0], 2);       //Calendar Cal;
        Copy((char*)&Pres.MonthlyV[0], (char*)&BleUp.Data[2], 14);   //unsigned short MonthlyV[7];    
        //上报数据要求必须携带Pres.UpExplain，由于字节不够原因，这里不携带，后台默认携带OPERATION_EXECUTED_SUCC
        break;
		}
    case USER_CARD_SEG:  
		{
		Temp.S[0] = Pres.FalseStatus;
		Temp.S[0] &= 0xFFF0;        
        if(Pres.RunningMode == MONTH_STEP_MODE)
        {
            Temp.S[0] |= BIT2;   //月阶梯对应BIT2.
        }
        else if(Pres.RunningMode == YEAR_STEP_MODE)
        {
            Temp.S[0] |= BIT1;   //年阶梯对应BIT1
        }
        
        if((Pres.SystemStatus & MOTOR_STATE_OPEN_F) == 0)
        {
            Temp.S[0] |= BIT0;   //阀门关闭的情况下,置位BIT0.   
        }
        Copy(&Temp.B[0], (char*)&BleUp.Data[0], 2);                 //unsigned short FalseStatusRunningModeCloseBit; 
        Copy((char*)&Pres.PurchaseTime, (char*)&BleUp.Data[2], 2); //unsigned short PurchaseTime;    
        Temp.L[0] = Pres.RemainX & 0x0FFFFFFF;        
        #if ENABLE_SMALL_IMP_CNT_VIEW          //如果液晶显示百分位小数，则需要把SmallImpCnt带回后台，确保液晶展示和后台数据一致。
        Temp.B[7] = Pres.SmallImpCnt << 4;     //往高位移4位(0.5byte).
        Temp.B[3] |= Temp.B[7];        
        #endif
        Copy(&Temp.B[0], (char*)&BleUp.Data[4], 4);                    //long SmallImpRemainX;  SmallImp -0.5b; RemainX -3.5b
        Copy((char*)&Pres.PurchaseX_, (char*)&BleUp.Data[8], 2);      //unsigned short PurchaseX_;  
        Copy((char*)&Pres.TotalV, (char*)&BleUp.Data[10], 3);         //unsigned long TotalV;     低位三字节上报         
        Copy((char*)&Pres.CardId, (char*)&BleUp.Data[13], 3);         //unsigned long CardId;     低位三字节上报           
        break;  
		}
    case IMSI_STR_SEG:
		{
        Copy((char*)&Pres.DownlinkTime, (char*)&BleUp.Data[0], 2);   //unsigned short DownlinkTime;  
        Copy((char*)&Pres.Imsi[0], (char*)&BleUp.Data[2], 6);        //char Imsi[6]; 
        break;
		}
	case SERVER_ENDPOINT_SEG:
		{
        Copy((char*)&Pres.DownlinkTime, (char*)&BleUp.Data[0], 2);   //unsigned short DownlinkTime;  
		Copy((char*)&Pres.Endpoint.ip[0], (char*)&BleUp.Data[2], 6);  
        break;			
		}
    case DET_PARA_SEG:
		{
		BleUp.Data[0] = Pres.DetPara.LinkInterval;
		BleUp.Data[1] = Pres.DetPara.UnlinkTrigger;
		//
        BleUp.Data[7] = Pres.UpExplain;                               //char UpExplain;        
        Copy((char*)&Pres.DownlinkTime, (char*)&BleUp.Data[8], 2);   //unsigned short DownlinkTime; 
        break;
		}
    case DET_PASS_SEG:
		{
        Copy(&Pres.DetPass[0], (char*)&BleUp.Data[0], 16);    //GasaData[]		
		BleUp.Data[14] = Pres.DetPara.UnlinkTrigger;	      //根据协议，最后2字节需要替换表端的参数和数据	
		//Temp.L[0] = Pres.DetLinkElapsed;	                  //DetLinkElapsed转换为小时单位
		//Temp.L[0] /= 3600;	
		//BleUp.Data[15] = (Temp.L[0] > 0xff) ? 0xff : Temp.B[0];	
        //上报数据要求必须携带Pres.UpExplain，由于字节不够原因，这里不携带，后台默认携带OPERATION_EXECUTED_SUCC
        break;
		}
    case ACK_DET_SEG:  //应答是发给报警器的.
		{       
		BleUp.Data[0] = Pres.DetEventTab;
		BleUp.Data[1] = Pres.DetPara.LinkInterval;	 
        break; 
		}     
    default:
        break;
    }

    BleUp.CheckSum = CalCrc((char*)&BleUp.BleSegClientId,(BLE_UP_INFO_LEN - 2));  
    
    //最后进行数据加密
    Temp.L[0] = (unsigned long)TEA_PRIVATE_KEY;
    Temp.L[1] = (unsigned long)TEA_PUBLIC_KEY;  
    tea((unsigned char*)&BleUp.Data[0],(unsigned char*)&Temp.B[10],(unsigned char*)&Temp.B[0],1);  
    Copy(&Temp.B[10],&BleUp.Data[0],8);                     
    tea((unsigned char*)&BleUp.Data[8],(unsigned char*)&Temp.B[10],(unsigned char*)&Temp.B[0],1);  
    Copy(&Temp.B[10],&BleUp.Data[8],8);  
}
                                           
/****************************
Function:     DealwithCtrlBit  
Description:   
Input:                            
Return:      
Others:     
********************************/
void DealwithCtrlBit(void)
{
    if(Pres.CtrlBit & INIT_PRES_INFO)
    {
       InitPresInfo();   
    }
    
    if(Pres.CtrlBit & ADMINISTRATOR_MANAGE)
    {
        ManagePresFalseStatus(1);    
    } 
    
    if(Pres.CtrlBit & MINI_PROGRAM_MANAGE)
    {
        ManagePresFalseStatus(2);    
        Pres.FalseStatus &= ~PROTECT_CLOSE_F ;   //PROTECT_CLOSE_F标识在接口外管理，需要在ManagePresFalseStatus后
    } 
    
    if(Pres.CtrlBit & SET_MANAGE_CLOSE)
    {
        Pres.FalseStatus |= MANAGE_CLOSE_F;  
    } 
    
    if(Pres.CtrlBit & SET_PROTECT_CLOSE)
    {
        Pres.FalseStatus |= PROTECT_CLOSE_F;  
    }
	
	if(Pres.CtrlBit & SET_DISABLED_KEY)
    {
		Pres.FalseStatus |= DISABLED_KEY_F;
		DisabledKeyCnt = 0;  
    }
	
	if(Pres.CtrlBit & SET_POWER_LOW_1ST)     //通过指令设置一级低压
    {
		MainLoopOption |= DO_POWER_LOW_1ST;  
    }
	
	if(Pres.CtrlBit & GET_UMU_RECORD)     //通过指令设置一级低压
    {		
		if(UmuUplinkFlg == 0 && (Pres.SystemStatus & USER_USED_F) == 0)
		{
			UmuUplinkFlg = 1;   //置1，启动数据上报.
			UmuUplinkCnt = 0;
			UmuUplinkOffset = (UmuDownlinkOffset == 0) ? UMU_RECORD_LEN - 1 : UmuDownlinkOffset - 1;
		}
    }
}


/****************************
Function:     ImportBleDownToPres  
Description:  解码BleDown数据,解码的结果在Pres中体现 
Input:                            
Return:      
Others:     
********************************/
void ImportBleDownToPres(void)
{   //
    switch(BleDown.Cmd)
    {
    case MANAGE_CMD:  
		Copy(&BleDown.Para[0], (char*)&Pres.CtrlBit, 2);     
        Copy(&BleDown.Para[2], (char*)&Temp.S[1], 2);     //optionalFunc  
        if(Temp.S[1] & FIXED_EFFECT_BIT)   
        {   
            Pres.OptionalFunc = Temp.S[1];   
        } 
		
		//OptionalFunc中的相关选项调整（比如干簧管坏关阀）可能导致阀门发生变化，这里添加二级管理，确保不会因为指令导致阀门自动开启
		ManagePresFalseStatus(2);  
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;        
        DealwithCtrlBit();                       //如果是初始化，Pres.DownlinkTime也要被初始化
        Pres.UpExplain = (Pres.CtrlBit & INIT_PRES_INFO) ? INIT_PRES_UPLINK : OPERATION_EXECUTED_SUCC;   
        Pres.BleSeg = (Pres.CtrlBit & INIT_PRES_INFO) ? BASE_INFO_SEG : MANAGE_SEG;   //如果是初始指令，需要返回基础信息段，便于后台清理旧库。        
        break;
    case UPDATE_METERID_CMD:         
        if(BleDown.Para[6] == 0x00)  //Para[6] 为 0，为更新表号标识.  
        {   //
            Temp.LL[0] = 0;       
            if(Pres.ClientId == 0
            && !IsEqualArray(&BleDown.Para[0], &Temp.B[0], 6))    
            {   
                Copy(&BleDown.Para[0], (char*)&Pres.MeterId, 6); 
            }
        }       
        else if(BleDown.Para[6] == 0xE1)  //Para[6] 为 0xE1，为更新表内累计标识. 
        {
            Copy(&BleDown.Para[0], (char*)&Pres.TotalV, 4);
        }
      
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;   
        Pres.BleSeg = (BleDown.Para[6] == 0x00) ? BASE_INFO_SEG : MANAGE_SEG;   //及时返回更新内容
        break;          
    case UPDATE_CLIENTID_CMD:
        Copy(&BleDown.Para[0], (char*)&Temp.S[0], 2);      
        if(Temp.S[0] <= 0x0fff && Pres.ClientId == 0)
        {
            Pres.PrevClientId = 0;       
            Pres.ClientId = Temp.S[0];   //转库 
        }
 
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;   
        //Pres.BleSeg = BASE_INFO_SEG;
        Pres.BleSeg = ADV_SEG;   //转库操作,转到新库,只有上报ADV_SEG才能被新库接纳.
        break;
    case UPDATE_STEPV_CMD:
        Copy(&BleDown.Para[0], (char*)&Temp.S[0], 2);
        Copy(&BleDown.Para[2], (char*)&Temp.S[1], 2);
        if(Temp.S[0] != 0 && Temp.S[1] != 0)  //输入参数step1V_,step2V_其中一项为0即为读指令
        {   //
            Pres.Step1V_ = Temp.S[0];
            Pres.Step2V_ = Temp.S[1];
        }
        
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;   
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;
        Pres.BleSeg = STEP_PARA_SEG;
        break;
    case UPDATE_PRICE_CMD:
        Copy(&BleDown.Para[0], (char*)&Temp.S[0], 2);
        Copy(&BleDown.Para[2], (char*)&Temp.S[1], 2);
        Copy(&BleDown.Para[4], (char*)&Temp.S[2], 2); 
        if(Temp.S[0] != 0 && Temp.S[1] != 0 && Temp.S[2] != 0)  //输入参数price1Imp,price2Imp,price3Imp其中一项为0即为读指令
        {   //
            Pres.Price1Imp = Temp.S[0];
            Pres.Price2Imp = Temp.S[1];
            Pres.Price3Imp = Temp.S[2];
        }
        
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;
        Pres.BleSeg = STEP_PARA_SEG;
        break;
    case UPDATE_ALARM_CMD:       
        if(BleDown.Para[0] != 0 && BleDown.Para[1] != 0)  //输入参数askBuyV_ ,askBuyRMB_其中一项为0即为读指令。
        {   //
            Pres.AskBuyV_ = BleDown.Para[0];
            Pres.AskBuyRMB_ = BleDown.Para[1];
            Pres.OverdraftV_ = BleDown.Para[2];
            Pres.OverdraftRMB_ = BleDown.Para[3];
        }
        
        ManagePresFalseStatus(2);   //需要更新提示,透支标识.
        
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;
        Pres.BleSeg = ALARM_PARA_SEG;
        break;
    case UPDATE_CAL_CMD:
		if(BleDown.Para[1] != 0)  //月为0表示只读.
		{					
			Copy(&BleDown.Para[0], (char*)&Pres.Cal.year, 6);     
		}

        //更新时间指令改为只读，时间的设置都通过从模组获取。
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;
        Pres.BleSeg = CAL_DATA_SEG;            
        break;         
    case PURCHASE_CMD:
        if((BleDown.Para[4] != VOLUME_MODE) 
        && (BleDown.Para[4] != MONTH_STEP_MODE) 
        && (BleDown.Para[4] != YEAR_STEP_MODE))       //运行模式错误
        {   //参数错误,上位机实际情况不会范此错误,仅可能是通讯错误,不进行返回.           
            Pres.UpExplain = DOWNINFO_INVALID_DGRAM;  //4
            Pres.BleSeg = PURCHASE_SEG;                     
            break;
        }
        
        Copy(&BleDown.Para[0], (char*)&Temp.S[0], 2);     //purchaseX_  
        Copy(&BleDown.Para[2], (char*)&Temp.S[1], 2);     //purchaseTime
        
        if(BleDown.Para[5] != 0)  //returnBit
        {   //退值
            if(Temp.S[0] != Pres.PurchaseX_ || Temp.S[1] != Pres.PurchaseTime || BleDown.Para[4] != Pres.RunningMode)   //仅允许退最近次的交易
            {   //
                Pres.UpExplain = DOWNINFO_PARA_MISMATCHING;
                Pres.BleSeg = PURCHASE_SEG;
                break;
            }
            
            long purchaseX;          
            purchaseX = (Pres.RunningMode == VOLUME_MODE) ? Pres.PurchaseX_ : Pres.PurchaseX_ * 1000;           
            Pres.RemainX -= purchaseX;
            Pres.PurchaseX_ = 0;    //退量成功后，最近次购入值为0.
        }
        else
        {   //充值
            if(Temp.S[0] == 0 && Temp.S[1] == 0)
            {   //查询充值记录指令
                Pres.UpExplain = OPERATION_EXECUTED_SUCC;
                Pres.BleSeg = PURCHASE_SEG;
                break;
            }

            if(Temp.S[1] <= Pres.PurchaseTime)
            {   //购入次数错误.
                Pres.UpExplain = DOWNINFO_PARA_MISMATCHING;
                Pres.BleSeg = PURCHASE_SEG;
                break;
            }
            
            if(Pres.RunningMode == VOLUME_MODE && BleDown.Para[4] != VOLUME_MODE)
            {   //计量模式转阶梯模式.
                //把当前的剩余量转换到剩余金额。
                //剩余金额 = 剩余量 * 单价1；
                //为了避免数据剩余金额过大溢出，和剩余金额过大液晶会显示不全的问题
                //对剩余量和单价1都规定范围，要求：剩余量 < 10000立方；单价1 < 100元（不能等于哦，等于会异常）
                if(Pres.RemainX >= (long)100000 || Pres.Price1Imp >= 10000)   
                {                        //默认长度为16bit，如果相乘的结果会溢出的话，应该先规定长度。
                    Pres.UpExplain = DOWNINFO_MODE_EX_EXCEPTION;  
                    Pres.BleSeg = PURCHASE_SEG;
                    break;  
                }

				Pres.RemainX *= (long)Pres.Price1Imp;
				Pres.RunningMode = BleDown.Para[4];

				Pres.PrevStepTotalV = Pres.StepTotalV;    //阶梯结算
				Pres.StepTotalV = 0;  
				Copy(&Pres.Cal.year, &Pres.StepStart.year, 3);  
            }
            else if(Pres.RunningMode != VOLUME_MODE && BleDown.Para[4] == VOLUME_MODE)
            {   //阶梯模式转计量模式.
                //把当前的剩余金额转换到剩余量。
                //剩余量 = 剩余金额 / 单价1；(单价1为表内的价格，而非卡内的）
                //转换过程中，不足0.1立方对应的金额数会被丢弃。
                if(Pres.Price1Imp == 0)
                {
                    Pres.UpExplain = DOWNINFO_MODE_EX_EXCEPTION;   
                    Pres.BleSeg = PURCHASE_SEG;
                    break;  
                }

				Pres.RemainX /= (long)Pres.Price1Imp;
				Pres.RunningMode = BleDown.Para[4];  

				Pres.PrevStepTotalV = Pres.StepTotalV;    //阶梯结算
				Pres.StepTotalV = 0;  
				Copy(&Pres.Cal.year, &Pres.StepStart.year, 3);  
            }
            else if(Pres.RunningMode != VOLUME_MODE && Pres.RunningMode != BleDown.Para[4])
			{   //阶梯模式互转
				Pres.RunningMode = BleDown.Para[4];

				Pres.PrevStepTotalV = Pres.StepTotalV;   //阶梯结算
				Pres.StepTotalV = 0;  
				Copy(&Pres.Cal.year, &Pres.StepStart.year, 3); 
			}
			//else
			//{   //模式不变
			//	//
			//}

            Pres.PurchaseTime = Temp.S[1];
            Pres.PurchaseX_ = Temp.S[0];
            long purchaseX;          
            purchaseX = (Pres.RunningMode == VOLUME_MODE) ? Pres.PurchaseX_ : Pres.PurchaseX_ * 1000;                      
            Pres.RemainX += purchaseX;
        }
        
        ManagePresFalseStatus(2);  ////需要更新提示,透支标识.
        
        Pres.PrevClientId = Pres.ClientId;      //执行充值指令表示转库已经完成,后台已经清理了旧库        
        Pres.SystemStatus |= USER_USED_F;  
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;                                                         
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;
        Pres.BleSeg = PURCHASE_SEG;
        break;   
    case UPDATE_INTERVAL_CMD:
        Copy(&BleDown.Para[0], (char*)&Temp.S[0], 2);      
        if(Temp.S[0] != 0)
        { 
            Pres.ReqInterval = Temp.S[0];  
        }
 
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;   
        Pres.BleSeg = BASE_INFO_SEG;
        break;
    case READ_MONTHLY_CMD:
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;   
        Pres.BleSeg = MONTHLY_STR_SEG;
        break;
    case READ_IMSI_CMD:
        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.BleSeg = IMSI_STR_SEG;
        break; 
	case SERVER_ENDPOINT_CMD:
        if(BleDown.Para[0] != 0 || BleDown.Para[1] != 0 || BleDown.Para[2] != 0 || BleDown.Para[3] != 0)  
        {   //
            Copy(&BleDown.Para[0], (char*)&Pres.Endpoint.ip[0], 6);
        }

        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.BleSeg = SERVER_ENDPOINT_SEG;		
        break; 			
    case DET_PARA_CMD:		
		if(BleDown.Para[0] != 0 && BleDown.Para[1] != 0) 
        {   //
			Pres.DetPara.LinkInterval = BleDown.Para[0];
		    Pres.DetPara.UnlinkTrigger = BleDown.Para[1];
        }

        Pres.DownlinkTime = (BleDown.DownlinkTime == 0xffff) ? 0 : BleDown.DownlinkTime;    
        Pres.UpExplain = OPERATION_EXECUTED_SUCC;   
        Pres.BleSeg = DET_PARA_SEG;
        break;
    default:
        {
        Pres.BleSeg = MANAGE_SEG;
        Pres.UpExplain = DOWNINFO_INVALID_DGRAM;  //5
        break;
        }
    }
}

/****************************
Function:     DecodeBleDownToPres  
Description:  解码BleDown数据,解码的结果在Pres中体现 
Input:                            
Return:      
Others:     
********************************/
void DecodeBleDownToPres(void)
{   // 
    if(Pres.FalseStatus & POWER_LOW_2ND_F)
    {
        Pres.UpExplain = POWER_LOW_2ND_UPLINK;     //二级低压上报,拒绝小程序重复连接.
        Pres.BleSeg = MANAGE_SEG;                  //二级低压下,指令不被操作,数据不被存储.
    }
    else
    {   //
        if(BleDown.ClientId == 0xffff)
        {   //公司号为0xffff，认为是微信下发的指令，上报专用应答！
            Pres.UpExplain = WXMINI_LINK_UPLINK;   //  WXMINI_LINK_UPLINK  ->      后台视情况自动生成管理指令,该指令起按键作用,可清除保护关阀标识. 
            Pres.BleSeg = ADV_SEG;          //微信下发的指令，手机不能确定是安卓还是ios，必须上报ADV_SEG                       
        }
        else
        {   //数据解密.
            Temp.L[0] = (unsigned long)TEA_PRIVATE_KEY;
            Temp.L[1] = (unsigned long)TEA_PUBLIC_KEY;  
            tea((unsigned char*)&BleDown.MeterId[0],(unsigned char*)&Temp.B[10],(unsigned char*)&Temp.B[0],0);    
            Copy(&Temp.B[10],&BleDown.MeterId[0],8);                     
            tea((unsigned char*)&BleDown.Para[2],(unsigned char*)&Temp.B[10],(unsigned char*)&Temp.B[0],0);  
            Copy(&Temp.B[10],&BleDown.Para[2],8); 
            
            //解密后判断crc.
            Temp.S[0] = CalCrc((char*)&BleDown.ClientId, BLE_DOWN_INFO_LEN - 2); 
            if(BleDown.CheckSum != Temp.S[0])
            {   //
                Pres.UpExplain = DOWNINFO_INVALID_DGRAM;  //1    
                Pres.BleSeg = MANAGE_SEG;                           //管理指令段也可能上报给报警器.
            }
            else
            {   //
                if(BleDown.ClientId == 0xfffe)
                {   //
                    Copy(&BleDown.MeterId[0], &Pres.DetPass[0], 16);                //保存透传数据.		
					//Copy((char*)(&BleDown.MeterId[0] + 6), &Pres.DetLinkEvent, 1);   
                    //Copy((char*)(&BleDown.MeterId[0] + 7), &Pres.DetEventTab, 1);     
                    Pres.UpExplain = OPERATION_EXECUTED_SUCC;   
                    Pres.BleSeg = ACK_DET_SEG;                                      //应答报警器段是上报给报警器的.
                }
                else
                {   //
                    if(!IsEqualArray(&BleDown.MeterId[0], (char*)&Pres.MeterId, 6))    
                    {
                        Pres.UpExplain = DOWNINFO_INVALID_DGRAM;  //2 
                        Pres.BleSeg = MANAGE_SEG;
                    }
                    else
                    {   //                                        
                        if(BleDown.ClientId != Pres.ClientId)    
                        {   //
                            Pres.UpExplain = DOWNINFO_PARA_MISMATCHING;  
                            Pres.BleSeg = MANAGE_SEG;
                        }
                        else
                        {   //
                            if(Pres.ClientId != 0 && BleDown.DownlinkTime < Pres.DownlinkTime)
                            {
                                Pres.UpExplain = DOWNINFO_PARA_MISMATCHING;
                                Pres.BleSeg = MANAGE_SEG;
                            }
                            else
                            {   //
                                ImportBleDownToPres();
                            }
                        }                              
                    }
                }   
            }       
        }  
    }
}

/****************************
Function:  LCDis   
Description:  指示液晶显示的内容和时间 's
Input:                       
Return:      
Others:  液晶的显示有全局变量，DisView,DisTimer和Pres.SystemStatus中的UPDATE_DIS_INFO_F控制。

********************************/
void LCDis(char info,char sec)
{
    MainLoopOption |= DO_REFESH_DISPLAY;
       
    if(info != 0)
	{
        DisView = info;
	}
	//else
	//{
	//	if(DisView == VIEW_CHR_UPLINK)
	//	{
	//		DisView = VIEW_REMAIN;			
	//	}		
	//}

    DisTimer = sec;
	   
	//if(Pres.SystemStatus & CAT1_UPLINKING_F)   //上报LCD动态显示的时候，单屏显示1秒左右，便于很快切换到增强显示界面
	//{
	//	DisTimer /= 3;
	//}
}

/****************************
Function:     
Description: 液晶公共信息的显示   
Input:                       
Return:      
Others:     
********************************/
void DisCommonInfo(void)
{   //公共信息段的显示
    if(Pres.FalseStatus & ASK_BUY_F)
    {
        DisOn_please_buy();
    }

    if(Pres.SystemStatus & MOTOR_STATE_OPEN_F)
        DisOn_open();  
    else
        DisOn_close(); 
}

/****************************
Function:     
Description: 液晶公共信息的显示   
Input:                       
Return:      
Others:     

小于等于9，对应1格信号
10-19      对应2格信号
大于19     对应3格信号


<rssi>   整型。接收信号强度指示。 
    0   小于等于-113 dBm 
    1   -111 dBm 
    2~30  -109 ~ -53 dBm 
    31   大于等于-51 dBm 
    99   未知或不可测 
********************************/
void DisCat1Rssi(char rssi, char processed)
{   //	
	if(rssi == 0 || rssi == 99 || processed != 0)
	{   //信号异常
		//不显示信号
	}
	else
	{   //信号正常
		DisOn_rssi_low();	

		if(rssi > 9)
		{
			DisOn_rssi_middle();		
		}
		
		if(rssi > 19)
		{
			DisOn_rssi_high();	
		}
	}
}

/****************************
Function:  GetArrayClientId   
Description: 从数组BlemData[],Array[]中获取ClientId
Input:       输入数组首地址.            
Return:    
Others:  
********************************/
unsigned short GetArrayClientId(char* array)
{
    unsigned short clientId;   
    Copy((array + 7), (char*)&clientId, 2);                        
    clientId &= 0x0FFF;                                 
    return clientId;
}


/****************************
Function:    ExistMeterIdH  
Description:  是否存在两屏液晶判断 
Input:                       
Return:      
Others:     
********************************/
char ExistMeterIdH(void)
{   //
    char ret = 0;
    
    #if LCD_T10163A | LCD_784627D    //LCD_784627D为气表使用液晶，字符长度为8位
    if(Pres.MeterId > 99999999)
    {
        ret = 1;
    }
    #endif

	#if LCD_785178 | LCD_391b 
    if(Pres.MeterId > 9999999)  //水表液晶.
    {
        ret = 1;
    }
    #endif  
    
    return ret;
}

/****************************
Function:    DisMeterIdH  
Description:  显示高位液晶. 
Input:                       
Return:      
Others:     
********************************/
void DisMeterIdH(void)
{   //
    #if LCD_T10163A | LCD_784627D    //LCD_784627D为气表使用液晶，字符长度为8位
    Temp.LL[0] = Pres.MeterId / 100000000;
	#endif
	
    #if LCD_785178 | LCD_391b 
    Temp.LL[0] = Pres.MeterId / 10000000;
    #endif
    
    DisplayDec(Temp.L[0],1);    //高位省略最前面的0.
}

/****************************
Function:    ExistMeterIdH  
Description:  是否存在两屏液晶判断 
Input:                       
Return:      
Others:     
********************************/
void DisMeterIdL(void)
{   //
    #if LCD_T10163A | LCD_784627D    //LCD_784627D为气表使用液晶，字符长度为8位
    Temp.LL[0] = Pres.MeterId % 100000000;
	#endif
	
    #if LCD_785178 | LCD_391b 
    Temp.LL[0] = Pres.MeterId % 10000000;
    #endif
    
    DisplayDec(Temp.L[0],8);    //
}

/****************************
Function:  IsDefDeviceName   
Description: 和DEVICE_NAME[]对比,是否一致,一致返回1,不同返回0.
Input:     输入长度和首字符.                  
Return:    相符返回1,不符返回0. 
Others:  
********************************/
char IsDefDeviceName(char len, char* buf)
{
    char i;
    char* p;
    p = buf;
    
    if(len != DEVICE_NAME_LEN)
    {   
        return 0;
    }
    
    for(i = 0; i < len; i++)
   {
        if(DEVICE_NAME[i] != *p)
        {
            return 0;
        }
        p++;        
    }

    return 1;
}

/****************************
Function:  GetArrayClientId   
Description: 从数组BlemData[],Array[]中获取ClientId
Input:       输入数组首地址.            
Return:    
Others:  
********************************/
unsigned long GetFalseStatusView(void)
{
    unsigned long view;   
   
	if(Pres.FalseStatus & POWER_LOW_2ND_F)
		view = 2;
	else if(Pres.FalseStatus & POWER_LOW_1ST_F)
		view = 1;
	else
		view = 0;
	
	if(Pres.FalseStatus & MAGNET_ATTACK_F)
		view += 10;

	if(Pres.FalseStatus & REMAIN_RUN_OUT_OF_F)  
		view += 200;
	else if(Pres.FalseStatus & ASK_BUY_F)               
		view += 100;

	if(Pres.FalseStatus & CAP_LEAK_SIGN_F)    //报警器报警必须显示在前           
		view += 1000;
	else if(Pres.FalseStatus & MANAGE_CLOSE_F)
		view += 2000;

	if(Pres.FalseStatus & PROTECT_CLOSE_F)  
		view += 20000;
	else if(Pres.FalseStatus & VALVE_LEAK_F)
		view += 10000;

	if(Pres.FalseStatus & SNSR_BREAK_F) 
		view += 100000;
	else if(Pres.FalseStatus & DISABLED_KEY_F)
		view += 200000;

	 if(Pres.FalseStatus & BLE_MODULE_ERR_F)   //蓝牙模组异常放在第7位，便于兼容水表款液晶.
		view += 2000000;
	 else if(Pres.FalseStatus & FLASH_DATA_ERR_F)
		view += 1000000;
	  
	if(Pres.FalseStatus & DET_CHECKIN_ERR_F)   //探测器打卡异常，即离线   (第8位要考虑仅用于和气表相关的功能）
		view += 20000000;
 
    return view;
}






                  