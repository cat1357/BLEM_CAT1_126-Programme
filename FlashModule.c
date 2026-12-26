/*       Flash模块子程序  LCDModule.c
**目的：统一格式，加快编程速度
        flash的读写，在各个产品中经常用到，
*/

#include "hc32l12x_reg.h"

/****************************
Function:       
Description: 擦除flash段，恢复到原始值0xffff。   
Input:       FlashAdd：要擦除的段的一个地址。                    
Output:         
Return:         
Others:        
********************************/     
void ClrFlashSeg(unsigned long FlashAdd)
{
	//6.3.1 页擦除（Sector Erase）
	//背景信息
	//页擦除每次可以擦除用户指定的一个页（Sector）。擦除操作完成后，页（Sector）内的数据均为0xFF。
	//如果该擦除操作是从Flash内执行，则CPU会停止取指，硬件自动等待该操作完成（FLASH_CR.BUSY变
	//为0）；如果该擦除操作是从RAM内执行，则CPU不会停止取指，用户软件应等待该操作完成
	//（FLASH_CR.BUSY 变为0）。
	//操作步骤
	
	__asm("CPSID I");    //关中断
	
	while(1)
	{
		//步骤1. 向FLASH_BYPASS 寄存器依次写入0x5A5A、0xA5A5，使能寄存器改写。
		FLASH_BYPASS = FLASHCR_UNLOCK_KEY1;
		FLASH_BYPASS = FLASHCR_UNLOCK_KEY2;
		//步骤2. 配置FLASH_CR.OP为2，设置Flash操作模式为Sector擦除。 		          
		FLASH_CR = FLASH_OP1 + DPSTB_EN;  //页擦除 + 低功耗模式
		//步骤3. 检查FLASH_CR.OP是否为2，如不为2则跳转到步骤1。
		if(((FLASH_CR & FLASH_OP1) == FLASH_OP1) && ((FLASH_CR & FLASH_OP0) == 0))
		{
			break;
		}
	}

	//根据地址算出对应的位置
	unsigned long s = FlashAdd;
	s /= 512;      //Sector
	s /= 4;        //SLOCK	
	unsigned long b = 0x00000001;
	b = b << s;    //往高位s位	

	while(1)
	{
		//步骤4. 向FLASH_BYPASS 寄存器依次写入0x5A5A、0xA5A5，使能寄存器改写。	
		FLASH_BYPASS = FLASHCR_UNLOCK_KEY1;
		FLASH_BYPASS = FLASHCR_UNLOCK_KEY2;
		//步骤5. 设置FLASH_SLOCKx相应的比特为1，去除该Sector的擦写保护。 	
		FLASH_SLOCK0 = b;
		//步骤6. 检查FLASH_SLOCKx相应的比特是否为1，如不为1则跳转到步骤4。 
		if(FLASH_SLOCK0 == b)
			break;
	}

	//步骤7. 对待擦除的Sector内的任意地址进行写入任意数据，触发Sector擦除。 
	//例：*（（ unsigned char *）0x00000200）= 0x00。 
	*((unsigned char*)FlashAdd)= 0x00;	
	
	//步骤8. 等待FLASH_CR.BUSY变为0，Sector擦除操作完成。
	while(FLASH_CR & FLASH_BUSY)
	{
        ;   //忙状态
	}	
	
	//步骤9. 如需擦除其它Sector，重复步骤4~步骤8。
	
	__asm("CPSIE I");   //开中断
}


/****************************
Function:       
Description: 读指定长度的flash中数据到Ram中。   
Input:       都为首指针                   
Output:         
Return:         
Others:        
********************************/
void ReadFlash(char *ram_add, char *flash_add, short length)
{
    short i;
    for(i = 0; i < length; i++)
    { 
        *ram_add = *flash_add;
        flash_add++;
        ram_add++;  
    }
} 

/****************************
Function:       
Description: 把指定长度的ram中数据写入到指定的flash中   
Input:       都为首指针                    
Output:         
Return:         
Others:        
********************************/   
void WriteFlash(char *ram_add, char *flash_add, short length)
{
	short i;
	
	__asm("CPSID I");    //关中断

	//Byte 写操作步骤如下： 
	while(1)
	{
		//步骤1. 向FLASH_BYPASS 寄存器依次写入0x5A5A、0xA5A5，使能寄存器改写。 
		FLASH_BYPASS = FLASHCR_UNLOCK_KEY1;
		FLASH_BYPASS = FLASHCR_UNLOCK_KEY2;
		//步骤2. 配置FLASH_CR.OP为1，设置Flash操作模式为写入。 
		FLASH_CR = FLASH_OP0 + DPSTB_EN;  //写 + 低功耗模式     
		
		//步骤3. 检查FLASH_CR.OP是否为1，如不为1则跳转到步骤1。
		if(((FLASH_CR & FLASH_OP1) == 0) && ((FLASH_CR & FLASH_OP0) == FLASH_OP0))
			break;
	}
	
	//根据地址算出对应的位置
	unsigned long s = (unsigned long)flash_add;
	s /= 512;      //Sector
	s /= 4;        //SLOCK	
	unsigned long b = 0x00000001;
	b = b << s;    //往高位s位	
    //
	while(1)
	{
		//步骤4. 向FLASH_BYPASS 寄存器依次写入0x5A5A、0xA5A5，使能寄存器改写。
		FLASH_BYPASS = FLASHCR_UNLOCK_KEY1;
		FLASH_BYPASS = FLASHCR_UNLOCK_KEY2;
		//步骤5. 设置FLASH_SLOCK相应的比特为1，去除擦写保护。
		FLASH_SLOCK0 = b;
		//步骤6. 检查FLASH_SLOCK相应的比特是否为1，如不为1则跳转到步骤4。
		if(FLASH_SLOCK0 == b)
			break;
	}

	//步骤7. 对待写入的目标地址进行Byte写操作，触发写入操作。
	//	   *((unsigned char *)0x00001231) = 0x5A
	//步骤8. 等待FLASH_CR.BUSY变为0，写入操作完成。
	//步骤9. 如需写Byte到其它地址，重复步骤7~步骤8。
    for(i = 0; i < length; i++)
    {	
        while(1)
        {
            if((FLASH_CR & FLASH_BUSY) == 0)
                break;
        }
		
		*((unsigned char*)flash_add)= *ram_add;
		flash_add++;
        ram_add++;  			
    }
	
	__asm("CPSIE I");   //开中断
} 
