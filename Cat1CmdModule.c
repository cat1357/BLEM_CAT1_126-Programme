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
#include "string.h"
#include "stdio.h"
#include "stdlib.h"
#include "BLEM_Def.h"

extern void Copy(char* src,char* dst, short len);
extern short StringFind(const char *pSrc, const char *pDst);

/****************************
Function:  get_decimal 
Description: 获取指定偏移前面的十进制数,数据范围为[0,99]
Input:               
Return:     从输入的字串(如: +CSQ: 9,0)中找到首个","在此","前有个范围为[0,99]的两位数,本接口提取出该数
Others:        
********************************/
char get_decimal(char* uartBuf, unsigned short offset)
{
    char* uartbuf;
    char value;
    uartbuf = uartBuf;
  
    if(*(uartbuf + offset - 2) < '0' || *(uartbuf + offset - 2) > '9')   //前面十位数位置不是0-9之间的数字.
    {   //
        value = *(uartbuf + offset - 1) - 0x30;   
    }
    else
    {   
        value = *(uartbuf + offset - 2) - 0x30;
        value *= 10;
        value += *(uartbuf + offset - 1) - 0x30;           
    }
        
    return value;
}

/****************************
Function:   
Description: 
Input:               
Return:   获取收到数据的长度  
Others:     
 +LIPRD:<socket>,<ip_addr>,<port>,<length>,<data>,<remaining_length>
               0,        1,     2,       3,     4,
 +LIPRD: 0,218.244.147.222,1025,24,00112233445566778899AABB,0
********************************/
//void CollatingLIPRD(char* uartBuf, char* length, char* dataOffset)
//{  
//    
//    unsigned short offset0,offset1,offset2,offset3; 
//    
//    offset0 = strcspn(uartBuf, ",");                             //第0个","地址   
//    
//    offset1 = strcspn(uartBuf + offset0 + 1, ",");               //从第0个","地址起始计算首","地址； 即第1个","地址  
//    offset1 += offset0 + 1;
//    
//    offset2 = strcspn(uartBuf + offset1 + 1, ",");              //从第1个","地址起始计算首个","地址；即第2个","地址  
//    offset2 += offset1 + 1;
//    
//    offset3 = strcspn(uartBuf + offset2 + 1, ",");              //从第2个","地址起始计算首个","地址；即第3个","地址  
//    offset3 += offset2 + 1;
//              
//    *length = (*(uartBuf + offset3) == '\0') ? 0 : get_decimal(uartBuf, offset3);   // 值为'\0',表示未找到"," ；未找到的情况返回长度为0    
//    *dataOffset = offset3 + 1;   //数据项的起始地址
//}

/****************************
Function:   
Description: 
Input:               
Return:   获取收到数据的长度  
Others:     
 +LIPRD:<socket>,<ip_addr>,<port>,<length>,<data>,<remaining_length>
               0,        1,     2,       3,     4,
 +LIPRD: 0,218.244.147.222,1025,24,00112233445566778899AABB,0

[2025-03-02_22:17:41]+QIRD: 4
[2025-03-02_22:17:41]0000

[2025-03-02_22:17:41]OK



********************************/
void CollatingQIRD(char* uartBuf, char* length, char* dataOffset)
{  
	int offsetSTR;
	unsigned int offset0,offset1,offset2;
	
	*length = 0;  //需要初始化该值，避免无效数据干扰
	
	offsetSTR = StringFind(uartBuf,"+MIPRD:");     //找到"+MIPRD:" 模块对应ML307R
	if(offsetSTR > 0)
	{
		 //[2025-05-25_20:54:40]+MIPRD: 0,0,4,0000		
		offset0 = strcspn(uartBuf + offsetSTR + 1, ",");    //
		offset0 += offsetSTR + 1;                           // offset0为"+MIPRD:"后的首个","的偏移地址
		
		offset1 = strcspn(uartBuf + offset0 + 1, ",");      //从第0个","地址起始计算首","地址； 即第1个","地址  
		offset1 += offset0 + 1;
		
		offset2 = strcspn(uartBuf + offset1 + 1, ",");      //从第1个","地址起始计算首个","地址；即第2个","地址  
		offset2 += offset1 + 1;
		
		*length = (*(uartBuf + offset2) == '\0') ? 0 : get_decimal(uartBuf, offset2);   // 值为'\0',表示未找到"," ；未找到的情况返回长度为0    
		*dataOffset = offset2 + 1;   
		return;
	}

    offsetSTR = StringFind(uartBuf,"+QIRD:");      //找到"+QIRD:" 模块对应NT26，HM609A
	if(offsetSTR > 0)
	{	
		//[2025-03-02_22:17:41]+QIRD: 4
		//[2025-03-02_22:17:41]0000
		//
		//[2025-03-02_22:17:41]OK

		offset0 = strcspn(uartBuf + offsetSTR + 1, "\r");    // "\r"（Carriage Return，回车符）		
		offset0 += offsetSTR + 1;                            // offset0为"+QIRD:"后的首个"\r"的偏移地址
		
		*length = (*(uartBuf + offset0) == '\0') ? 0 : get_decimal(uartBuf, offset0);   // 值为'\0',表示未找到"\r" ；未找到的情况返回长度为0    
		*dataOffset = offset0 + 2;   //数据项的起始地址为'\r';'\n'后的地址，所以+2		
		return;
	}	
}

/****************************
Function:   CollatingCSQ
Description: AT+CSQ执行后，收到strstr(UartBuf,"OK\r")，此时调用该函数，整理数据。
Input:               
Return:     指令返回示例: +CSQ:19,0
Others:        
********************************/
void CollatingCSQ(char* uartBuf, char* rssi)
{
    unsigned short offset; 
    
    offset = strcspn(uartBuf, ",");         //首个","地址   
    if(*(uartBuf + offset) == '\0')        // 值为'\0',表示未找到","
    {
        *rssi = 99;  // 0 -113dBm 及以下; 1 -111dBm ; 2…30 -109…-53 dBm ; 31 -51 dBm 及以上; 99 未知或未检测
    }
    else
    {
        *rssi = get_decimal(uartBuf, offset);
    }
}

/****************************
Function:   AT+CCLK?执行后，收到strstr(UartBuf,"OK\r")，此时调用该函数，整理数据。
Description: 
Input:               
Return:     
Others:        
********************************/
/**
 * 判断是否是闰年
 */
int is_leap_year(char year_2digits) {
    int full_year = 2000 + year_2digits;
    return (full_year % 4 == 0 && full_year % 100 != 0) || (full_year % 400 == 0);
}

/**
 * 获取指定月份的天数
 */
int get_days_in_month(char year_2digits, char month) {
    switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return is_leap_year(year_2digits) ? 29 : 28;
        default:
            return 0;
    }
}

/**
 * 验证日期是否有效
 */
int is_valid_date(char year, char month, char day) {
    if (month < 1 || month > 12) return 0;
    if (day < 1) return 0;
    
    int max_days = get_days_in_month(year, month);
    return day <= max_days;
}

/**
 * 验证完整的日期时间
 */
int is_valid_datetime(
    char year, char month, char day,
    char hour, char minute, char second
) {
    if (!is_valid_date(year, month, day)) return 0;
    if (hour > 23) return 0;
    if (minute > 59) return 0;
    if (second > 59) return 0;
    return 1;
}

void CollatingCalendar(char* uartBuf, char* year, char* month, char* day, char* hour, char* minute, char* second)
{
	unsigned short offset0,offset1,offset2,offset3,offset4,offset5; 	
	char utc_year,utc_month,utc_day,utc_hour,utc_minute,utc_second;

	//[2026-01-26_10:41:32]+CCLK: "26/01/26,02:41:33+32"    //ML307R
	//[2026-01-26_10:43:01]+CCLK: "26/01/26,02:43:01+32"    //HM609A
	offset0 = strcspn(uartBuf, "/");                             //首个"/"地址 ，即 year 后的"/"

    offset1 = strcspn(uartBuf + offset0 + 1, "/");               //从第0个"/"地址起始计算首"/"地址； 即第1个"/"地址  
    offset1 += offset0 + 1;                                      //month后面的"/"
    
    offset2 = strcspn(uartBuf + offset1 + 1, ",");               //从第1个"/"地址起始计算首个","地址；即第1个","地址  
    offset2 += offset1 + 1;                                      //day后面的","
    
	offset3 = strcspn(uartBuf + offset2 + 1, ":");               //从第2个","地址起始计算首个","地址；即第3个","地址  
    offset3 += offset2 + 1;                                      //hour后面的":"
    
	offset4 = strcspn(uartBuf + offset3 + 1, ":");               //从第3个","地址起始计算首个","地址；即第4个","地址  
    offset4 += offset3 + 1;                                      //minute后面的":"
    
    offset5 = strcspn(uartBuf + offset4 + 1, "+");               //从第4个","地址起始计算首个","地址；即第5个","地址  
    offset5 += offset4 + 1;

	if(*(uartBuf + offset0) != '\0' 
	&& *(uartBuf + offset1) != '\0' 
	&& *(uartBuf + offset2) != '\0' 
	&& *(uartBuf + offset3) != '\0' 
	&& *(uartBuf + offset4) != '\0' 
	&& *(uartBuf + offset5) != '\0')
	{
		utc_year = get_decimal(uartBuf, offset0);
		utc_month = get_decimal(uartBuf, offset1);
		utc_day = get_decimal(uartBuf, offset2);
		utc_hour = get_decimal(uartBuf, offset3);
		utc_minute = get_decimal(uartBuf, offset4);
		utc_second = get_decimal(uartBuf, offset5);	
		
		#if DEBUG    //测试不同时间点
		//utc_hour = 20;        //20:00	04:00（第二天）	需要跨天
		//utc_hour = 23;        //23:00	07:00（第二天）	需要跨天		
		//utc_month = 12;         //12-31 20:00	01-01 04:00	需要跨年
		//utc_day = 31;
		//utc_hour = 20;	
		//utc_year = 28;
		//utc_month = 01;         
		//utc_day = 31;
		//utc_hour = 23 - 8;
		//utc_minute = 50;
		//utc_second = 0;
		#endif
		
		//从模组中获取到的时间是UTC时间，要转换成北京时间
		//北京时间 = UTC + 8小时
		// 1. 验证输入UTC时间
		if (!is_valid_datetime(utc_year, utc_month, utc_day, utc_hour, utc_minute, utc_second)) 
		{
			return;
		}
		
		// 2. 直接加上8小时
		int local_hour = utc_hour + 8;
		int day_offset = 0;
		
		// 3. 处理小时跨天
		if (local_hour >= 24) 
		{
			local_hour -= 24;
			day_offset = 1;
		}
		
		// 4. 计算本地日期
		int local_day_temp = utc_day + day_offset;
		int local_month_temp = utc_month;
		int local_year_temp = utc_year;
		
		// 5. 获取当前月份的实际天数
		int days_in_current_month = get_days_in_month(utc_year, utc_month);
		
		// 6. 检查是否需要跨月
		if (local_day_temp > days_in_current_month)
		{
			local_day_temp -= days_in_current_month;
			local_month_temp++;
			
			if (local_month_temp > 12) 
			{
				local_month_temp = 1;
				local_year_temp++;
				if (local_year_temp > 99) 
				{
					local_year_temp = 0;
				}
			}
			
			// 再次检查：跨月后的日期是否有效
			if (!is_valid_date(local_year_temp, local_month_temp, local_day_temp)) 
			{
				return;
			}
		}
		
		// 7. 设置输出
		*year = local_year_temp;
		*month = local_month_temp;
		*day = local_day_temp;
		*hour = local_hour;
		*minute = utc_minute;
		*second = utc_second;
	}
}

/****************************
Function:   AT+NMGR执行后，收到strstr(UartBuf,"OK\r")，此时调用该函数，整理数据。
Description: 
Input:               
Return:   获取收到数据的长度   [2023-08-29_15:44:45]2,0000
Others:        
********************************/
void CollatingNMGR(char* uartBuf, short* length)
{
    unsigned short offset; 
    
    offset = strcspn(uartBuf, ",");         //首个","地址   
    if(*(uartBuf + offset) == '\0')         // 值为'\0',表示未找到","
    {
        *length = 0;  //
    }
    else
    {
        *length = get_decimal(uartBuf, offset);
    }   
}

/****************************
Function:   AT+LIPSTATE?执行后，收到strstr(UartBuf,"OK\r")，此时调用该函数，整理数据。
Description: 
Input:               
Return:   
Others: 
      //+LIPSTATE: 0,UDP,218.244.147.222,1025,10012,2,0
      //OK
      //+LIPSTATE: <socket>,<service_type>,<host>,<remote_port>,<local_port>，<socket_state>,<access_mode>
                          0,             1,     2,            3,           4,              5,

********************************/
void CollatingLIPSTATE_(char* uartBuf, char* socket, char* socket_state)
{
    unsigned short offset0,offset1,offset2,offset3,offset4,offset5; 
    
    offset0 = strcspn(uartBuf, ",");                             //第0个","地址   
    
    offset1 = strcspn(uartBuf + offset0 + 1, ",");               //从第0个","地址起始计算首","地址； 即第1个","地址  
    offset1 += offset0 + 1;
    
    offset2 = strcspn(uartBuf + offset1 + 1, ",");              //从第1个","地址起始计算首个","地址；即第2个","地址  
    offset2 += offset1 + 1;
    
    offset3 = strcspn(uartBuf + offset2 + 1, ",");              //从第2个","地址起始计算首个","地址；即第3个","地址  
    offset3 += offset2 + 1;
    
    offset4 = strcspn(uartBuf + offset3 + 1, ",");              //从第3个","地址起始计算首个","地址；即第4个","地址  
    offset4 += offset3 + 1;
    
    offset5 = strcspn(uartBuf + offset4 + 1, ",");              //从第4个","地址起始计算首个","地址；即第5个","地址  
    offset5 += offset4 + 1;

    *socket = (*(uartBuf + offset0) == '\0') ? 0xff : get_decimal(uartBuf, offset0);       // 值为'\0',表示未找到","   即使长度大于2位数,取2位也不会有影响.            
    *socket_state = (*(uartBuf + offset5) == '\0') ? 0xff : get_decimal(uartBuf, offset5);     
}


/****************************
Function:   AT+QISTATE?执行后，收到strstr(UartBuf,"OK\r")，此时调用该函数，整理数据。
Description: 
Input:               
Return:   
Others: 

[2025-03-02_19:10:03]+QISTATE: 0,"UDP","218.244.147.222",1025,0,2,1,0,0,"uart1"             //HH

[2025-03-02_19:12:01]+QISTATE: 0,"UDP","218.244.147.222",1025,10001,2,1,0,0,"usbmodem"      //LSD
							   0,    1,                2,   3,    4,5,

********************************/
void CollatingQISTATE_(char* uartBuf, char* socket_state)
{
    unsigned short offset0,offset1,offset2,offset3,offset4,offset5; 
    
    offset0 = strcspn(uartBuf, ",");                             //第0个","地址   
    
    offset1 = strcspn(uartBuf + offset0 + 1, ",");               //从第0个","地址起始计算首","地址； 即第1个","地址  
    offset1 += offset0 + 1;
    
    offset2 = strcspn(uartBuf + offset1 + 1, ",");              //从第1个","地址起始计算首个","地址；即第2个","地址  
    offset2 += offset1 + 1;
    
    offset3 = strcspn(uartBuf + offset2 + 1, ",");              //从第2个","地址起始计算首个","地址；即第3个","地址  
    offset3 += offset2 + 1;
    
    offset4 = strcspn(uartBuf + offset3 + 1, ",");              //从第3个","地址起始计算首个","地址；即第4个","地址  
    offset4 += offset3 + 1;
    
    offset5 = strcspn(uartBuf + offset4 + 1, ",");              //从第4个","地址起始计算首个","地址；即第5个","地址  
    offset5 += offset4 + 1;

    //*socket = (*(uartBuf + offset0) == '\0') ? 0xff : get_decimal(uartBuf, offset0);       // 值为'\0',表示未找到","   即使长度大于2位数,取2位也不会有影响.            
    *socket_state = (*(uartBuf + offset5) == '\0') ? 0xff : get_decimal(uartBuf, offset5);     
}


/****************************
Function:   AT+CGSN执行后，收到strstr(UartBuf,"OK\r")，此时调用该函数，从15字符串中取后x字符+CGSN:865352032423229。
Description:  取出6字节的hex格式数据:例: 53 52 03 24 23 22
Input:            
Return:     
Others:        
********************************/
char ascii2Hex(char* ascii)
{
    char high; 
    char low;
    
    high = *ascii;
    ascii++;
    low = *ascii;
    
    high = high << 4;         //往高位移4位.
    low -= 0x30;
    high |= low;
    
    return high;
}

/****************************
Function:   AT+CGSN执行后，收到strstr(UartBuf,"OK\r")，此时调用该函数，从15字符串中取后x字符+CGSN:865352032423229。
Description:  取出6字节的hex格式数据:例: 53 52 03 24 23 22
Input:            
Return:     
Others:        
********************************/
void CollatingCGSN(char* uartBuf, char* bleMac)
{
    char* uartbuf;
    char* mac;
    unsigned short offset2;  

    mac = bleMac;
    uartbuf = uartBuf;
    offset2 = strcspn(uartbuf, ":");   //收到的字符串: +[2023-09-04_10:53:17]+CGSN:867167052142782

    for(char i = 0; i < 6; i++)
    {
        *mac = ascii2Hex(uartbuf + offset2 + 3);     //从IMEI号的第三字符起截取12个数字,做为mac地址
        uartbuf += 2;  //2字节ascii转1hex.
        mac++;       
    }    
}

/****************************
Function:   AT+CGSN执行后，收到strstr(UartBuf,"OK\r")，此时调用该函数，从15字符串中取后x字符+CGSN:865352032423229。
Description:  取出6字节的hex格式数据:例: 53 52 03 24 23 22
Input:            
Return:     
Others:        
********************************/
void CollatingCIMI(char* uartBuf, char* IMSI)
{
    char* uartbuf;
    char* mac;
    unsigned short offset2;  

    mac = IMSI;
    uartbuf = uartBuf;
    offset2 = strcspn(uartbuf, "0");      //收到的字符串: AT+CIMI 460113005264397 OK，前面460是固定的移动国家码，（中国-460），搜索首个0，然后提取后面的数字。

    for(char i = 0; i < 6; i++)
    {
        *mac = ascii2Hex(uartbuf + offset2 + 1);     //从IMEI号的第三字符起截取12个数字,做为mac地址
        uartbuf += 2;  //2字节ascii转1hex.
        mac++;       
    }    
}

/****************************
Function:   
Description: 
Input:               
Return:     
Others:     
********************************/
//void CollatingATI(char* uartBuf, char* moduleModel)
//{  
//	short offset;
//    offset = StringFind(uartBuf,"NT26-KCN");                     
//	if(offset > 0)
//	{
//		*moduleModel = MODEL_NT26;      //1 - 对应LSD的NT26
//	}
//	else
//	{
//		offset = StringFind(uartBuf,"HM609A");                       
//		if(offset > 0)
//		{
//			*moduleModel = MODEL_HM609A;  //2 - 对应LSD的NT26
//		}
//		else
//		{
//			*moduleModel = MODEL_UNKNOWN;  //0 - 表示未知
//		}		
//	}	
//}

/****************************
Function:   
Description: 
Input:               
Return:     
Others:     
********************************/
char CollatingATI(char* uartBuf, char* moduleModel)
{  
	int offset;
	offset = StringFind(uartBuf,"ML307R");
	if(offset > 0)
	{
		*moduleModel = MODEL_ML307R;  //3
		return 1;
	}

	offset = StringFind(uartBuf,"NT26-KCN");
	if(offset > 0)
	{
		*moduleModel = MODEL_NT26;    //1
		return 1;
	}
	
	offset = StringFind(uartBuf,"EC801E"); 
	if(offset > 0)
	{
		*moduleModel = MODEL_HM609A_EC801E;  //2 
		return 1;
	}

	offset = StringFind(uartBuf,"HM609A"); 
	if(offset > 0)
	{
		*moduleModel = MODEL_HM609A_EC801E;  //2 
		return 1;
	}
	
	//*moduleModel = MODEL_UNKNOWN;  //0 - 表示未知	
	return 0;	
}








