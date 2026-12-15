/*********************************
overview:
1、这是一个针对SLE4442卡操作的子程序模块，
   使用前因该在头文件处被#include.
2、本文件包含3个接口程序
   1: void SLE4442_read(char card_addr,char* ram_addr,char len)
   2: void SLE4442_write(char* card_addr,char* ram_addr,char len)
   3: void SLE4442_PSC_verification(char psc1,char psc2,char psc3)
   其中，read & write是针对main memory.
                       from_25
                       05.09.10
***********************************/
#include "hc32l12x_reg.h"
#include "BLEM_Def.h"

/****************************
Function:     SLE4442_port_init()
Description:  初始化端口为输出低电平
Calls:        no
Called By:    SLE4442_reset
Input:        no
Output:       no
Return:       no
Others:
********************************/
void SLE4442_port_init(void)
{
    /*初始化端口为输出低电平*/
	//#if OPERATE_CARD_P
	//SLE4442_VCC_PxDIR &= ~SLE4442_VCC;     /*output L*/
	//SLE4442_VCC_PxBCLR |= SLE4442_VCC;     //位清0
	//
	//SLE4442_RST_PxDIR &= ~SLE4442_RST;     /*output L*/
	//SLE4442_RST_PxBCLR |= SLE4442_RST; 
	//
	//SLE4442_CLK_PxDIR &= ~SLE4442_CLK;     /*output L*/
	//SLE4442_CLK_PxBCLR |= SLE4442_CLK;
	//
	//SLE4442_I_O_PxDIR &= ~SLE4442_I_O;     /*output L*/
	//SLE4442_I_O_PxBCLR |= SLE4442_I_O;
	//#endif

	//对于HC32L126芯片，卡操作原始状态（不工作）保持为模拟输入
	#if OPERATE_CARD_P
	SLE4442_VCC_PxADS |= SLE4442_VCC;  //模拟端口     
	SLE4442_VCC_PxDIR |= SLE4442_VCC;  //输入  

	SLE4442_RST_PxADS |= SLE4442_RST;  //模拟端口 
	SLE4442_RST_PxDIR |= SLE4442_RST;  //输入

	SLE4442_CLK_PxADS |= SLE4442_CLK;  //模拟端口 
	SLE4442_CLK_PxDIR |= SLE4442_CLK;  //输入 

	SLE4442_I_O_PxADS |= SLE4442_I_O;  //模拟端口
	SLE4442_I_O_PxDIR |= SLE4442_I_O;  //输入  
	#endif
}


/****************************
Function:     delay_12_us()
              delay_24_us()
Description:  CLK时序的控制
Calls:        no
Called By:
Input:        no
Output:       no
Return:       no
Others:
********************************/
void delay_12_us(void)
{   /*cyc = 13,about 12.35us'*/

	//..............
//    _NOP();
//    _NOP();
//    _NOP();
//    _NOP();
//    _NOP();
//    _NOP();
	
	__asm volatile ("NOP");
	__asm volatile ("NOP");
	__asm volatile ("NOP");
	__asm volatile ("NOP");
	__asm volatile ("NOP");
	__asm volatile ("NOP");
}

void delay_24_us(void)
{
    delay_12_us();
    delay_12_us();
}

/****************************
Function:     SLE4442_reset()
Description:  Answer-to-Reset takes place according to
              ISO standard 7816-3(ATR).
Calls:        no
Called By:
Input:        no
Output:       no
Return:       no
Others:
********************************/
unsigned long SLE4442_reset(void)
{
    unsigned long reset_info = 0;
	
	#if OPERATE_CARD_P
	
	char j;
	
	//SLE4442_port_init();  //所有端口都为模拟，输入	

	//调整端口为数字端口
	SLE4442_VCC_PxADS &= ~SLE4442_VCC;      
	SLE4442_VCC_PxDIR &= ~SLE4442_VCC;    

	SLE4442_RST_PxADS &= ~SLE4442_RST;  
	SLE4442_RST_PxDIR &= ~SLE4442_RST;  

	SLE4442_CLK_PxADS &= ~SLE4442_CLK;  
	SLE4442_CLK_PxDIR &= ~SLE4442_CLK;  

	SLE4442_I_O_PxADS &= ~SLE4442_I_O;  
	SLE4442_I_O_PxDIR |= SLE4442_I_O;  //输入  

	/*开始时序*/
	SLE4442_VCC_PxBSET |= SLE4442_VCC;
	delay_12_us();
	
	SLE4442_RST_PxBSET |= SLE4442_RST;
	delay_12_us();
	
	SLE4442_CLK_PxBSET |= SLE4442_CLK;
	delay_12_us();
	delay_12_us();
	
	SLE4442_CLK_PxBCLR |= SLE4442_CLK;
	delay_12_us();
	
	SLE4442_RST_PxBCLR |= SLE4442_RST;
	delay_12_us();
	
	for(j = 0;j < 32;j++)
	{
		reset_info = reset_info >> 1;
		//SLE4442_RST_PxBSET |= SLE4442_CLK;
		SLE4442_CLK_PxBSET |= SLE4442_CLK;
		
		if(SLE4442_I_O_PxIN & SLE4442_I_O)
			reset_info = reset_info | 0x80000000;
		else
			reset_info = reset_info | 0;
		delay_12_us();
		delay_12_us();
		
		SLE4442_CLK_PxBCLR |= SLE4442_CLK;
		
		delay_12_us();
		delay_12_us();
	}
	
    #endif

    return reset_info;
}
/****************************
Function:     SLE4442_command()
Description:  After the Answer-to-Reset the chip
              waits for a command.
Calls:        no
Called By:
Input:        control:1、read main mem                 0x30
                      2、read protection mem           0x34
                      3、update main mem               0x38
                      4、write protection mem          0x3c
                      5、read security mem             0x31
                      6、update security mem           0x39
                      7、compare verification data     0x33
              address:card operation add
              data:   if writ card,the data is processing data
                      else read ,the data is no effect.
Output:       no
Return:       no
Others:
********************************/
void SLE4442_command(char control,char address,char data)
{
	#if OPERATE_CARD_P
    char j;
    char tx_buf[4] = {0,0,0,0,};
    unsigned long tx_value;
    tx_buf[0] = control;
    tx_buf[1] = address;
    tx_buf[2] = data;
    tx_value = (unsigned long)tx_buf[2];
    tx_value = tx_value << 8;
    tx_value = tx_value | ((unsigned long)tx_buf[1]);
    tx_value = tx_value << 8;
    tx_value = tx_value | ((unsigned long)tx_buf[0]);

    /*SLE4442_RST is low level*/
	SLE4442_I_O_PxDIR &= ~SLE4442_I_O;
    SLE4442_CLK_PxDIR &= ~SLE4442_CLK;     /*output h*/

	SLE4442_CLK_PxBCLR |= SLE4442_CLK;
	
	SLE4442_I_O_PxBSET |= SLE4442_I_O;
	
    delay_12_us();
	SLE4442_CLK_PxBSET |= SLE4442_CLK;
	
    /*开始时序*/
    delay_12_us();
	SLE4442_I_O_PxBCLR |= SLE4442_I_O;
	
    delay_12_us();
	SLE4442_CLK_PxBCLR |= SLE4442_CLK;
	
    delay_12_us();

    for(j = 0;j < 24;j++)
    {
        if(0x00000001 & tx_value)
			SLE4442_I_O_PxBSET |= SLE4442_I_O;
        else
			SLE4442_I_O_PxBCLR |= SLE4442_I_O;
		
        delay_12_us();
		SLE4442_CLK_PxBSET |= SLE4442_CLK;
		
        delay_24_us();
		SLE4442_CLK_PxBCLR |= SLE4442_CLK;
		
        delay_12_us();
        tx_value = tx_value >> 1;
    }
	
	SLE4442_I_O_PxBCLR |= SLE4442_I_O;
    delay_12_us();
	
	SLE4442_CLK_PxBSET |= SLE4442_CLK;
    delay_12_us();
	
	SLE4442_I_O_PxBSET |= SLE4442_I_O;
    #endif
}

/****************************
Function:     SLE4442_outgoing()
Description:  ic卡中输出数据，
Calls:        no
Called By:
Input:
              first_ram_add: 卡上首数据保存到ram中的地址
              valid_len:      读取的字节长度
              clk_cyc:        总共的时钟周期，有两种可能
                              1、如果是read main mem 则clk_cyc = 0x100 - address;
                                 (调用SLE4442_outgoing前，SLE4442_command中的address.)
                              2、如果是read security mem 则clk_cyc = 32.
Output:       no
Return:       no
Others:
********************************/
void SLE4442_outgoing(char* first_ram_add,char valid_len,char clk_cyc)
{
	#if OPERATE_CARD_P
    char outgoing_data = 0;
    char bit_cnt = 0;
	SLE4442_CLK_PxBCLR |= SLE4442_CLK;
	
	SLE4442_I_O_PxDIR |= SLE4442_I_O;

    for(;clk_cyc > 0;clk_cyc--)
    {
        for(;;)
        {
			SLE4442_CLK_PxBCLR |= SLE4442_CLK;
            delay_24_us();
			
            if(SLE4442_I_O_PxIN & SLE4442_I_O)
                outgoing_data = outgoing_data | 0x80;
            else
                outgoing_data = outgoing_data | 0x00;
			
			SLE4442_CLK_PxBSET |= SLE4442_CLK;
            delay_24_us();
            bit_cnt++;
            if(bit_cnt >= 8)
                break;
            else
                outgoing_data = outgoing_data >> 1;
        }
        if(valid_len > 0)
        {   /*取出需要读取的数据，存入对应地址*/
            *first_ram_add = outgoing_data;
            first_ram_add++;
            valid_len--;
        }
        outgoing_data = 0;
        bit_cnt = 0;
    }
	
	SLE4442_CLK_PxBCLR |= SLE4442_CLK;
    #endif
}

/****************************
Function:     SLE4442_processing()
Description:  对ic卡进行数据写入。产生一个时序供使用
Calls:        no
Called By:
Input:             
Output:       no
Return:       no
Others:
********************************/
void SLE4442_processing(void)
{
	#if OPERATE_CARD_P
    #define CLK_CYC    254
    short bit_cnt = 0;
	SLE4442_CLK_PxBCLR |= SLE4442_CLK;
	
	SLE4442_I_O_PxBCLR |= SLE4442_I_O;
	
	SLE4442_I_O_PxDIR &= ~SLE4442_I_O;
    
    for(bit_cnt = 0;bit_cnt < CLK_CYC;bit_cnt++)
    {
        delay_24_us();
		SLE4442_CLK_PxBSET |= SLE4442_CLK;
		
        delay_24_us();
		SLE4442_CLK_PxBCLR |= SLE4442_CLK;		
    }
	
	SLE4442_I_O_PxBSET |= SLE4442_I_O;
    #endif
}

/****************************
Function:     SLE4442_processing()
Description:  对ic卡进行数据写入。产生一个时序供使用
Calls:        no
Called By:
Input:             
Output:       no
Return:       no
Others:
********************************/
//void SLE4442_break(void)
//{
//    SLE4442_RST_PxOUT |= SLE4442_RST;
//    delay_12_us();
//    SLE4442_I_O_PxOUT |= SLE4442_I_O;
//    delay_12_us();
//    SLE4442_RST_PxOUT &= ~SLE4442_RST;
//}

/****************************
Function:     SLE4442_processing()
Description:  对ic卡进行数据写入。产生一个时序供使用
Calls:        no
Called By:
Input:             
Output:       no
Return:       no
Others:
********************************/
char SLE4442_PSC_verification(char psc1,char psc2,char psc3)
{
    #define READ_SCRTY    0x31
    #define UPDATE_SCRTY  0x39
    #define COMPARE_PSC   0x33
    #define NO_EFFECT     0x00
    char security_mem[4] = {0};
    //SLE4442_reset();
    SLE4442_command(READ_SCRTY,NO_EFFECT,NO_EFFECT);/*read security memory*/
    SLE4442_outgoing(&security_mem[0],4,4);
    
    //卡错误计数器有效值判断.
    //if(security_mem[0] > 7)
    //    return 0;
    if((security_mem[0] != 7) && (security_mem[0] != 6) && (security_mem[0] != 4))
    {
        return 0;
    }

    /*write one bit of "EC" to 0*/
    if(security_mem[0] & 0x01)
        security_mem[0] &= ~0x01;
    else if(security_mem[0] & 0x02)
        security_mem[0] &= ~0x02;
    else if(security_mem[0] & 0x04)
        security_mem[0] &= ~0x04;
    else
        return 0;

    SLE4442_command(UPDATE_SCRTY,0x00,security_mem[0]);  /*update security memory*/
    SLE4442_processing();
 
    SLE4442_command(COMPARE_PSC,0x01,psc1);      /*compare psc1*/
    SLE4442_processing();
 
    SLE4442_command(COMPARE_PSC,0x02,psc2);      /*compare psc2*/
    SLE4442_processing();

    SLE4442_command(COMPARE_PSC,0x03,psc3);      /*compare psc3*/
    SLE4442_processing();
    
    SLE4442_command(UPDATE_SCRTY,0x00,0xff);    /*update security memory*/  
    SLE4442_processing();

    SLE4442_command(READ_SCRTY,NO_EFFECT,NO_EFFECT);/*read security memory*/
    SLE4442_outgoing(&security_mem[0],4,4);
    if((security_mem[0] & 0x07) != 0x07)
        return 0;
    else
        return 1;
}


/****************************
Function:     SLE4442_processing()
Description:  对ic卡进行数据写入。产生一个时序供使用
Calls:        no
Called By:
Input:             
Output:       no
Return:       no
Others:
********************************/
void SLE4442_read(char card_addr,char* ram_addr,char len)
{
    #define READ_MAIN_MEM    0x30
    #define NO_EFFECT        0x00
    //SLE4442_reset();
    SLE4442_command(READ_MAIN_MEM,card_addr,NO_EFFECT);
    SLE4442_outgoing(ram_addr,len,0x100-card_addr);
    //SLE4442_port_init();   
}

/****************************
Function:     SLE4442_processing()
Description:  对ic卡进行数据写入。产生一个时序供使用
Calls:        no
Called By:
Input:             
Output:       no
Return:       no
Others:
********************************/
void SLE4442_write(char card_addr,char* ram_addr,char len)
{
    #define UPDATE_MAIN_MEM    0x38
    char tmp_card_add;
    char* tmp_ram_add;
    char tmp_len;
    //SLE4442_reset();
    tmp_card_add = card_addr;
    tmp_ram_add = ram_addr;
    tmp_len = len;

    /*对应地址数据写入*/
    for(;tmp_len > 0;tmp_len--)
    {
        SLE4442_command(UPDATE_MAIN_MEM,tmp_card_add,*tmp_ram_add);    
        SLE4442_processing();
        tmp_card_add++;
        tmp_ram_add++;
    }
    //SLE4442_port_init(); 
}


