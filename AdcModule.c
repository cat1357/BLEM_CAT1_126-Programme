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
#include "hc32l12x_reg.h"
#include "BLEM_Def.h"

extern void Delayus(unsigned short n);

/****************************
Function:     AdcRegInit_Ax
Description:  初始化指定的ADC输入端口                      
Input:   channel_x 输入通道， ADC Input Channel x， msp430fr4133有10路通道，有效范围为 ：0-9     
Return:      
Others:     
********************************/
void AdcRegInit_Ax(short channel_x)
{   
	PERI_CLKEN0 |= CLK_GPIO;
	
	switch(channel_x)       //配置为模拟端口
    {
    case ADC_AIN0:          /* 00000：AIN0（PA00） */
        PAADS |= BIT0;        
        break;
    case ADC_AIN1:          /* 00001：AIN1（PA01） */
        PAADS |= BIT1;       
        break;
    case ADC_AIN2:          /* 00010：AIN2（PA02） */
        PAADS |= BIT2;     
        break;
    case ADC_AIN3:          /* 00011：AIN3（PA03） */
        PAADS |= BIT3;         
        break;
	case ADC_AIN4:          /* 00100：AIN4（PA04） */
        PAADS |= BIT4;         
        break;
    case ADC_AIN5:          /* 00101：AIN5（PA05） */
        PAADS |= BIT5;       
        break;
    case ADC_AIN6:          /* 00110：AIN6（PA06） */
        PAADS |= BIT6;      
        break;
    case ADC_AIN7:          /* 00111：AIN7（PA07） */
        PAADS |= BIT7;      
        break;
	case ADC_AIN8:          /* 01000：AIN8（PB00） */
        PBADS |= BIT0;         
        break;
    case ADC_AIN9:          /* 01001：AIN9（PB01） */
        PBADS |= BIT1;       
        break;
    case ADC_AIN10:         /* 01010：AIN10（PC00） */
        PCADS |= BIT0;      
        break;
    case ADC_AIN11:         /* 01011：AIN11（PC01） */
        PCADS |= BIT1;     
        break;
	case ADC_AIN12:         /* 01100：AIN12（PC02） */
        PCADS |= BIT2;          
        break;
    case ADC_AIN13:         /* 01101：AIN13（PC03） */
        PCADS |= BIT3;        
        break;
    case ADC_AIN14:         /* 01110：AIN14（PC04） */
        PCADS |= BIT4;      
        break;
    case ADC_AIN15:         /* 01111：AIN15（PC05） */
        PCADS |= BIT5;      
        break;
	//case ADC_AIN16:         /* 10000：AIN16（PB02） */
	//	PBADS |= BIT2;          
	//	break;
	//case ADC_AIN17:         /* 10001：AIN17（PB10） */
	//	PBADS |= BITA;       
	//	break;
	//case ADC_AIN18:         /* 10010：AIN18（PB11） */
	//	PBADS |= BITB;      
	//	break;
	//case ADC_AIN19:         /* 10011：AIN19（PB12） */
	//	PBADS |= BITC;      
	//	break;
	//case ADC_AIN20:         /* 10100：AIN20（PB13） */
	//	PBADS |= BITD;          
	//	break;
	//case ADC_AIN21:         /* 10101：AIN21（PB14） */
	//	PBADS |= BITE;         
	//	break;
	//case ADC_AIN22:         /* 10110：AIN22（PB15） */
	//	PBADS |= BITF;      
	//	break;
	//case ADC_AIN23:         /* 10111：AIN23（PC06） */
	//	PCADS |= BIT6;     
	//	break;    
    default:       
        return;    /* 其它非法的通道直接退出 */
    }
	
	PERI_CLKEN0 |= CLK_ADC;	
	
	//BGR_CR = BGR_EN;  //使能BGR
	
	//ADC_CR0 = ADC_EN + ADC_SAM0 + ADC_SAM1 + IN_REF_EN;              //PCLK时钟，内部1.5V参考电压
	ADC_CR0 = ADC_EN + ADC_SAM0 + ADC_SAM1 + ADC_REF0 + ADC_REF1;      //PCLK时钟 ， AVCC电压
	
	Delayus(20);
	
	//ADC_CR0 |= SGLMUX0 + SGLMUX2 + SGLMUX3 ;      	
	ADC_CR0 |= channel_x;  
	
	NVIC_ISER |= IRQ_ADC;        /* 中断#24 */
	NVIC_IPR6 |= BIT6 + BIT7;    /* IRQ_ADC - 对应优先级3 */	  
}


/****************************
Function:     AdcRegInit_Ax
Description:  初始化指定的ADC输入端口                      
Input:   channel_x 输入通道， ADC Input Channel x， msp430fr4133有10路通道，有效范围为 ：0-9     
Return:      
Others:     
********************************/
void AdcRegInit_AVCC(short channel_x)
{   
	PERI_CLKEN0 |= CLK_GPIO;
	
	switch(channel_x)       //配置为模拟端口
    {
    case ADC_AIN0:          /* 00000：AIN0（PA00） */
        PAADS |= BIT0;        
        break;
    case ADC_AIN1:          /* 00001：AIN1（PA01） */
        PAADS |= BIT1;       
        break;
    case ADC_AIN2:          /* 00010：AIN2（PA02） */
        PAADS |= BIT2;     
        break;
    case ADC_AIN3:          /* 00011：AIN3（PA03） */
        PAADS |= BIT3;         
        break;
	case ADC_AIN4:          /* 00100：AIN4（PA04） */
        PAADS |= BIT4;         
        break;
    case ADC_AIN5:          /* 00101：AIN5（PA05） */
        PAADS |= BIT5;       
        break;
    case ADC_AIN6:          /* 00110：AIN6（PA06） */
        PAADS |= BIT6;      
        break;
    case ADC_AIN7:          /* 00111：AIN7（PA07） */
        PAADS |= BIT7;      
        break;
	case ADC_AIN8:          /* 01000：AIN8（PB00） */
        PBADS |= BIT0;         
        break;
    case ADC_AIN9:          /* 01001：AIN9（PB01） */
        PBADS |= BIT1;       
        break;
    case ADC_AIN10:         /* 01010：AIN10（PC00） */
        PCADS |= BIT0;      
        break;
    case ADC_AIN11:         /* 01011：AIN11（PC01） */
        PCADS |= BIT1;     
        break;
	case ADC_AIN12:         /* 01100：AIN12（PC02） */
        PCADS |= BIT2;          
        break;
    case ADC_AIN13:         /* 01101：AIN13（PC03） */
        PCADS |= BIT3;        
        break;
    case ADC_AIN14:         /* 01110：AIN14（PC04） */
        PCADS |= BIT4;      
        break;
    case ADC_AIN15:         /* 01111：AIN15（PC05） */
        PCADS |= BIT5;      
        break;
	//case ADC_AIN16:         /* 10000：AIN16（PB02） */
	//	PBADS |= BIT2;          
	//	break;
	//case ADC_AIN17:         /* 10001：AIN17（PB10） */
	//	PBADS |= BITA;       
	//	break;
	//case ADC_AIN18:         /* 10010：AIN18（PB11） */
	//	PBADS |= BITB;      
	//	break;
	//case ADC_AIN19:         /* 10011：AIN19（PB12） */
	//	PBADS |= BITC;      
	//	break;
	//case ADC_AIN20:         /* 10100：AIN20（PB13） */
	//	PBADS |= BITD;          
	//	break;
	//case ADC_AIN21:         /* 10101：AIN21（PB14） */
	//	PBADS |= BITE;         
	//	break;
	//case ADC_AIN22:         /* 10110：AIN22（PB15） */
	//	PBADS |= BITF;      
	//	break;
	//case ADC_AIN23:         /* 10111：AIN23（PC06） */
	//	PCADS |= BIT6;     
	//	break;    
    default:       
        return;    /* 其它非法的通道直接退出 */
    }
	
	PERI_CLKEN0 |= CLK_ADC;	
	
	//BGR_CR = BGR_EN;  //使能BGR
	
	//ADC_CR0 = ADC_EN + ADC_SAM0 + ADC_SAM1 + IN_REF_EN;              //PCLK时钟，内部1.5V参考电压
	ADC_CR0 = ADC_EN + ADC_SAM0 + ADC_SAM1 + ADC_REF0 + ADC_REF1;      //PCLK时钟 ， AVCC电压
	
	Delayus(20);
	
	//ADC_CR0 |= SGLMUX0 + SGLMUX2 + SGLMUX3 ;      	
	ADC_CR0 |= channel_x;  
	
	NVIC_ISER |= IRQ_ADC;        /* 中断#24 */
	NVIC_IPR6 |= BIT6 + BIT7;    /* IRQ_ADC - 对应优先级3 */	  
}


/****************************
Function:     AdcRegInit_Ax
Description:  初始化指定的ADC输入端口                      
Input:   channel_x 输入通道， ADC Input Channel x， msp430fr4133有10路通道，有效范围为 ：0-9     
Return:      
Others:     
********************************/
void AdcRegInit_VREF(short channel_x)
{   
	PERI_CLKEN0 |= CLK_GPIO;
	
	switch(channel_x)       //配置为模拟端口
    {
    case ADC_AIN0:          /* 00000：AIN0（PA00） */
        PAADS |= BIT0;        
        break;
    case ADC_AIN1:          /* 00001：AIN1（PA01） */
        PAADS |= BIT1;       
        break;
    case ADC_AIN2:          /* 00010：AIN2（PA02） */
        PAADS |= BIT2;     
        break;
    case ADC_AIN3:          /* 00011：AIN3（PA03） */
        PAADS |= BIT3;         
        break;
	case ADC_AIN4:          /* 00100：AIN4（PA04） */
        PAADS |= BIT4;         
        break;
    case ADC_AIN5:          /* 00101：AIN5（PA05） */
        PAADS |= BIT5;       
        break;
    case ADC_AIN6:          /* 00110：AIN6（PA06） */
        PAADS |= BIT6;      
        break;
    case ADC_AIN7:          /* 00111：AIN7（PA07） */
        PAADS |= BIT7;      
        break;
	case ADC_AIN8:          /* 01000：AIN8（PB00） */
        PBADS |= BIT0;         
        break;
    case ADC_AIN9:          /* 01001：AIN9（PB01） */
        PBADS |= BIT1;       
        break;
    case ADC_AIN10:         /* 01010：AIN10（PC00） */
        PCADS |= BIT0;      
        break;
    case ADC_AIN11:         /* 01011：AIN11（PC01） */
        PCADS |= BIT1;     
        break;
	case ADC_AIN12:         /* 01100：AIN12（PC02） */
        PCADS |= BIT2;          
        break;
    case ADC_AIN13:         /* 01101：AIN13（PC03） */
        PCADS |= BIT3;        
        break;
    case ADC_AIN14:         /* 01110：AIN14（PC04） */
        PCADS |= BIT4;      
        break;
    case ADC_AIN15:         /* 01111：AIN15（PC05） */
        PCADS |= BIT5;      
        break;
	//case ADC_AIN16:         /* 10000：AIN16（PB02） */
	//	PBADS |= BIT2;          
	//	break;
	//case ADC_AIN17:         /* 10001：AIN17（PB10） */
	//	PBADS |= BITA;       
	//	break;
	//case ADC_AIN18:         /* 10010：AIN18（PB11） */
	//	PBADS |= BITB;      
	//	break;
	//case ADC_AIN19:         /* 10011：AIN19（PB12） */
	//	PBADS |= BITC;      
	//	break;
	//case ADC_AIN20:         /* 10100：AIN20（PB13） */
	//	PBADS |= BITD;          
	//	break;
	//case ADC_AIN21:         /* 10101：AIN21（PB14） */
	//	PBADS |= BITE;         
	//	break;
	//case ADC_AIN22:         /* 10110：AIN22（PB15） */
	//	PBADS |= BITF;      
	//	break;
	//case ADC_AIN23:         /* 10111：AIN23（PC06） */
	//	PCADS |= BIT6;     
	//	break;    
    default:       
        return;    /* 其它非法的通道直接退出 */
    }
	
	PERI_CLKEN0 |= CLK_ADC;	
	
	//BGR_CR = BGR_EN;  //使能BGR
	
	ADC_CR0 = ADC_EN + ADC_REF0 + ADC_SAM0 + ADC_SAM1 + ADC_REF0;       //PCLK时钟，内部2.5V参考电压
	//ADC_CR0 = ADC_EN + ADC_SAM0 + ADC_SAM1 + ADC_REF0 + ADC_REF1;      //PCLK时钟 ， AVCC电压
	
	Delayus(20);
	
	//ADC_CR0 |= SGLMUX0 + SGLMUX2 + SGLMUX3 ;      	
	ADC_CR0 |= channel_x;  
	
	NVIC_ISER |= IRQ_ADC;        /* 中断#24 */
	NVIC_IPR6 |= BIT6 + BIT7;    /* IRQ_ADC - 对应优先级3 */	  
}

/****************************
Function:     AdcSimpleResult
Description:                      
Input:        
Return:      
Others:     
********************************/
//unsigned short AdcSimpleResult(unsigned short pbit)
//{
//	unsigned short adcResult;
//
//	//App_AdcPortInit();       //v	
//	PERI_CLKEN |= CLK_GPIO;
//	
//	PCADS |= pbit;       //配置为模拟端口
//
//    ///< ADC模块 初始化
//    //App_AdcInit();           //v
//	
//	PERI_CLKEN |= CLK_ADC;	
//	BGR_CR = BGR_EN;  //使能BGR
//	//ADC_CR0 = ADC_EN + SGLMUX0 + SGLMUX2 + SGLMUX3 + ADC_REF0 + ADC_SAM0 + ADC_SAM1 + IN_REF_EN + ADC_IE;      //PCLK时钟
//	ADC_CR0 = ADC_EN + SGLMUX0 + SGLMUX2 + SGLMUX3 + ADC_SAM0 + ADC_SAM1 + IN_REF_EN;      //PCLK时钟
//	
//	delay_24_us();
//	delay_24_us();
//	
//    ///< ADC 顺序扫描模式 配置
//    //App_AdcSglCfg();         //v
//	ADC_CR0 |= SGLMUX0 + SGLMUX2 + SGLMUX3 ;      //PCLK时钟    
//	NVIC_ISER |= IRQ_ADC;        /* 中断#24 */
//	NVIC_IPR6 |= BIT6 + BIT7;    /* IRQ_ADC - 对应优先级3 */
//	
//	ADC_SGLSTART |= SGL_START;  //启动ADC单次转换
//	
//	while(1)
//	{
//		if((ADC_IFR & SGLIF) == 1)	
//		{
//			adcResult = (unsigned short)ADC_RESULT;
//			break;
//		}
//	}
//	
//	ADC_ICR &= ~SGLIC;	
//	ADC_SGLSTART &= ~SGL_START;  //启动ADC单次转换	
//	BGR_CR &= ~BGR_EN;    //禁止BGR
//	ADC_CR0 &= ~ADC_EN;    //禁止ADC
//	
//	//HC32L136芯片的ADC转换是12位的，为兼容BLEM协议，该协议预留给Voltage的位置是10bit	
//	
//	//adcResult = adcResult >> 2;  //往低位移2bit，调整Result值为10bit
//	return adcResult;
//}


unsigned short AdcSimpleResult(void)
{
	long i = 0;
	unsigned short adcResult;

	//调用前需要通过AdcRegInit_Ax配置
	ADC_SGLSTART |= SGL_START;  //启动ADC单次转换
	
	while(i < 1000)
	{
		i++;
		
		if((ADC_IFR & SGLIF) == 1)	
		{
			adcResult = (unsigned short)ADC_RESULT;
			break;
		}
	}
	
	ADC_ICR &= ~SGLIC;	
	ADC_SGLSTART &= ~SGL_START;  //启动ADC单次转换	
	//BGR_CR &= ~BGR_EN;    //禁止BGR
	ADC_CR0 &= ~ADC_EN;    //禁止ADC
	
	PERI_CLKEN0 &= ~CLK_ADC;	
	
	//HC32L136芯片的ADC转换是12位的，为兼容BLEM协议，该协议预留给Voltage的位置是10bit		
	adcResult = adcResult >> 2;  //往低位移2bit，调整Result值为10bit
	return adcResult;
}

unsigned short AdcSimpleBatteryV(void)
{
	long i = 0;
	unsigned short adcResult;

	//调用前需要通过AdcRegInit_Ax配置
	ADC_SGLSTART |= SGL_START;  //启动ADC单次转换
	
	while(i < 1000)
	{
		i++;
		
		if((ADC_IFR & SGLIF) == 1)	
		{
			adcResult = (unsigned short)ADC_RESULT;
			break;
		}
	}
	
	ADC_ICR &= ~SGLIC;	
	ADC_SGLSTART &= ~SGL_START;  //启动ADC单次转换	
	//BGR_CR &= ~BGR_EN;    //禁止BGR
	ADC_CR0 &= ~ADC_EN;    //禁止ADC
	
	PERI_CLKEN0 &= ~CLK_ADC;	
	
	//采样值转换为电池电压值
	float v = (float)adcResult;     //采样获得ADC_RESULT
	v *= 2.5;                       //采用内部2.5V参考电压
	v /= 4095;                      //12bit - ADC
	v *= 770;                       //电路中分压电阻R4：470k，R5：300k；  R4 + R5 = 770
	v /= 300;                       //R5的阻值。
	v *= 100;                       //计算得到的电源电压放大100倍。	
	adcResult = (unsigned short)v;	
	if(adcResult > 0x3ff)    //BLEM协议中，ADC上报位数为10bit  
	{
		adcResult = 0x3ff;	
	}

	return adcResult;
}

/****************************
Function:     CalculateV  
Description:  结合电路,根据输入的ADC值,计算出对应的电压值.
Input:                            
Return:      
Others:    ADC采样参数000b = {VR+ = AVCC and VR– = AVSS } 
********************************/
//unsigned short CalculateV(unsigned short adc)
//{   //
//    float voltage;
//    voltage = (float)adc;
//    voltage *= 3600;      //单片机供电为3.6V 
//    //voltage *= 3300;    //单片机供电为3.3V 
//    //voltage *= 1500;    //参考电压为1.5V 
//    //voltage /= 1023;
//	voltage /= 4095;
//    return (unsigned short)voltage;
//}


/////////////////////////////////////////////
///< ADC 中断服务程序
//void ADC_IRQHandler(void)
//{    
//    //if(TRUE == Adc_GetIrqStatus(AdcMskIrqSgl))
//	if((ADC_IFR & SGLIF) == 1)	
//    {
//        //Adc_ClrIrqStatus(AdcMskIrqSgl);       ///< 清除中断标志位
//        ADC_ICR &= ~SGLIC;
//		
//        //u32AdcRestult = Adc_GetSglResult();   ///< 获取采样值
//		adcResult = (unsigned short)ADC_RESULT;
//		
//		//            adcResult = ADCMEM0; 
//		adcFlg = 0x01;         //bool 
//        
//        //Adc_SGL_Stop();                       ///< ADC 单次转换停止
//		ADC_SGLSTART &= ~SGL_START;  //启动ADC单次转换
//        ;
//    }
//}


/****************************
Function:     AdcSimpleVoltage
Description:                        
Input:        
Return:      
Others:   
********************************/
//unsigned int AdcSimpleVoltage(void)
//{
    //float voltage;
    //voltage = (float)AdcSimpleResult();
    //voltage *= 6.5;
    //return (unsigned int)voltage;

    //硬件: 1N4007,3.0V稳压,R5=560K,R4=680K,此硬件下,通过稳压电源调试,获取到的电压系数为6.5
    //但采用小数参数,但上面的短短代码比下面的居然要多耗费558个字节,这不被允许.
    //return AdcSimpleResult() * 6 + POWER_ADC_OFFSET_VALUE;  
    
//    return AdcSimpleResult();  
//}

/****************************
Function:     AdcSimpleVoltage
Description:                        
Input:        
Return:      
Others:   
********************************/
//unsigned char AdcSimpleVoltage(void)
//{
    //float voltage;
    //voltage = (float)AdcSimpleResult();
    //voltage *= 6.5;
    //return (unsigned int)voltage;

    //硬件: 1N4007,3.0V稳压,R5=560K,R4=680K,此硬件下,通过稳压电源调试,获取到的电压系数为6.5
    //但采用小数参数,但上面的短短代码比下面的居然要多耗费558个字节,这不被允许.
    
//    unsigned int vol;
//    vol = AdcSimpleResult() * 6 + POWER_ADC_OFFSET_VALUE;    
//    return (char)(vol / 1000);   
//}

///////////////////////////////
//#pragma vector=ADC_VECTOR
//__interrupt void ADC_ISR(void)
//{
//    switch(__even_in_range(ADCIV,ADCIV_ADCIFG))
//    {
//        case ADCIV_NONE:
//            break;
//        case ADCIV_ADCOVIFG:
//            break;
//        case ADCIV_ADCTOVIFG:
//            break;
//        case ADCIV_ADCHIIFG:
//            break;
//        case ADCIV_ADCLOIFG:
//            break;
//        case ADCIV_ADCINIFG:
//            break;
//        case ADCIV_ADCIFG:
//            adcResult = ADCMEM0;  
//            adcFlg = 0x01;         //bool 
//            LPM3_EXIT;          
//            break;
//        default:
//            break;
//    }  
//}