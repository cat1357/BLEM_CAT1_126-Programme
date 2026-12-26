/*       LCD显示模块子程序  LCDModule.c
**目的：统一格式，加快编程速度
        做到所有对LCDMEM寄存器的操作
        仅在本子程序中出现，方便程序的维护。
**局限性：由于各款液晶段定义的不同
          作者需要在文件的开始做自己的
          宏定义，无符号整型显示也需要做选择。
*/

/*LCD段的定义，不同液晶段定义不同*/
#include "hc32l12x_reg.h"
#include "BLEM_Def.h"
#include "LCDModule.h"

extern void Delayms(unsigned short n);

/****************************
Function:       
Description: 清空液晶显示缓存器   
Input:                           
Output:         
Return:         
Others: 
********************************/
void ClrLCDMem(void)
{
//    unsigned short i;
//    char *lcd = LCDMEM;      
//    for (i=0; i<12; i++)
//        lcd[i] = 0;
	LCD_RAM0 = 0;
	LCD_RAM1 = 0;
	LCD_RAM2 = 0;
	LCD_RAM3 = 0;
	LCD_RAM4 = 0;
	LCD_RAM5 = 0;
	LCD_RAM6 = 0;
	LCD_RAM7 = 0;
	LCD_RAM8 = 0;
	LCD_RAM9 = 0;
	LCD_RAMA = 0;
	LCD_RAMB = 0;
	LCD_RAMC = 0;
	LCD_RAMD = 0;
	LCD_RAME = 0;
	LCD_RAMF = 0;
}

/****************************
Function:       
Description: 显示前的初始化  
Input:                           
Output:         
Return:         
Others:     
********************************/
void DisplayInit(void)
{    
	if((PERI_CLKEN0 & CLK_LCD) == 0)
	{
		PERI_CLKEN0 |= CLK_LCD;		
	}

    ClrLCDMem();
	//LCDCTL = LCDON+LCD4MUX+LCDP1;
	//BTCTL |= BTFRFQ0;
	//P5SEL = 0xfc;   
	
	PAADS |= BIT9;         //COM0
	PAADS |= BITA;         //COM1
	PAADS |= BITB;         //COM2
	PAADS |= BITC;         //COM3	
	
	PAADS |= BIT8;         //SEG0	
	PCADS |= BIT9;         //SEG1
	PCADS |= BIT8;         //SEG2
	PCADS |= BIT7;         //SEG3
	PCADS |= BIT6;         //SEG4	
	PBADS |= BITF;         //SEG5
	PBADS |= BITE;         //SEG6
	PBADS |= BITD;         //SEG7
	PBADS |= BITC;         //SEG8
	PBADS |= BITB;         //SEG9
	PBADS |= BITA;         //SEG10
	PBADS |= BIT2;         //SEG11
	PBADS |= BIT1;         //SEG12
	PBADS |= BIT0;         //SEG13
	PCADS |= BIT5;         //SEG14
	PCADS |= BIT4;         //SEG15
	PAADS |= BIT7;         //SEG16
	PAADS |= BIT6;         //SEG17	
	
	//虽然程序采用的是内部电阻分压，也支持下面的端口另做他用，但通过实际测试对比，下列4个端口设置成模拟状态，即使外部电容悬空，显示效果明显好于下面4句被注释的情况
	//此现在原因找到，是因为LCD_POEN1参数配置错误导致
	
//	PBADS |= BIT3;         //VLCDH
//	PBADS |= BIT4;         //VLCD3
//	PBADS |= BIT5;         //VLCD2
//	PBADS |= BIT6;         //VLCD1      //电容分压需要设置    

    //App_LcdCfg();                ///< LCD模块配置
	LCD_POEN0 = 0xfffc0000;     //开启SEG0~SEG17
	LCD_POEN1 = 0x000000FF;     //开COM0-COM3，C4-C7关闭，S32-S35关闭

	//LCD_CR0 = LCD_EN + LCD_CLK0 + DUTY0 + DUTY1 + BSEL0;  //电容分压
	
	//LCD_CR0 = LCD_EN /*使能*/ + LCD_CLK0 /*扫描频率128Hz*/ + DUTY0 + DUTY1 /*1/4 duty*/ + BSEL1 /*内部电阻分压，中功耗模式*/ /*LCD对比度调整 (0X0 -> 0XF   大 -> 小）*/;    //0.未点亮的有点阴影
	//LCD_CR0 = LCD_EN /*使能*/ + LCD_CLK0 /*扫描频率128Hz*/ + DUTY0 + DUTY1 /*1/4 duty*/ + BSEL1 /*内部电阻分压，中功耗模式*/ + CONTRAST0 /*LCD对比度调整 (0X0 -> 0XF   大 -> 小）*/;    //未点亮的有点阴影
	//LCD_CR0 = LCD_EN /*使能*/ + CP_CPCLK0 /*扫描频率128Hz*/ + DUTY0 + DUTY1 /*1/4 duty*/ + BSEL1 /*内部电阻分压，中功耗模式*/ + CONTRAST1 /*LCD对比度调整 (0X0 -> 0XF   大 -> 小）*/;    //
	//LCD_CR0 = LCD_EN /*使能*/ + CP_CPCLK0 /*扫描频率128Hz*/ + DUTY0 + DUTY1 /*1/4 duty*/ + BSEL1 /*内部电阻分压，中功耗模式*/ + CONTRAST0 + CONTRAST1 /*LCD对比度调整 (0X0 -> 0XF   大 -> 小）*/;    //
	LCD_CR0 = LCD_EN /*使能*/ + CP_CPCLK0 /*扫描频率128Hz*/ + DUTY0 + DUTY1 /*1/4 duty*/ + BSEL1 /*内部电阻分压，中功耗模式*/ + CONTRAST2 /*LCD对比度调整 (0X0 -> 0XF   大 -> 小）*/;    //
	//LCD_CR0 = LCD_EN /*使能*/ + CP_CPCLK0 /*扫描频率128Hz*/ + DUTY0 + DUTY1 /*1/4 duty*/ + BSEL1 /*内部电阻分压，中功耗模式*/ + CONTRAST0 + CONTRAST2 /*LCD对比度调整 (0X0 -> 0XF   大 -> 小）*/;    //
}

/****************************
Function:       
Description: 显示有效整数
Input:  lValue为显示的数据，cLen为lValue = 0时，应该显示0的个数。
       （举例：流量 = 0，我们需要显示0.00,这样cLen = 3，通过cLen
               来区分有效0还是无效0）                       
Output:         
Return:         
Others:   LCD_784627D单独,LCD_785178,LCD_391b相同。       
********************************/
void DisplayDec(unsigned long lValue,char cLen)
{	
    #if LCD_T10163A | LCD_784627D
    char dis_len;
    char digit;
    
    if(lValue < 10) 
		dis_len = 1;
    else if(lValue < 100)
		dis_len = 2;
    else if(lValue < 1000) 
		dis_len = 3;
    else if(lValue < 10000) 
		dis_len = 4;
    else if(lValue < 100000) 
		dis_len = 5;
    else if(lValue < 1000000) 
		dis_len = 6;
    else if(lValue < 10000000) 
		dis_len = 7;
    else                       
		dis_len = 8;
    
    if(dis_len < cLen)
        dis_len = cLen;
    
    DisplayInit();
	
	
//	LCD_RAM0 |= SEG_rf;         //f
//	LCD_RAM0 |= SEG_rg;         //g
//	LCD_RAM0 |= SEG_re;         //e
//	LCD_RAM0 |= SEG_rd;         //d
//
//	LCD_RAM0 |= SEG_ma;          //a
//	LCD_RAM0 |= SEG_mb;          //b
//	LCD_RAM0 |= SEG_mc;          //c
//	LCD_RAM0 |= SEG_md;
//	LCD_RAM0 |= SEG_me;
//	LCD_RAM0 |= SEG_mf;
//	LCD_RAM0 |= SEG_mg;	
//	
//	LCD_RAM0 |= SEG_mh;          //h
//
//	LCD_RAM0 |= SEG_la;
//	LCD_RAM0 |= SEG_lb;
//	LCD_RAM0 |= SEG_lc;
//
//	LCD_RAM1 |= SEG_rd;         //d
//	LCD_RAM1 |= SEG_re;         //e
//	LCD_RAM1 |= SEG_rf;         //f
//	LCD_RAM1 |= SEG_rg;         //g
//	
//	LCD_RAM0 |= SEG_lh;
//	
//	//-----------------------
//
//	LCD_RAM1 |= SEG_ma;          //a
//	LCD_RAM1 |= SEG_mb;          //b
//	LCD_RAM1 |= SEG_mc;          //c
//	LCD_RAM1 |= SEG_md;
//	LCD_RAM1 |= SEG_me;
//	LCD_RAM1 |= SEG_mf;
//	LCD_RAM1 |= SEG_mg;	
//	LCD_RAM1 |= SEG_mh;          //h
//
//	//----------
//	
//	LCD_RAM1 |= SEG_la;
//	LCD_RAM1 |= SEG_lb;
//	LCD_RAM1 |= SEG_lc;
//	LCD_RAM1 |= SEG_lh;

//  DisLCD_purchase;        //购入
//  DisLCD_remain;           //剩余
//  DisLCD_total;           //累计
//
//  DisLCD_please_buy;        //请充值
//
//  //DisLCD_please;                    //请
//  //DisLCDOff_please;                  //请熄灭
//
//  DisLCD_exchange_batt;     //换电池
//  DisLCDOff_exchange_batt;    //换电池熄灭
//  DisLCDXor_exchange_batt;     //换电池闪烁
//
//  DisLCD_step_v;          //阶梯量 或者状态
//  DisLCD_unit_price;     //单价
//
//  DisLCD_motor_open;      //阀开
//  DisLCDOff_motor_open;    //阀开熄灭
//  DisLCDXor_motor_open;     //阀开闪烁
//
//  DisLCD_dot3;           //右边第3个小数点
//  DisLCD_dot2;           //右边第2个小数点
//  DisLCD_dot1;           //右边第2个小数点
//
//  DisLCD_m3;             //立方米
//  DisLCDOff_m3;          //立方米熄灭
//
//  DisLCD_per;            //每 “/ ”
//  DisLCD_yuan;           //元
//  DisLCD_false;          //异常
//
//  DisLCD_motor_close;       //阀关
//  DisLCDOff_motor_close;     //阀关熄灭
//  DisLCDXor_motor_close;    //阀关闪烁
//
//  DisLCD_minus;         //负号 “- ”，右边第7位。

    //显示第一位。
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM0 |= DigMiddle[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //2
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM0 |= DigRight[digit];
    LCD_RAM1 |= DigLeft[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //3
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM1 |= DigMiddle[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //4
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM1 |= DigRight[digit];
    LCD_RAM2 |= DigLeft[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //5
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM2 |= DigMiddle[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //6
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM2 |= DigRight[digit];
    LCD_RAM3 |= DigLeft[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //7
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM3 |= DigMiddle[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //8
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM3 |= DigRight[digit];
    LCD_RAM4 |= DigLeft[digit];	
    #endif
	
	
	#if LCD_785178 | LCD_391b
    char dis_len;
    char digit;
    
    if(lValue < 10) 
		dis_len = 1;
    else if(lValue < 100)
		dis_len = 2;
    else if(lValue < 1000) 
		dis_len = 3;
    else if(lValue < 10000) 
		dis_len = 4;
    else if(lValue < 100000) 
		dis_len = 5;
    else if(lValue < 1000000) 
		dis_len = 6;
    else if(lValue < 10000000) 
		dis_len = 7;
    else                       
		dis_len = 8;
    
    if(dis_len < cLen)
        dis_len = cLen;
    
    DisplayInit();
	
    //#if DEBUG	
	//LCD_RAM0 |= 0x00000001UL;         
	//LCD_RAM0 |= 0x00000002UL;         
	//LCD_RAM0 |= 0x00000004UL;         
	//LCD_RAM0 |= 0x00000008UL;        
	//
	//LCD_RAM0 |= 0x00000100UL;          
	//LCD_RAM0 |= 0x00000200UL;          
	//LCD_RAM0 |= 0x00000400UL;          
	//LCD_RAM0 |= 0x00000800UL;
	//
	//LCD_RAM0 |= 0x00010000UL;
	//LCD_RAM0 |= 0x00020000UL;
	//LCD_RAM0 |= 0x00040000UL;		
	//LCD_RAM0 |= 0x00080000UL;          
	//
	//LCD_RAM0 |= 0x01000000UL;
	//LCD_RAM0 |= 0x02000000UL;
	//LCD_RAM0 |= 0x04000000UL;
	//LCD_RAM0 |= 0x08000000UL;
	
	////右一
	//LCD_RAM0 |= SEG_ra;         
	//LCD_RAM0 |= SEG_rb;         
	//LCD_RAM0 |= SEG_rc;         
	//LCD_RAM0 |= SEG_rd;        
	//LCD_RAM0 |= SEG_re;          
	//LCD_RAM0 |= SEG_rf;          
	//LCD_RAM0 |= SEG_rg;          
	//LCD_RAM0 |= SEG_rh;     //右1下面小点
	//
	////右二
	//LCD_RAM0 |= SEG_la;
	//LCD_RAM0 |= SEG_lb;
	//LCD_RAM0 |= SEG_lc;		
	//LCD_RAM0 |= SEG_ld;          
	//LCD_RAM0 |= SEG_le;
	//LCD_RAM0 |= SEG_lf;
	//LCD_RAM0 |= SEG_lg;
	//LCD_RAM0 |= SEG_lh;   //阀关  
	//
	////右三
	//LCD_RAM1 |= SEG_ra;         
	//LCD_RAM1 |= SEG_rb;         
	//LCD_RAM1 |= SEG_rc;         
	//LCD_RAM1 |= SEG_rd;        
	//LCD_RAM1 |= SEG_re;          
	//LCD_RAM1 |= SEG_rf;          
	//LCD_RAM1 |= SEG_rg;          
	//LCD_RAM1 |= SEG_rh;  //阀开   
	//
	////右四
	//LCD_RAM1 |= SEG_la;
	//LCD_RAM1 |= SEG_lb;
	//LCD_RAM1 |= SEG_lc;		
	//LCD_RAM1 |= SEG_ld;          
	//LCD_RAM1 |= SEG_le;
	//LCD_RAM1 |= SEG_lf;
	//LCD_RAM1 |= SEG_lg;
	//LCD_RAM1 |= SEG_lh;   //状态  
	//
	////右五                
	//LCD_RAM2 |= SEG_ra;         
	//LCD_RAM2 |= SEG_rb;         
	//LCD_RAM2 |= SEG_rc;         
	//LCD_RAM2 |= SEG_rd;        
	//LCD_RAM2 |= SEG_re;          
	//LCD_RAM2 |= SEG_rf;          
	//LCD_RAM2 |= SEG_rg;          
	//LCD_RAM2 |= SEG_rh;   //异常  
	//
	////右六
	//LCD_RAM2 |= SEG_la;
	//LCD_RAM2 |= SEG_lb;
	//LCD_RAM2 |= SEG_lc;		
	//LCD_RAM2 |= SEG_ld;          
	//LCD_RAM2 |= SEG_le;
	//LCD_RAM2 |= SEG_lf;
	//LCD_RAM2 |= SEG_lg;
	//LCD_RAM2 |= SEG_lh;   //累计 
	//
	////右七                
	//LCD_RAM3 |= SEG_ra;         
	//LCD_RAM3 |= SEG_rb;         
	//LCD_RAM3 |= SEG_rc;         
	//LCD_RAM3 |= SEG_rd;        
	//LCD_RAM3 |= SEG_re;          
	//LCD_RAM3 |= SEG_rf;          
	//LCD_RAM3 |= SEG_rg;          
	//LCD_RAM3 |= SEG_rh;   //剩余  
	//
	////
	//LCD_RAM3 |= SEG_la;      //左1中间小点
	//LCD_RAM3 |= SEG_lb;      //左1下面小点
	//LCD_RAM3 |= SEG_lc;		 //单价
	//LCD_RAM3 |= SEG_ld;      //左2下面小点    
	//LCD_RAM3 |= SEG_le;      //右3下面小点
	//LCD_RAM3 |= SEG_lf;      //左3下面小点
	//LCD_RAM3 |= SEG_lg;      //请
	//LCD_RAM3 |= SEG_lh;      //左3中间小点
	//
	////
	//LCD_RAM4 |= SEG_ra;      //右2中间小点   
	//LCD_RAM4 |= SEG_rb;      //右2下面小点   
	//LCD_RAM4 |= SEG_rc;      //购入   
	//LCD_RAM4 |= SEG_rd;      //元  
	//LCD_RAM4 |= SEG_re;      //”/“    
	//LCD_RAM4 |= SEG_rf;      //立方米    
	//LCD_RAM4 |= SEG_rg;      //电池标识    

	//------------------------------

	//DisLCD_purchase;        //购入
	//DisLCD_remain;           //剩余
	//DisLCD_total;           //累计
	//
	//DisLCD_please_buy;        //请充值
	//
	//DisLCD_please;                    //请
	//DisLCDOff_please;                  //请熄灭
	//
	//DisLCD_exchange_batt;     //换电池
	//DisLCDOff_exchange_batt;    //换电池熄灭
	//DisLCDXor_exchange_batt;     //换电池闪烁
	//
	//DisLCD_step_v;          //阶梯量 或者状态
	//DisLCD_unit_price;     //单价
	//
	//DisLCD_motor_open;      //阀开
	//DisLCDOff_motor_open;    //阀开熄灭
	//DisLCDXor_motor_open;     //阀开闪烁
	//
	//DisLCD_dot3;           //右边第3个小数点
	//DisLCD_dot2;           //右边第2个小数点
	//DisLCD_dot1;           //右边第2个小数点
	//
	//DisLCD_m3;             //立方米
	//DisLCDOff_m3;          //立方米熄灭
	//
	//DisLCD_per;            //每 “/ ”
	//DisLCD_yuan;           //元
	//DisLCD_false;          //异常
	//
	//DisLCD_motor_close;       //阀关
	//DisLCDOff_motor_close;     //阀关熄灭
	//DisLCDXor_motor_close;    //阀关闪烁
	//
	//DisLCD_minus;         //负号 “- ”，右边第7位。
    //#endif

    //显示第一位。
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM0 |= DigRight[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //2
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM0 |= DigLeft[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //3
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM1 |= DigRight[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //4
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM1 |= DigLeft[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //5
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM2 |= DigRight[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //6
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM2 |= DigLeft[digit];
    dis_len--;
    if(dis_len <= 0)
        return; 
    
    //7
    digit = lValue % 10;
    lValue = lValue / 10;
	LCD_RAM3 |= DigRight[digit];
    dis_len--;
    if(dis_len <= 0)
        return;    
    #endif
}

/****************************
Function:       
Description: ??μ±?μ???￡
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisplayDate(char y,char m,char d)
{
    unsigned long dis_value;
    unsigned long tmp;

    #if LCD_T10163A | LCD_784627D
    tmp = y;
    dis_value = tmp * 1000000;
    tmp = m;
    dis_value += tmp * 1000;
    tmp = d;
    dis_value += tmp;
    DisplayDec(dis_value,8); 
    
	//6
	LCD_RAM2 &= ~CHR_R_8;        //从右往左，第6位数，显示“-”
    LCD_RAM3 &= ~CHR_L_8;	
	LCD_RAM3 |= SEG_rg;
	
	//3
	LCD_RAM1 &= ~CHR_M_8;        //从右往左，第6位数，显示“-”
	LCD_RAM1 |= SEG_mg;
    #endif
    
    //-------------------
    #if LCD_785178 | LCD_391b 
    tmp = y;
    dis_value = tmp * 10000;
    tmp = m;
    dis_value += tmp * 100;
    tmp = d;
    dis_value += tmp;
    DisplayDec(dis_value,6); 
    
    DisLCD_dot2;
    DisLCD_dot4;
    #endif
}

/****************************
Function:       
Description: ??μ±?μ???￡
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisplayTime(char h,char m,char s)
{
    unsigned long dis_value;
    unsigned long tmp;

    #if LCD_T10163A | LCD_784627D
    tmp = h;
    dis_value = tmp * 1000000;
    tmp = m;
    dis_value += tmp * 1000;
    tmp = s;
    dis_value += tmp;
    DisplayDec(dis_value,8); 
    
	//6
	LCD_RAM2 &= ~CHR_R_8;        //从右往左，第6位数，显示“-”
    LCD_RAM3 &= ~CHR_L_8;	
	LCD_RAM3 |= SEG_rg;
	
	//3
	LCD_RAM1 &= ~CHR_M_8;        //从右往左，第6位数，显示“-”
	LCD_RAM1 |= SEG_mg;
    #endif
    
    //-------------------
    #if LCD_785178 | LCD_391b
    tmp = h;
    dis_value = tmp * 10000;
    tmp = m;
    dis_value += tmp * 100;
    tmp = s;
    dis_value += tmp;
    DisplayDec(dis_value,6); 
    
    DisLCD_dot2;
    DisLCD_dot2up;
    DisLCD_dot4;
    DisLCD_dot4up;
    #endif
}


/****************************
Function:       
Description: 显示当前所处的阶梯,以及本阶梯内的累计量。
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisplayStepAndStepTotalV(unsigned short s1,unsigned short s2,unsigned long stV)
{
    unsigned long step1;
    unsigned long step2;
    unsigned long stepTotalV;

	#if LCD_T10163A | LCD_784627D
    step1 = (unsigned long)s1;
    step2 = (unsigned long)s1;
    step2 += (unsigned long)s2;
    step1 *= 10;
    step2 *= 10;
    stepTotalV = stV; 
    
    DisplayDec(stepTotalV,2);
    
    
    stepTotalV = stV;    //前面为了显示做了处理，这里要从新导入。
    
    //根据当前所处的阶梯情况，显示“P1.”；“P2.”；“P3.”
    //DisLCD_Chr_P_l1;
	//8
	LCD_RAM3 = SEG_la + SEG_lb;
    LCD_RAM4 = SEG_re + SEG_rf + SEG_rg;      //右边第8位显示P

    if(stepTotalV <= step1)
    {
        //DisLCD_Chr_1_l2;
		//7
		LCD_RAM3 |= CHR_M_1;     //右边第7位显示1
    }
    else if(stepTotalV <= step2)
    {   
        //DisLCD_Chr_2_l2; 
		//7
		LCD_RAM3 |= CHR_M_2;     //右边第7位显示2
    }
    else
    {
        //DisLCD_Chr_3_l2;
		//7
		LCD_RAM3 |= CHR_M_3;     //右边第7位显示3
    }

	DisLCD_dot1;
    DisLCD_total;
    DisLCD_m3;
    #endif
    
    #if LCD_785178 | LCD_391b	
	step1 = (unsigned long)s1;
    step2 = (unsigned long)s1;
    step2 += (unsigned long)s2;
    step1 *= 10;
    step2 *= 10;
    stepTotalV = stV; 
    
    DisplayDec(stepTotalV,2);
    
    
    stepTotalV = stV;    //前面为了显示做了处理，这里要从新导入。
    
    //根据当前所处的阶梯情况，显示“P1.”；“P2.”；“P3.”
	//7
	LCD_RAM3 = SEG_ra + SEG_rb + SEG_re + SEG_rf + SEG_rg;    //从右往左第7位数显示“P”
    //
    if(stepTotalV <= step1)
    {
		//6
		LCD_RAM2 = CHR_L_1;   //从右往左第6位数显示“1”
    }
    else if(stepTotalV <= step2)
    {   
        //6
		LCD_RAM2 = CHR_L_2;   //从右往左第6位数显示“2”
    }
    else
    {
        //6
		LCD_RAM2 = CHR_L_3;   //从右往左第6位数显示“3”
    }
	DisLCD_dot5;   //从右往左第5个小数点
	DisLCD_dot1;
    DisLCD_total;
    DisLCD_m3;	
    #endif
}


/****************************
Function:       
Description: 显示阶梯量和阶梯单价。格式为：单价 SSS*PP.PP 元/m3
             当单价 > 99.99时，显示SSS*ppp.p
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisplayStepAndPrice(unsigned short stepV_,unsigned short price)
{
    unsigned long dis_value;
    unsigned long tmp;
    
    #if LCD_T10163A | LCD_784627D
    if(price < 1000)
    {   //单价小于10.00， 显示格式:   SSSS_p.pp
        tmp = (unsigned long)stepV_;
        dis_value = tmp * 10000;
        tmp = price;
        dis_value += tmp;
        DisplayDec(dis_value,8); 
        DisLCD_dot2;
    }
    else if(price < 10000)
    {   //单价小于100.00， 显示格式:   SSSS_pp.p   ;  分位被抛弃显示.   
        tmp = (unsigned long)stepV_;
        dis_value = tmp * 10000;
        tmp = price;
        tmp /= 10;    //清除"分"
        dis_value += tmp;
        DisplayDec(dis_value,8); 
        DisLCD_dot1;
    }
    else
    {   //单价 >= 100.00， 显示格式:   SSSS_ppp   ;  小数位被抛弃显示.   
        tmp = (unsigned long)stepV_;
        dis_value = tmp * 10000;
        tmp = price;
        tmp /= 100;    //清除"分"
        dis_value += tmp;
        DisplayDec(dis_value,8); 
    }
    
    //DisLCD_step_v;
    //DisLCD_unit_price;
    DisLCD_m3;
    DisLCD_per;
    DisLCD_yuan;
    
    //DisLCDOff_Chr_8_r4;
    //DisLCD_SEG_g_r4;
	//4
	LCD_RAM1 &= ~CHR_R_8;   //第4位数字显示“-”
    LCD_RAM2 &= ~CHR_L_8;	
	LCD_RAM2 |= SEG_rg;	    //经测试确认是SEG_rg!	
    #endif 
    
	
    #if LCD_785178 | LCD_391b
    if(price < 1000)
    {   //单价小于10.00， 显示格式:   p.pp'ssss ;
        tmp = (unsigned long)price;
        dis_value = tmp * 10000;
        dis_value += stepV_;
        DisplayDec(dis_value,8); 
        DisLCD_dot6;
    }
    else if(price < 10000)
    {   //单价小于100.00， 显示格式:   pp.p'ssss ;  分位被抛弃显示.   
        tmp = (unsigned long)price;
        tmp /= 10;    //清除"分"
        dis_value = tmp * 10000;
        dis_value += stepV_;
        DisplayDec(dis_value,8); 
        DisLCD_dot5;
    }
    else
    {   //单价 >= 100.00， 显示格式:   ppp'ssss   ;  小数位被抛弃显示.   
        tmp = (unsigned long)price;
        tmp /= 100;    
        dis_value = tmp * 10000;
        dis_value += stepV_;
        DisplayDec(dis_value,8);  
    }
    
    DisLCD_unit_price;
    DisLCD_m3;
    DisLCD_dot4up;
    #endif
}



/****************************
Function:       
Description: 显示软件的版本号。  
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisplaySoftVersion(char Ver)
{
    DisplayDec(Ver,2);
    DisLCD_Chr_U_r5;
    DisLCD_dot2;
}


/****************************
Function:       
Description: 显示软件的版本号和基表口径。  
Input:                           
Output:         
Return:         
Others:        "100-1.15" 表示口径100,版本U1.15
********************************/
void DisplaySoftVerAndCaliber(char Ver,char Diameter)
{
    unsigned long tmp = 0;
    tmp = Diameter;
    tmp *= 10000;
    tmp += Ver;
    DisplayDec(tmp,7);  
		
	#if LCD_T10163A | LCD_784627D		
	//8    
	LCD_RAM3 &= ~CHR_R_8;   //右边第8位显示" "
    LCD_RAM4 &= ~CHR_L_8;	
	
	//4
	LCD_RAM1 &= ~CHR_R_8;   //第4位数字显示“-”
    LCD_RAM2 &= ~CHR_L_8;	
	LCD_RAM2 |= SEG_rg;	    //经测试确认是SEG_rg!	
    #endif
	
    #if LCD_785178 | LCD_391b	
    //4
	LCD_RAM1 &= ~CHR_L_8;
	LCD_RAM1 |= SEG_lg;
    #endif

	DisLCD_dot2;	
}

/****************************
Function:       
Description: 显示rssi和cat1_processed  "异常 -23-__00"  
Input:                           
Output:         
Return:         
Others:    

<rssi>   整型。接收信号强度指示。 
    0   小于等于-113 dBm 
    1   -111 dBm 
    2~30  -109 ~ -53 dBm 
    31   大于等于-51 dBm 
    99   未知或不可测   
********************************/
void DisplayRssiCat1Processed(char rssi, char processed)
{
	unsigned long value;

    #if LCD_T10163A | LCD_784627D	
	
	//显示格式："异常 -23-__00"  //00前面空2位
	value = rssi;
	value *= 100000;
	value += processed;
    DisplayDec(value,8);
	//8
	LCD_RAM3 &= ~CHR_R_8;
    LCD_RAM4 &= ~CHR_L_8;		
	LCD_RAM4 |= SEG_rg;	    //经测试确认是SEG_rg!
	
	//5
	LCD_RAM2 &= ~CHR_M_8;
	LCD_RAM2 |= SEG_mg;

    //4
	LCD_RAM1 &= ~CHR_R_8;
    LCD_RAM2 &= ~CHR_L_8;	

	//3
	LCD_RAM1 &= ~CHR_M_8;
    #endif
	
    #if LCD_785178 | LCD_391b	
	
	//显示格式："异常 -23-_00"   //00前面空1位
	value = rssi;
	value *= 10000;
	value += processed;
    DisplayDec(value,7);
	
	//7
	LCD_RAM3 &= ~CHR_R_8;
	LCD_RAM3 |= SEG_rg;

    //4
	LCD_RAM1 &= ~CHR_L_8;
	LCD_RAM1 |= SEG_lg;

	//3
	LCD_RAM1 &= ~CHR_R_8;
    #endif
}

/****************************
Function:       
Description: 显示软件的版本号。  
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisUplink(void)   //示意数据上传。
{
    DisplayInit();
	
	DisLCD_SEG_g_r6;
    Delayms(125);
    DisLCD_SEG_g_r5;
    Delayms(125);
    DisLCD_SEG_g_r4;
    Delayms(125);
    DisLCD_SEG_g_r3;
    Delayms(125);
}

void DisChrUplink(void)   
{
	#if LCD_T10163A | LCD_784627D
	//#define DisLCD_SEG_g_r6        LCD_RAM3 |= SEG_rg     //右边第6个数字显示SEG_g
	//#define DisLCD_SEG_g_r5        LCD_RAM2 |= SEG_mg     //右边第5个数字显示SEG_g
	//#define DisLCD_SEG_g_r4        LCD_RAM2 |= SEG_rg     //右边第4个数字显示SEG_g
	//#define DisLCD_SEG_g_r3        LCD_RAM1 |= SEG_mg     //右边第3个数字显示SEG_g
	if((LCD_RAM3 & SEG_rg) && (LCD_RAM2 & SEG_mg) && (LCD_RAM2 & SEG_rg) && (LCD_RAM1 & SEG_mg))
	{
		DisplayInit();	
	}
	else if((LCD_RAM3 & SEG_rg) && (LCD_RAM2 & SEG_mg) && (LCD_RAM2 & SEG_rg))
	{
		DisplayInit();
		DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;
	}
	else if((LCD_RAM3 & SEG_rg) && (LCD_RAM2 & SEG_mg))
	{
		DisplayInit();
		DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
	}
	else if(LCD_RAM3 & SEG_rg)
	{
		DisplayInit();
		DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
	}
	else
	{
		DisplayInit();
		DisLCD_SEG_g_r6;		
	}
    #endif

    #if LCD_785178 | LCD_391b	
	//#define DisLCD_SEG_g_r6        LCD_RAM2 |= SEG_lg     //右边第6个数字显示SEG_g
	//#define DisLCD_SEG_g_r5        LCD_RAM2 |= SEG_rg     //右边第5个数字显示SEG_g
	//#define DisLCD_SEG_g_r4        LCD_RAM1 |= SEG_lg     //右边第4个数字显示SEG_g
	//#define DisLCD_SEG_g_r3        LCD_RAM1 |= SEG_rg     //右边第3个数字显示SEG_g	
	if((LCD_RAM2 & SEG_lg) && (LCD_RAM2 & SEG_rg) && (LCD_RAM1 & SEG_lg) && (LCD_RAM1 & SEG_rg))
	{
		DisplayInit();		
	}
	else if((LCD_RAM2 & SEG_lg) && (LCD_RAM2 & SEG_rg) && (LCD_RAM1 & SEG_lg))
	{
		DisplayInit();
		DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;
	}
	else if((LCD_RAM2 & SEG_lg) && (LCD_RAM2 & SEG_rg))
	{
		DisplayInit();
		DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
	}
	else if(LCD_RAM2 & SEG_lg)
	{
		DisplayInit();
		DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
	}
	else
	{
		DisplayInit();
		DisLCD_SEG_g_r6;		
	}
    #endif
}

void DisDownlink(void)   //示意数据下发，接输到应答
{
    DisplayInit();

	DisLCD_SEG_g_r3;
    Delayms(125);
	DisLCD_SEG_g_r4;
    Delayms(125);
	DisLCD_SEG_g_r5;
    Delayms(125);
	DisLCD_SEG_g_r6;
    Delayms(125);
}


void DisChrDownlink(void)   
{
	#if LCD_T10163A | LCD_784627D
	//#define DisLCD_SEG_g_r6        LCD_RAM3 |= SEG_rg     //右边第6个数字显示SEG_g
	//#define DisLCD_SEG_g_r5        LCD_RAM2 |= SEG_mg     //右边第5个数字显示SEG_g
	//#define DisLCD_SEG_g_r4        LCD_RAM2 |= SEG_rg     //右边第4个数字显示SEG_g
	//#define DisLCD_SEG_g_r3        LCD_RAM1 |= SEG_mg     //右边第3个数字显示SEG_g
	if((LCD_RAM3 & SEG_rg) && (LCD_RAM2 & SEG_mg) && (LCD_RAM2 & SEG_rg) && (LCD_RAM1 & SEG_mg))
	{
		DisplayInit();	
	}
	else if(/*(LCD_RAM3 & SEG_rg) && */ (LCD_RAM2 & SEG_mg) && (LCD_RAM2 & SEG_rg) && (LCD_RAM1 & SEG_mg))
	{
		DisplayInit();
		DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;
	}
	else if(/*(LCD_RAM3 & SEG_rg) && (LCD_RAM2 & SEG_mg) && */ (LCD_RAM2 & SEG_rg) && (LCD_RAM1 & SEG_mg))
	{
		DisplayInit();
		//DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;
	}
	else if(/*(LCD_RAM3 & SEG_rg) && (LCD_RAM2 & SEG_mg) && (LCD_RAM2 & SEG_rg) && */ (LCD_RAM1 & SEG_mg))
	{
		DisplayInit();
		//DisLCD_SEG_g_r6;
		//DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;
	}
	else
	{
		DisplayInit();
		//DisLCD_SEG_g_r6;
		//DisLCD_SEG_g_r5;
		//DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;		
	}
    #endif

    #if LCD_785178 | LCD_391b	
	//#define DisLCD_SEG_g_r6        LCD_RAM2 |= SEG_lg     //右边第6个数字显示SEG_g
	//#define DisLCD_SEG_g_r5        LCD_RAM2 |= SEG_rg     //右边第5个数字显示SEG_g
	//#define DisLCD_SEG_g_r4        LCD_RAM1 |= SEG_lg     //右边第4个数字显示SEG_g
	//#define DisLCD_SEG_g_r3        LCD_RAM1 |= SEG_rg     //右边第3个数字显示SEG_g	
	if((LCD_RAM2 & SEG_lg) && (LCD_RAM2 & SEG_rg) && (LCD_RAM1 & SEG_lg) && (LCD_RAM1 & SEG_rg))
	{
		DisplayInit();	
	}
	else if(/*(LCD_RAM2 & SEG_lg) && */ (LCD_RAM2 & SEG_rg) && (LCD_RAM1 & SEG_lg) && (LCD_RAM1 & SEG_rg))
	{
		DisplayInit();
		DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;
	}
	else if(/*(LCD_RAM2 & SEG_lg) && (LCD_RAM2 & SEG_rg) && */ (LCD_RAM1 & SEG_lg) && (LCD_RAM1 & SEG_rg))
	{
		DisplayInit();
		//DisLCD_SEG_g_r6;
		DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;
	}
	else if(/*(LCD_RAM2 & SEG_lg) && (LCD_RAM2 & SEG_rg) && (LCD_RAM1 & SEG_lg) && */ (LCD_RAM1 & SEG_rg))
	{
		DisplayInit();
		//DisLCD_SEG_g_r6;
		//DisLCD_SEG_g_r5;
		DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;
	}
	else
	{
		DisplayInit();
		//DisLCD_SEG_g_r6;
		//DisLCD_SEG_g_r5;
		//DisLCD_SEG_g_r4;
		DisLCD_SEG_g_r3;		
	}
    #endif
}

/****************************
Function:   DisOn_batt    
Description:   
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisOn_unit_price(void)
{
	#if LCD_T10163A
    //没有单价显示
    #endif
	
    #if LCD_784627D | LCD_785178 | LCD_391b
    DisLCD_unit_price;
    #endif
}

void DisOn_rssi_low(void)
{
	#if LCD_T10163A
	DisLCD_rssi_low;
    #endif	
}

void DisOn_rssi_middle(void)
{
	#if LCD_T10163A
	DisLCD_rssi_middle;
    #endif	
}

void DisOn_rssi_high(void)
{
	#if LCD_T10163A
	DisLCD_rssi_high;
    #endif	
}

void DisOn_purchase(void)
{
    DisLCDOff_please;          //LCD_785178和LCD_391b显示购入和请购入是组合在一起的，要确保显示购入的时候，”请“不显示。
    DisLCD_purchase;
}

void DisOn_remain(void)
{
    DisLCD_remain;
}

void DisOn_total(void)
{
    DisLCD_total;
}

void DisOn_please_buy(void)
{	
    #if LCD_T10163A | LCD_784627D
    DisLCD_please_buy;
    #endif

    #if LCD_785178 | LCD_391b
    DisLCD_please;
    DisLCD_purchase;
    #endif
}

void DisOn_open(void)
{
    DisLCDOff_motor_close;
    DisLCD_motor_open;
}

void DisOff_open(void)
{
    DisLCDOff_motor_open;
}

void DisOn_close(void)
{
    DisLCDOff_motor_open;
    DisLCD_motor_close;
}

void DisOff_close(void)
{
    DisLCDOff_motor_close;
}

void DisOn_dot1(void)
{
    DisLCD_dot1;
}

void DisOn_dot2(void)
{
    DisLCD_dot2;
}

//void DisOn_dot3(void)
//{
//    DisLCD_dot3;
//}

void DisOn_m3(void)
{
    DisLCD_m3;
}

void DisOff_m3(void)
{
    DisLCDOff_m3;
}

void DisOn_yuan(void)
{
    DisLCD_yuan;
}

void DisOn_false(void)
{
    DisLCD_false;
}

void DisOn_minus(void)
{   
    DisLCD_minus;    //负号 “- ”
}

/****************************
Function:  FlickerChrExchangeBatt     
Description: 换电池字符闪烁！  
Input:                           
Output:         
Return:         
Others:        
********************************/

void DisOn_batt(void)
{
    DisLCD_exchange_batt;
}

void DisOff_batt(void)
{
    DisLCDOff_exchange_batt;
}

void DisBlink_batt(void)                             
{
    DisLCDXor_exchange_batt;
}

void DisOn_per(void)
{
    DisLCD_per;
}

/****************************
Function:  DisChrSucc     
Description: 显示"SUCC"  
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisChrBusy(void)
{
    DisplayInit();
    
    #if LCD_T10163A | LCD_784627D
    DisLCD_Chr_b_r6;  
    DisLCD_Chr_U_r5;
    DisLCD_Chr_S_r4;
    DisLCD_Chr_y_r3;  
    #endif
	
    #if LCD_785178 | LCD_391b
	//6
	LCD_RAM2 |= SEG_lc + SEG_ld + SEG_le + SEG_lf + SEG_lg;     

	//5
	LCD_RAM2 |= SEG_rb + SEG_rc + SEG_rd + SEG_re + SEG_rf;
	
	//4
	LCD_RAM1 |= SEG_la + SEG_lc + SEG_ld + SEG_lf + SEG_lg;

	//3
	LCD_RAM1 |= SEG_rb + SEG_rc + SEG_rd + SEG_rf + SEG_rg;
    #endif  
}


/****************************
Function:  DisChrSucc     
Description: 显示"SUCC"  
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisChrLinking(void)
{
    DisplayInit();
    
    #if LCD_T10163A | LCD_784627D

	//7
	LCD_RAM3 |= SEG_md + SEG_me + SEG_mf;       //L

    //6
	//LCD_RAM2 |=                  
	LCD_RAM3 |= SEG_re;        //i

	//5
	LCD_RAM2 |= SEG_mc + SEG_me + SEG_mg;       //n
	
	//4
	//LCD_RAM1 |= SEG_lb; 
	LCD_RAM2 |= SEG_re + SEG_rf + SEG_rg;   //k
	
	//3
	LCD_RAM1 |= SEG_me;       //i
	
	//2
	LCD_RAM0 |= SEG_lc; 
	LCD_RAM1 |= SEG_re + SEG_rg;   //n
	
    //1
	LCD_RAM0 |= SEG_ma + SEG_mb + SEG_mc + SEG_md + SEG_mf + SEG_mg;       //g
    #endif
	
    #if LCD_785178 | LCD_391b
	
	//7
	LCD_RAM3 |= SEG_rd + SEG_re + SEG_rf;    //L

	//6
	LCD_RAM2 |= SEG_le;    //i    

	//5
	LCD_RAM2 |= SEG_rc + SEG_re + SEG_rg;    //n
	
	//4
	LCD_RAM1 |= SEG_lb + SEG_le + SEG_lf + SEG_lg;    //k

	//3
	LCD_RAM1 |= SEG_re;    //i

	//2
	LCD_RAM0 |= SEG_lc + SEG_le + SEG_lg;    //n
		
	//1
	LCD_RAM0 |= SEG_ra + SEG_rb + SEG_rc + SEG_rd + SEG_rf + SEG_rg;    //g
    #endif  
}





/****************************
Function:  DisChrSleep     
Description: 显示"SLEEP"  
Input:                           
Output:         
Return:         
Others:        
********************************/
//void DisChrSleep(void)
//{
//    DisplayInit();
//    
//    #if LCD_T10163A | LCD_784627D
//    //6
//	LCD_RAM2 |= SEG_la + SEG_lc;                 //S
//	LCD_RAM3 |= SEG_rd + SEG_rf + SEG_rg;
//
//	//5
//	LCD_RAM2 |= SEG_md + SEG_me + SEG_mf;       //L
//	
//	//4
//	LCD_RAM1 |= SEG_la; 
//	LCD_RAM2 |= SEG_rd + SEG_re + SEG_rf + SEG_rg;   //E
//	
//	//3
//	LCD_RAM1 |= SEG_ma + SEG_md + SEG_me + SEG_mf + SEG_mg;       //E
//	
//	//2
//	LCD_RAM0 |= SEG_la + SEG_lb; 
//	LCD_RAM1 |= SEG_re + SEG_rf + SEG_rg;   //P
//    #endif
//	
//    #if LCD_785178 | LCD_391b
//	//6
//	LCD_RAM2 |= SEG_la + SEG_lc + SEG_ld + SEG_lf + SEG_lg;    //S     
//
//	//5
//	LCD_RAM2 |= SEG_rd + SEG_re + SEG_rf;    //L
//	
//	//4
//	LCD_RAM1 |= SEG_la + SEG_ld + SEG_le + SEG_lf + SEG_lg;    //E
//
//	//3
//	LCD_RAM1 |= SEG_ra + SEG_rd + SEG_re + SEG_rf + SEG_rg;    //E
//
//	//2
//	LCD_RAM0 |= SEG_la + SEG_lb + SEG_le + SEG_lf + SEG_lg;    //P
//    #endif  
//}

/****************************
Function:  DisChrBLE     
Description: 显示"bLE"  
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisChrBLE(void)
{
    DisplayInit();
	
	#if LCD_T10163A | LCD_784627D
    DisLCD_Chr_b_r6;  
    DisLCD_Chr_L_r5;
    DisLCD_Chr_E_r4;
    #endif
	
	#if LCD_785178 | LCD_391b
	//5
	LCD_RAM2 |= SEG_rc + SEG_rd + SEG_re + SEG_rf + SEG_rg;        //从右往左，第5位，显示b
	
	//4
	LCD_RAM1 |= SEG_ld + SEG_le + SEG_lf;   //从右往左，第4位，显示L

	//3
	LCD_RAM1 |= SEG_ra + SEG_rd + SEG_re + SEG_rf + SEG_rg;   //从右往左，第3位，显示E
    #endif  
}

/****************************
Function:  DisChrBLE     
Description: 显示"bLE"  
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisChrUP(void)
{
    DisplayInit();
	
	#if LCD_T10163A | LCD_784627D
    DisLCD_Chr_U_r5;
    DisLCD_Chr_P_r4;
    #endif
	
	#if LCD_785178 | LCD_391b
	//5
	//LCD_RAM2 |= SEG_rc + SEG_rd + SEG_re + SEG_rf + SEG_rg;        //从右往左，第5位，显示b
	
	//4
	/////LCD_RAM1 |= SEG_ld + SEG_le + SEG_lf;   //从右往左，第4位，显示L

	//3
	//LCD_RAM1 |= SEG_ra + SEG_rd + SEG_re + SEG_rf + SEG_rg;   //从右往左，第3位，显示E
	DisLCD_Chr_U_r5;
    DisLCD_Chr_P_r4;
	
    #endif  
}

/****************************
Function:       
Description: 显示用到的字符。  
Input:                           
Output:         
Return:         
Others:        
********************************/
void DisUsedChr(void)
{
    DisLCD_purchase;
    DisLCD_remain;
    DisLCD_total;
    DisLCD_please_buy;
    DisLCD_exchange_batt;
    DisLCD_motor_open;
    DisLCD_motor_close;    
    DisLCD_m3;
    DisLCD_dot1;
    DisLCD_dot2;
    DisLCD_per;
    DisLCD_yuan;
    DisLCD_false;
}









