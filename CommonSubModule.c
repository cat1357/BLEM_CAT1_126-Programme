/*******************************
** 版权:   
** 文件名:
** 版本：
** 工作环境:
** 作者:      
** 生成日期:
** 功能:     Delayms函数以及蜂鸣器函数都要求较严格的时序，
             所以程序应该设置为不优化。
** 相关文件:
** 修改日志:  
*****************************/
#include "hc32l12x_reg.h"
#include "CommonSubModule.h"
#include "BLEM_Def.h"
#include <ctype.h>

/****************************
Function:   
Description:  延时函数，本函数在频率在4MHz前提下工作             
Input:        需要延时的毫秒数                          
Return:         
Others:        
********************************/
void Delayms(unsigned short n)
{
    unsigned short i;
    unsigned short j;
    for(i = 0;i < n;i++)
    {         
        for(j = 0;j <= 398;j++)      //398值是通过deepseek获得，n=1时：计算获得时间为1.00075 ms；n=1000时：约 998.25 ms			
        {
			__asm volatile ("NOP");
        }
    }         
}

/****************************
Function:   
Description:  通过SysTick实现ms延时，程序采用内部时钟，且主频为4M，如果非次参数，则需要从新匹配             
			 优先选择SysTick方案，它在精度、功耗、可维护性上全面优于软件循环。仅在对代码体积极度敏感（如Bootloader）且无需精确延时时，才考虑软件延时。
Input:                                  
Return:         
Others:        
********************************/
//void Delayms(unsigned short n)
//{
//    unsigned long ms;
//    
//    //SysTick->LOAD = 0xFFFFFF;
//	SYS_RVR = 0xFFFFFF;
//	
//	//ms = 0x1000000 - SystemCoreClock/1000;     //uint32_t SystemCoreClock = 4000000;		
//	ms = 0x1000000 - 4000000 / 1000;     //uint32_t SystemCoreClock = 4000000;
//
//    //SysTick->VAL  = 0;
//	SYS_CVR = 0;
//	
//    //SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk;
//	SYS_CSR = BIT0 + BIT2;   //BIT0使能 +BIT2 选择内核时钟（非外部晶振）
//    
//    while(n-- > 0)
//    {
//        //SysTick->VAL  = 0;
//		SYS_CVR = 0;
//		
//        //while(SysTick->VAL > ms)
//		while(SYS_CVR > ms)	
//        {
//            __asm volatile ("NOP");
//        }
//    }
//    
//    //SysTick->CTRL = (SysTick->CTRL & (~SysTick_CTRL_ENABLE_Msk));
//	SYS_CSR &= ~BIT0;   //BIT0使能
//}

/****************************
Function:   
Description:  通过SysTick实现ms延时，程序采用内部时钟，且主频为4M，如果非次参数，则需要从新匹配             
			 优先选择SysTick方案，它在精度、功耗、可维护性上全面优于软件循环。仅在对代码体积极度敏感（如Bootloader）且无需精确延时时，才考虑软件延时。
Input:                                  
Return:         
Others:        
********************************/

void Delayus(unsigned short n)
{
    unsigned long us;
    
    //SysTick->LOAD = 0xFFFFFF;
	SYS_RVR = 0xFFFFFF;
	
	//us = 0x1000000 - SystemCoreClock/1000;     //uint32_t SystemCoreClock = 4000000;		
	us = 0x1000000 - 4000000 / 1000000;     //uint32_t SystemCoreClock = 4000000;

    //SysTick->VAL  = 0;
	SYS_CVR = 0;
	
    //SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk;
	SYS_CSR = BIT0 + BIT2;   //BIT0使能 +BIT2 选择内核时钟（非外部晶振）
    
    while(n-- > 0)
    {
        //SysTick->VAL  = 0;
		SYS_CVR = 0;
		
        //while(SysTick->VAL > us)
		while(SYS_CVR > us)	
        {
            __asm volatile ("NOP");
        }
    }
    
    //SysTick->CTRL = (SysTick->CTRL & (~SysTick_CTRL_ENABLE_Msk));
	SYS_CSR &= ~BIT0;   //BIT0使能
}

/****************************
Function:  IsEqualArray   
Description:  判断数组是否相等,
Input:                      
Return:    相等返回1,不等返回0. 
Others:  
********************************/
char IsEqualArray(char* a1, char* a2, char len)
{
    char i;

    for(i = 0; i < len; i++)
    {
        if(*a1 != *a2)
        {
            return 0;
        }
        a1++; 
        a2++;
    }

    return 1;
}
/****************************
Function:     Copy
Description:   
Input:                       
Return:      
Others:     
********************************/
void Copy(char* src,char* dst, short len)
{
    char i;
    for(i = 0;i < len;i++)
    { 
        *dst = *src;
        src++;
        dst++;  
    }
} 

/****************************
Function:     Copy
Description:  有100个字节的长度限制 
Input:                       
Return:      
Others:     
********************************/
void CopyStr(char* src, char* dst)
{
    char i;
    for(i = 0;i < 100; i++)
    { 
        *dst = *src;
        if(*src == '\0')
            break;
        
        src++;
        dst++;         
    }
} 

/****************************
Function:   RunCalendar    
Description: 函数必须每秒钟被调用一次，润年的判断通过能否被4整除来确定，
             所以有效日期为2001 -- 2099年。                                     
Input:       在主调函数中，必须建立如下的结构（或数组），调用时传入最低位
             的指针。即如下：char* p = &year.                             
Return:         
Others:        
********************************/
/*------------
typedef struct 
{ 
    char year;       // *ptr[0]        //range: 0 -- 99
    char month;      // *ptr[1]
    char day;        // *ptr[2]
    char hour;       // *ptr[3]
    char minute;     // *ptr[4]
    char second;     // *ptr[5]           
}Calendar;  
----------------*/
void RunCalendar(char* p)
{
    char* ptr[6];
    char i;
    ptr[0] = p;
    for(i = 1;i < 6;i++)
    {
        ptr[i] = ptr[i - 1] + 1;
    }
   
    (*ptr[5])++;
    if(*ptr[5] >= 60)
    {
        *ptr[5] = 0;
        if(*ptr[4] >= 59)
        {
            *ptr[4] = 0;
            if(*ptr[3] >= 23)
            {
                *ptr[3] = 0;
                if(*ptr[1] == 2) 
                {   /*february*/                
                    /*能够被4整除就是润年*/
                    if((*ptr[0])%4 == 0)                   
                    {   /*leapyear*/
                        if(*ptr[2] >= 29)
                        {
                            *ptr[2] = 1;
                            (*ptr[1])++;
                        }
                        else
                        {
                            (*ptr[2])++;
                        }  
                    }
                    else
                    {
                        if(*ptr[2] >= 28)
                        {
                            *ptr[2] = 1;
                            (*ptr[1])++;
                        }
                        else
                        {
                            (*ptr[2])++;
                        }                  
                    }
                }
                else if((*ptr[1] == 4) || (*ptr[1] == 6) 
                || (*ptr[1] == 9) || (*ptr[1] == 11))
                {    /*4、6、9、11 months*/
                    if(*ptr[2] >= 30)
                    {
                        *ptr[2] = 1;
                        (*ptr[1])++;
                    }
                    else
                    {
                        (*ptr[2])++;
                    }                 
                }
                else
                {    /*1、3、5、7、8、10、12 months*/
                    if(*ptr[2] >= 31)
                    {
                        *ptr[2] = 1;
                        if(*ptr[1] == 12)
                        {
                            *ptr[1] = 1;
                            (*ptr[0])++;
                        }
                        else
                        {
                            (*ptr[1])++;
                        }
                    }
                    else
                    {
                        (*ptr[2])++;
                    }
                }         
            }
            else
            {
                (*ptr[3])++;     
            }    
        }
        else
        {
            (*ptr[4])++;    
        }
    }
    else
    {     
    }
}
/****************************
Function:   RunTestCalendar    
Description: 函数必须每秒钟被调用一次，润年的判断通过能否被4整除来确定，
             所以有效日期为2001 -- 2099年。                                     
Input:       在主调函数中，必须建立如下的结构（或数组），调用时传入最低位
             的指针。即如下：char* p = &year.                             
Return:         
Others:        
********************************/
/*------------
typedef struct 
{ 
    char year;       // *ptr[0]        //range: 0 -- 99
    char month;      // *ptr[1]
    char day;        // *ptr[2]
    char hour;       // *ptr[3]
    char minute;     // *ptr[4]
    char second;     // *ptr[5]           
}Calendar;  
----------------*/
void RunTestCalendar(char* p)  // 2*2*2 秒钟表示1天！
{
    char* ptr[6];
    char i;
    ptr[0] = p;
    for(i = 1;i < 6;i++)
    {
        ptr[i] = ptr[i - 1] + 1;
    }
   
    (*ptr[5])++;
    if(*ptr[5] >= 2)   //每两秒钟，进一分   
    {
        *ptr[5] = 0;
        if(*ptr[4] >= 1) //每两分钟，进1时
        {
            *ptr[4] = 0;
            if(*ptr[3] >= 1) //每两小时，进一天。
            {
                *ptr[3] = 0;
                if(*ptr[1] == 2) 
                {   /*february*/                
                    /*能够被4整除就是润年*/
                    if((*ptr[0])%4 == 0)                   
                    {   /*leapyear*/
                        if(*ptr[2] >= 29)
                        {
                            *ptr[2] = 1;
                            (*ptr[1])++;
                        }
                        else
                        {
                            (*ptr[2])++;
                        }  
                    }
                    else
                    {
                        if(*ptr[2] >= 28)
                        {
                            *ptr[2] = 1;
                            (*ptr[1])++;
                        }
                        else
                        {
                            (*ptr[2])++;
                        }                  
                    }
                }
                else if((*ptr[1] == 4) || (*ptr[1] == 6) 
                || (*ptr[1] == 9) || (*ptr[1] == 11))
                {    /*4、6、9、11 months*/
                    if(*ptr[2] >= 30)
                    {
                        *ptr[2] = 1;
                        (*ptr[1])++;
                    }
                    else
                    {
                        (*ptr[2])++;
                    }                 
                }
                else
                {    /*1、3、5、7、8、10、12 months*/
                    if(*ptr[2] >= 31)
                    {
                        *ptr[2] = 1;
                        if(*ptr[1] == 12)
                        {
                            *ptr[1] = 1;
                            (*ptr[0])++;
                        }
                        else
                        {
                            (*ptr[1])++;
                        }
                    }
                    else
                    {
                        (*ptr[2])++;
                    }
                }         
            }
            else
            {
                (*ptr[3])++;     
            }    
        }
        else
        {
            (*ptr[4])++;    
        }
    }
    else
    {     
    }
}
/****************************
Function: cal_crc      
Description: 
Input:  
Return:     
Others:        
********************************/
unsigned short CalCrc(char *ptr, unsigned short len) 
{
    unsigned short crc;
    char da;

    crc = 0;
    while(len--!=0)
    {
        da = (char)(crc / 256);            /* 以8位二进制数的形式暂存CRC的高8位 */
        crc <<= 8;                         /* 左移8位，相当于CRC的低8位乘以 */
        crc ^= crc_ta[da ^ *ptr];          /* 高8位和当前字节相加后再查表求CRC ，再加上以前的CRC */
        ptr++;
    }
    return(crc);
}
/****************************
Function:       
Description: 计算效验和函数   
Input:  头指针已及字的长度
Return: 效验和。        
Others:        
********************************/
char CountCheckSum(char* first_ptr, unsigned short word_len)
{
    char check_sum = 0;
    char* tmp_ptr;
    unsigned short i;
    tmp_ptr = first_ptr;
    for(i = 0;i < word_len;i++)
    {
        //check_sum += *tmp_ptr;   //累加和
        check_sum ^= *tmp_ptr;     //异或和
        tmp_ptr++;   
    }
    return check_sum;    
}

/****************************
Function:       
Description: 计算效验和函数   
Input:  头指针已及字的长度
Return: 效验和。        
Others:        
********************************/
unsigned short CountWordCheckSum(unsigned short* first_ptr,unsigned short word_len)
{
    unsigned short check_sum = 0;
    unsigned short* tmp_ptr;
    unsigned short i;
    tmp_ptr = first_ptr;
    for(i = 0;i < word_len;i++)
    {
        //check_sum += *tmp_ptr;   //累加和
        check_sum ^= *tmp_ptr;     //异或和
        tmp_ptr++;   
    }
    return check_sum;    
}


/****************************
Function: TEA加密算法 - 加密。      
Description:  来源于网络，感谢！
Input:        输入v[2],k[4];加密后的数据存储在v[0],v[1]中。
Return:     
Others:    http://www.cnblogs.com/heiyue/p/3309130.html    
********************************/
void encrypt(unsigned long *v, unsigned long *k) 
{
    unsigned long y=v[0], z=v[1], sum=0, i;         /* set up */
    unsigned long delta=0x9e3779b9;                 /* a key schedule constant */
    unsigned long a=k[0], b=k[1], c=k[2], d=k[3];   /* cache key */
    for (i=0; i < 32; i++) {                         /* basic cycle start */
        sum += delta;
        y += ((z<<4) + a) ^ (z + sum) ^ ((z>>5) + b);
        z += ((y<<4) + c) ^ (y + sum) ^ ((y>>5) + d); /* end cycle */
    }
    v[0]=y;
    v[1]=z;
}

/****************************
Function: tea      
Description: 
Input:       
Return:     
Others:        http://www.cnblogs.com/heiyue/p/3309130.html
********************************/
void decrypt(unsigned long *v, unsigned long *k) 
{
    unsigned long y=v[0], z=v[1], sum=0xC6EF3720, i; /* set up */
    unsigned long delta=0x9e3779b9;                  /* a key schedule constant */
    unsigned long a=k[0], b=k[1], c=k[2], d=k[3];    /* cache key */
    for(i=0; i<32; i++) {                             /* basic cycle start */
        z -= ((y<<4) + c) ^ (y + sum) ^ ((y>>5) + d);
        y -= ((z<<4) + a) ^ (z + sum) ^ ((z>>5) + b);
        sum -= delta;                                 /* end cycle */
    }
    v[0]=y;
    v[1]=z;
}

/****************************
Function: tea      
Description: tea加密函数,密码和数据都为8字节，接口后des兼容，不考虑ram，要求能相互替换。
Input:       为了和原来的des加密保持兼容，所以输入的密钥也是8字节，但实际的tea加密算法，数据是64bit，密钥是128bit，
             flg = 0解密，flg=1加密。
Return:     
Others:        
********************************/
void tea(unsigned char *source,unsigned char * dest,unsigned char * inkey, unsigned char flg)   
{   
    unsigned long v[2];
    unsigned long k[4];
    
    Copy((char*)(source + 0), (char*)&v[0], 4);
    Copy((char*)(source + 4), (char*)&v[1], 4);    

    Copy((char*)(inkey + 0), (char*)&k[0], 4);
    Copy((char*)(inkey + 4), (char*)&k[1], 4);
    Copy((char*)(inkey + 1), (char*)&k[2], 4);
    Copy((char*)(inkey + 3), (char*)&k[3], 4);    //起始字节不同。
    
    if(flg != 0)
        encrypt(&v[0],&k[0]);    
    else
        decrypt(&v[0],&k[0]);    
    
    Copy((char*)&v[0],(char*)(dest + 0), 4);
    Copy((char*)&v[1],(char*)(dest + 4), 4);
} 

/****************************
Function:       
Description: 对输入的字节从新排序。简单处理，仅操作2字节和4字节的实际情况。
Input:               
Return:     
Others:    
********************************/
void SwapByte(char* addr,  char len)
{
    char tmp[4] ;
    
    if(len == 2)
    {
        tmp[0] = *(addr + 0);
        tmp[1] = *(addr + 1); 
        
        *(addr + 0) = tmp[1];
        *(addr + 1) = tmp[0];
    }
    else if(len == 4)
    {
        tmp[0] = *(addr + 0);
        tmp[1] = *(addr + 1); 
        tmp[2] = *(addr + 2);
        tmp[3] = *(addr + 3); 
        
        *(addr + 0) = tmp[3];
        *(addr + 1) = tmp[2];
        *(addr + 2) = tmp[1];
        *(addr + 3) = tmp[0];
    }
}

/****************************
Function:       
Description: 字节流转换为十六进制字符串
Input:               
Return:     
Others:    来自网络，http://blog.csdn.net/qq387732471/article/details/7360988   
           感谢！
********************************/
void ByteToHexStr(char* source, char* dest, short sourceLen)
{
    short i;
    unsigned char highByte, lowByte;

    for (i = 0; i < sourceLen; i++)
    {
        highByte = source[i] >> 4;
        lowByte = source[i] & 0x0f ;


        highByte += 0x30;


        if (highByte > 0x39)
                dest[i * 2] = highByte + 0x07;
        else
                dest[i * 2] = highByte;


        lowByte += 0x30;
        if (lowByte > 0x39)
            dest[i * 2 + 1] = lowByte + 0x07;
        else
            dest[i * 2 + 1] = lowByte;
    }
    return ;
}

/****************************
Function:       
Description: Int型数据（2bye）转换成Hex字符串。
Input:               
Return:     
Others:    
********************************/
//void IntToHexStr(char* source, char* dest)
//{
//    char buf[2];
//    Copy(source,buf,2);
//    SwapByte(buf,2);
//    ByteToHexStr(buf,dest,2); 
//}

/****************************
Function:       
Description: Long型数据（4byte）转换成Hex字符串。
Input:               
Return:     
Others:    
********************************/
//void LongToHexStr(char* source, char* dest)
//{
//    char buf[4];
//    Copy(source,buf,4);
//    SwapByte(buf,4);
//    ByteToHexStr(buf,dest,4); 
//}

//字节流转换为十六进制字符串的另一种实现方式
//void Hex2Str( const char *sSrc,  char *sDest, short nSrcLen )
//{
//    short  i;
//    char szTmp[3];


//    for( i = 0; i < nSrcLen; i++ )
//    {
//        sprintf( szTmp, "%02X", (unsigned char) sSrc[i] );
//        memcpy( &sDest[i * 2], szTmp, 2 );
//    }
//    return ;
//}

/****************************
Function:       
Description: 十六进制字符串转换为字节流
Input:               
Return:     
Others:    来自网络，http://blog.csdn.net/qq387732471/article/details/7360988   
           感谢！
********************************/
void HexStrToByte(char* source, char* dest, short sourceLen)
{
    short i;
    unsigned char highByte, lowByte;
    
    for (i = 0; i < sourceLen; i += 2)
    {
        highByte = toupper(source[i]);         //  toupper是一个库函数,头文件,#include <ctype.h>
        lowByte  = toupper(source[i + 1]);     //  函数说明：若参数 c 为小写字母则将该对应的大写字母返回,若不须转换则将参数c 值返回。  

        if (highByte > 0x39)
            highByte -= 0x37;
        else
            highByte -= 0x30;


        if (lowByte > 0x39)
            lowByte -= 0x37;
        else
            lowByte -= 0x30;

        dest[i / 2] = (highByte << 4) | lowByte;
    }
    return ;
}

/****************************
Function:    find string in string, return the first start location or -1 if can not find      
Description: 字符串中查找字符串
Input:               
Return:     
Others:      来自网络
********************************/
short StringFind(const char *pSrc, const char *pDst)  
{  
    short i, j;  
    for (i=0; pSrc[i]!='\0'; i++)  
    {  
        if(pSrc[i]!=pDst[0])  
            continue;         
        j = 0;  
        while(pDst[j]!='\0' && pSrc[i+j]!='\0')  
        {  
            j++;  
            if(pDst[j]!=pSrc[i+j])  
            break;  
        }  
        if(pDst[j]=='\0')  
            return i;  
    }  
    return -1;  
}  

/****************************
Function: ConversionHex      
Description: 把BCD码转换成HEX码。
Input:  
Return:     
Others:        
********************************/
char ConversionHex(char srcBcd)
{
   char cal_high;
   char cal_low;
   char result;
   cal_high = srcBcd;
   cal_high = cal_high >> 4;
   cal_low = srcBcd;
   cal_low = cal_low & 0x0f;
   result = (cal_high * 10 + cal_low);
   return result;
}

/****************************
Function: ConvertToHex      
Description: 把BCD码转换成HEX码,逐个字节转换,主要用于表内时钟数据格式的转换.
Input:  
Return:     
Others:        
********************************/
void ConvertToHex(char* srcBcd, char* dstHex, char len)
{
   char* src;
   char* dst;
   
   src = srcBcd;
   dst = dstHex;
   
   for(char i = 0; i < len; i++)
   {
       *dst = ConversionHex(*src);
       src++;
       dst++;       
   }
}

/****************************
Function: ConversionBcd      
Description: 把HEX码转换成BCD码。
Input:  
Return:     
Others:        
********************************/
char ConversionBcd(char srcHex)
{
   char hex;
   char digit;
   
   digit = srcHex;   
   hex = digit % 10;
   
   digit = digit / 10;
   digit = digit << 4;
   hex |= digit;        //高半字.
   return hex;
}

/****************************
Function: ConvertToBcd      
Description: 把HEX码转换成BCD码,逐个字节转换,不考虑hex数据大于99不能转换的情况,主要用于表内时钟数据格式的转换.
Input:  
Return:     
Others:        
********************************/
void ConvertToBcd(char* srcHex, char* dstBcd, char len)
{
   char* src;
   char* dst;
   
   src = srcHex;
   dst = dstBcd;
   
   for(char i = 0; i < len; i++)
   {
       *dst = ConversionBcd(*src);
       src++;
       dst++;       
   }
}

/****************************
Function:     ReverseCopy
Description:  反向复制，从高位往低位复制。  
Input:                       
Return:      
Others:     
********************************/
void ReverseCopy(char* src,char* dst,char len)
{
    char i;
    char* rp;
    
    rp = src + len - 1;
    
    for(i = 0;i < len;i++)
    { 
        *dst = *rp;
        rp--;
        dst++;  
    }
} 

/****************************
Function: ConversionBcd      
Description: 把HEX码转换成BCD码。
             0xffffffffffffffff = 18 44 67 44 07 37 09 55 16 15
             最大可能有10byte.
Input:  
Return:     根据byteLen返回相应的字节长度,最大不能超过10.
Others:        
********************************/
void HexToBcd(unsigned long long hex_value, char* bcd, char byteLen)
{   
    unsigned long long hexV;
    char bcdV;
    char bcdDigit;       
    char* p;

    hexV = hex_value;
    p = bcd;
    
    for(char i = 0; i < byteLen; i++)
    {
        bcdV = 0;
        
        bcdDigit = hexV % 10;    
        bcdV = bcdDigit;         //低半字.
        hexV = hexV / 10;
        
        bcdDigit = hexV % 10;
        bcdDigit = bcdDigit << 4;
        bcdV |= bcdDigit;        //高半字.
        hexV = hexV / 10;
        
        *p = bcdV;
        p++;
    }
}
//short Mode(char* str)
//{
//    short m = 10;
//    short number = 0;
//    short n = 0;
//    short p = m;
//    short i = 0;
//    short j = 0;
//    j = strlen(str);
//    for (i = 0; i < j; i++)
//    {
//        number = (short)(str[i] - 48);
//        p = ((n = (p + number) % m) ? n : m) * 2 % (m + 1);
        //printf("good[%d]number[%d]\r\n", i, number);
//    }
//    if (p < 2)
//    {
//        p = 1 - p;
//    }
//    else
//    {
//        p = 11 - p;
//    }
//    return p;/*返回一个校验数字*/
//}

/****************************
Function: Mod11_10      
Description: 0xffffffffffffffff = 18 44 67 44 07 37 09 55 16 15
             对paraV,截取len位数(从低位算起),计算效验位.
Input:  
Return:      返回效验位.
Others:        
********************************/
char Mod11_10(unsigned long long paraV, char len)
{
    char m = 10;
    char number = 0;
    char n = 0;
    char p = m;
    char i = 0;
    unsigned long long value;   
    char digit[20];
    
    value = paraV;    
    for(i = 0; i < 20; i++)
    {
        digit[i] = value % 10;
        value /= 10;       
    }
    
    for (i = 0; i < len; i++)
    {
        number = digit[len - 1 - i];        
        p = ((n = (p + number) % m) ? n : m) * 2 % (m + 1);
    }
    
    if (p < 2)
    {
        p = 1 - p;
    }
    else
    {
        p = 11 - p;
    }
    return p;/*返回一个校验数字*/
}















