/*******************************
** 版权:   
** 文件名:
** 版本：
** 工作环境:
** 作者:      
** 生成日期:
** 功能:
** 相关文件:
** 修改日志:  CS的U1.43版本，OpenMotor函数中，屏蔽了电压检测芯片的一级低压检测，这样，有可能会使一级低压判断无效。
*****************************/
#include "hc32l12x_reg.h"
#include "BLEM_Def.h"

extern void Delayms(unsigned short n);
extern void AdcRegInit_VREF(short channel_x);
extern unsigned short AdcSimpleBatteryV(void);

/****************************
Function:     MotorPortInit()
Description:  初始化端口
Calls:        no
Called By:    
Input:        no
Output:       no
Return:       no
Others:
********************************/
void MotorPortInit(void)
{
	MOTOR_OUTPUT1_PxBCLR |= MOTOR_OUTPUT1_P;      //低电平
	MOTOR_OUTPUT1_PxDIR |= MOTOR_OUTPUT1_P;	      //输入
	MOTOR_OUTPUT1_PxADS |= MOTOR_OUTPUT1_P;       //模拟端口

	MOTOR_OUTPUT2_PxBCLR |= MOTOR_OUTPUT2_P;
    MOTOR_OUTPUT2_PxDIR |= MOTOR_OUTPUT2_P;  
	MOTOR_OUTPUT2_PxADS |= MOTOR_OUTPUT2_P;
    
    #if MOTOR_ARRIVE_P        //端口使能
    MOTOR_ARRIVE_PxDIR |= MOTOR_ARRIVE_P;     //输入
	MOTOR_ARRIVE_PxADS |= MOTOR_ARRIVE_P;	
    #endif
    
    #if ARRIVE_POWER_P		
	ARRIVE_POWER_PxBCLR |= ARRIVE_POWER_P;   //低电平
	ARRIVE_POWER_PxDIR |= ARRIVE_POWER_P;    //输入
	ARRIVE_POWER_PxADS |= ARRIVE_POWER_P;    //模拟
    #endif  
}

/****************************
Function:     OpenMotor()
Description:  开阀过程：建议开阀过程由判断状态开关是否到位来控制，
             为保证开关状态判断的正确性，
             建议在阀门开到位后的第一时间判断状态，
             为保证状态开关的接触可靠，
             建议在判断到阀门开到位后，再延时100mS左右，
             如果在一定时间（3S）内，没判断到行程开关到位，
             则认为阀门坏，不再执行开阀过程
Input:        no
Output:       no
Return:       no
Others:
********************************/
char OpenMotor(unsigned short time, char arriveEmploy)
{
    unsigned char i;
    char ret = 1;
	
	MotorPortInit();
	
	#if MOTOR_ARRIVE_P
    char cntV = 0;     //记录电压
    unsigned int voltage = 0;
    #endif
  
    #if ARRIVE_POWER_P
	ARRIVE_POWER_PxADS &= ~ARRIVE_POWER_P;  //数字端口	
	ARRIVE_POWER_PxDIR &= ~ARRIVE_POWER_P;	//输出	
	ARRIVE_POWER_PxBSET |= ARRIVE_POWER_P;	
    #endif
    
	MOTOR_OUTPUT1_PxADS &= ~MOTOR_OUTPUT1_P;  //数字端口
	MOTOR_OUTPUT1_PxDIR &= ~MOTOR_OUTPUT1_P;  //输出
    MOTOR_OUTPUT1_PxBSET |= MOTOR_OUTPUT1_P;
	
    #if MOTOR_ARRIVE_P	
	MOTOR_ARRIVE_PxADS &= ~MOTOR_ARRIVE_P;
    MOTOR_ARRIVE_PxDIR |= MOTOR_ARRIVE_P;     //输入	
    Delayms(1000);    //避开到位开关前期信号，实测Delayms(200)时间过短，开不了阀门。
    #endif
    
    for(i = 0; i < time; i++)
    {
        Delayms(100);

		#if MOTOR_ARRIVE_P
        if((arriveEmploy != 0) && (MOTOR_ARRIVE_PxIN & MOTOR_ARRIVE_P))
        {
			__asm volatile ("NOP");
            break;
        }

		AdcRegInit_VREF(POWER_ADC_CHANNEL);
		voltage = AdcSimpleBatteryV();   
		
        if(voltage < POWER_DOWN_VOLT)
            cntV++;
        else
            cntV = 0;

        if(cntV > 20)
        {   
            ret = 0;
            break;
        }		
		#endif
    }
	
	MOTOR_OUTPUT1_PxBCLR |= MOTOR_OUTPUT1_P;
	
	//
	//MOTOR_OUTPUT1_PxADS |= MOTOR_OUTPUT1_P;
	//
	//#if MOTOR_ARRIVE_P	
	//MOTOR_ARRIVE_PxADS |= MOTOR_ARRIVE_P;	
	//#endif
	//
	//#if ARRIVE_POWER_P
	//ARRIVE_POWER_PxBCLR |= ARRIVE_POWER_P;  
	//ARRIVE_POWER_PxADS |= ARRIVE_POWER_P;  //模拟端口	
	//#endif
	
	MotorPortInit();
    return ret;    
}
/****************************
Function:     CloseMotor()
Description:  4关阀过程：此阀采用瞬间关阀机构，
               关阀时间用一固定时间（150mS≤T关≤200mS）来执行，
               关阀时间过长或重复执行关阀动作，
               会造成阀损坏，或留下故障隐患。
Input:        no
Output:       no
Return:       no
Others:
********************************/
void CloseMotor(unsigned short time, char arriveEmploy)
{
    unsigned short i;

	MotorPortInit();
	//
    #if ARRIVE_POWER_P
	ARRIVE_POWER_PxADS &= ~ARRIVE_POWER_P;  //数字端口	
	ARRIVE_POWER_PxDIR &= ~ARRIVE_POWER_P;	//输出	
	ARRIVE_POWER_PxBSET |= ARRIVE_POWER_P;	
    #endif

	MOTOR_OUTPUT2_PxADS &= ~MOTOR_OUTPUT2_P;  //数字端口
	MOTOR_OUTPUT2_PxDIR &= ~MOTOR_OUTPUT2_P;  //输出
    MOTOR_OUTPUT2_PxBSET |= MOTOR_OUTPUT2_P;

    #if MOTOR_ARRIVE_P
	MOTOR_ARRIVE_PxADS &= ~MOTOR_ARRIVE_P;
    MOTOR_ARRIVE_PxDIR |= MOTOR_ARRIVE_P;     //输入
    Delayms(1000);    //关阀留1秒钟不判定到位开关，即可以避开启动时到位开关的不一致，
    #endif            
  
    for(i = 0; i < time; i++)
    {
        Delayms(100);
        
        #if MOTOR_ARRIVE_P
        if((arriveEmploy != 0) && (MOTOR_ARRIVE_PxIN & MOTOR_ARRIVE_P))
		{
			__asm volatile ("NOP");
            break;
		}
        #endif
    }

	MOTOR_OUTPUT2_PxBCLR |= MOTOR_OUTPUT2_P;
	
	//
	//MOTOR_OUTPUT2_PxADS |= MOTOR_OUTPUT2_P;
	//
	//#if MOTOR_ARRIVE_P	
	//MOTOR_ARRIVE_PxADS |= MOTOR_ARRIVE_P;	
	//#endif
	//
	//#if ARRIVE_POWER_P
	//ARRIVE_POWER_PxBCLR |= ARRIVE_POWER_P;  
	//ARRIVE_POWER_PxADS |= ARRIVE_POWER_P;  //模拟端口	
	//#endif
	
	MotorPortInit();
}
