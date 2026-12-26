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

#ifndef __BLEM_CAT1_126_V10_DEF__
#define __BLEM_CAT1_126_V10_DEF__

#define DEBUG                       (0) 

#define STR_QIOPEN                  "AT+QIOPEN=1,0,\"UDP\",\"www.zp09.cn\",1025,0,0\r"    //NT26 , HM609A
#define STR_MIPOPEN                 "AT+MIPOPEN=0,\"UDP\",\"www.zp09.cn\",1025,60,3\r"    //ML307R

//#define STR_QIOPEN                  "AT+QIOPEN=1,0,\"UDP\",\"blem.dlha.cn\",1025,0,0\r"    //NT26 , HM609A
//#define STR_MIPOPEN                 "AT+MIPOPEN=0,\"UDP\",\"blem.dlha.cn\",1025,60,3\r"    //ML307R

#define ENABLE_SMALL_IMP_CNT_VIEW   (0)      /*启两位小数显示,仅对于0.01方/脉冲计数的表可以启用,SmallImpCnt记录的是0.01单位的小数脉冲
                                              注意：轻易不启用，如启用，应了解一下缺陷：1：换表操作不能换入百分位数据；2：计量类型和阶梯类型转换，百分位上的数据会被丢弃；如果显示，用户通过液晶可以感知出入*/

//#define OPERATION_PWD               (0x54897040UL)     /*DLHA运算密码*/
#define OPERATION_PWD             (0x00000000UL)     /*ZP运算密码*/

#define TEA_PRIVATE_KEY             (OPERATION_PWD)  /*默认的tea加密密钥,OPERATION_PWD表示对应客户自己的服务器*/
#define TEA_PUBLIC_KEY              (0x95628956UL)     /*默认的tea加密密钥*/
     
//ModuleModel
#define MODEL_UNKNOWN               (0)
#define MODEL_NT26                  (1)
#define MODEL_HM609A_EC801E         (2)
#define MODEL_ML307R                (3)

//#define POWER_ON_VOLT               (500)            //同DLHA 
//#define POWER_LOW1_VOLT             (485)             
//#define POWER_LOW2_VOLT             (465)             
//#define POWER_DOWN_VOLT             (300) 

#define POWER_ON_VOLT               (550)            //测试选用电压
#define POWER_LOW1_VOLT             (535)             
#define POWER_LOW2_VOLT             (525)             
#define POWER_DOWN_VOLT             (300) 

//根据选的的口径匹配参数，液晶显示版本处体现口径，液晶显示："006-2.04" 表示口径6,版本U2.04
#define NOM_FLOW_G4_6                (6)               /*G4，G6口径*/
#define NOM_FLOW_G10_16_25           (25)              /*G10,G16,G25口径大表.*/
#define NOM_FLOW_G40_65_100          (100)             /*G40,G65,G100口径大表，客户暂未给相应的参数信息...*/
//
#define PRES_NOM_FLOW                NOM_FLOW_G4_6     /*从上面口径中选择*/

#if !(PRES_NOM_FLOW - NOM_FLOW_G4_6)
#define FLOW_VERSION                (0)               /*公称流量档位，在软件版本中的值*/
#define PULSE_EQUAL                 (1)               /* =1表上1个脉冲扣减0.1立方， =10表示1个脉冲扣减1立方 */  
#define ONE_TENTH_M3_IMP_CNT        (10)              /*每0.1立方的有效脉冲数*/
#define SNSR_BREAK_IMP_CNT          (10)              /*判断干簧管断裂的脉冲数*/
#define SNSR_VALID_CLOSE_TIME       (2)               /*干簧管吸合x's时间*/
#define SNSR_VALID_OPEN_TIME        (4)               /*干簧管断开x's时间*/
#define SNSR_MIN_VALID_TIME         (10)              /*干簧管有效信号后计时，给定时间内同一干簧管第2个信号认为无效，每小时15方流量估算，磁钢转1圈约3600/1500 = 2.4秒；半圈时间内吸合认为抖动，1.2 * 8 = 9.6*/   
#define SNSR_ATTACK_TIME            (1)               /*磁攻击判断时间；注意: 此时间必须小于最大流速下单干簧管1次闭合状态的时间.!!*/ 
#define OPEN_MOTOR_TIME             (12)              /*=20时时间：1.99664s'*/
#define CLOSE_MOTOR_TIME            (17)              /*=2时时间：0.249579s'*/
#endif

#if !(PRES_NOM_FLOW - NOM_FLOW_G10_16_25)
#define FLOW_VERSION                (1)               /*公称流量档位，在软件版本中的值*/
#define PULSE_EQUAL                 (1)               /* =1表上1个脉冲扣减0.1立方， =10表示1个脉冲扣减1立方 */  
#define ONE_TENTH_M3_IMP_CNT        (1)               /*每0.1立方的有效脉冲数*/
#define SNSR_BREAK_IMP_CNT          (5)               /*判断干簧管断裂的脉冲数*/
#define SNSR_VALID_CLOSE_TIME       (2)               /*干簧管吸合x's时间*/
#define SNSR_VALID_OPEN_TIME        (4)               /*干簧管断开x's时间*/
#define SNSR_MIN_VALID_TIME         (10)              /*干簧管有效信号后计时，给定时间内同一干簧管第2个信号认为无效，每小时15方流量估算，磁钢转1圈约3600/1500 = 2.4秒；半圈时间内吸合认为抖动，1.2 * 8 = 9.6*/   
#define SNSR_ATTACK_TIME            (1)               /*磁攻击判断时间；注意: 此时间必须小于最大流速下单干簧管1次闭合状态的时间.!!*/ 
#define OPEN_MOTOR_TIME             (52)              /*=20时时间：1.99664s'*/
#define CLOSE_MOTOR_TIME            (57)              /*=2时时间：0.249579s'*/ 
#endif

#if !(PRES_NOM_FLOW - NOM_FLOW_G40_65_100)
#define FLOW_VERSION                (2)               /*公称流量档位，在软件版本中的值*/
#define PULSE_EQUAL                 (10)              /* =1表上1个脉冲扣减0.1立方， =10表示1个脉冲扣减1立方 */  
#define ONE_TENTH_M3_IMP_CNT        (1)               /*该基表每个脉冲对应1立方，所以0.1方的脉冲数合计不到1个脉冲，这里填写最小值1*/
#define SNSR_BREAK_IMP_CNT          (5)               /*判断干簧管断裂的脉冲数*/
#define SNSR_VALID_CLOSE_TIME       (2)               /*干簧管吸合x's时间*/
#define SNSR_VALID_OPEN_TIME        (4)               /*干簧管断开x's时间*/
#define SNSR_MIN_VALID_TIME         (10)              /*干簧管有效信号后计时，给定时间内同一干簧管第2个信号认为无效，每小时15方流量估算，磁钢转1圈约3600/1500 = 2.4秒；半圈时间内吸合认为抖动，1.2 * 8 = 9.6*/   
#define SNSR_ATTACK_TIME            (1)               /*磁攻击判断时间；注意: 此时间必须小于最大流速下单干簧管1次闭合状态的时间.!!*/ 
#define OPEN_MOTOR_TIME             (52)              /*=20时时间：1.99664s'*/
#define CLOSE_MOTOR_TIME            (57)              /*=2时时间：0.249579s'*/ 
#endif
	
//#define PULSE_VOLUME_MAPPING        (10)              /*此参数由IC卡表继承，必须和客户IC卡表保持一致；参数值1或10，表示脉冲和流量值对应关系，1表示1脉冲对XxxVolume的值为1，10表示1脉冲对应XxxVolume的值为10*/
#define PULSE_VOLUME_MAPPING        (1)              /*此参数由IC卡表继承，必须和客户IC卡表保持一致；参数值1或10，表示脉冲和流量值对应关系，1表示1脉冲对XxxVolume的值为1，10表示1脉冲对应XxxVolume的值为10*/

#define DFT_CONNECTED_LIMIT         (72)              /*最长连接时间,单位:0.125秒, 超出此时间,模块自动断开.72对应9秒钟*/
#define DFT_RAW_INTERVAL            (900)             /*蓝牙广播数据刷新时间,单位,秒,默认900秒(一刻钟)更新1次*/  
#define DFT_BINDING_ACK_TIME        (7)               /*蓝牙绑定应答次数*/
#define DISABLED_KEY_TIME           (60 * 4)          /*禁止按键上报功能维持时间，单位为分钟，最大值为0xFF, 统一默认4小时*/

#define DFT_STEP1_V_                (120)
#define DFT_STEP2_V_                (60)
#define DFT_PRICE1_IMP              (250)
#define DFT_PRICE2_IMP              (360)
#define DFT_PRICE3_IMP              (720)

#define DFT_ASK_BUY_V_              (5)       
#define DFT_ASK_BUY_RMB_            (10)
#define DFT_OVERDRAFT_V_            (0)
#define DFT_OVERDRAFT_RMB_          (0)

#define DFT_OPTIONAL_FUNC           (FIXED_EFFECT_BIT + CARD_OPERATE_ENABLE + AUTO_TIME_CAL_ENABLED + MAGNET_ATTACK_CLOSE + SNSR_BREAK_CLOSE + POWER_LOW_2ND_CLOSE + LCD_DIS_ON_CEASELESS)		

#define DFT_MODULE                  (CAT1_MODULE)

//UMU模组走LPUART0通道
#define UMU_LPUART0_TX_P            (BITA)
#define UMU_LPUART0_TX_PxSEL        PC10_SEL
#define UMU_LPUART0_TX_PxADS        PCADS
#define UMU_LPUART0_TX_PxDIR        PCDIR
#define UMU_LPUART0_TX_PxDR         PCDR
#define UMU_LPUART0_TX_PxPU         PCPU
#define UMU_LPUART0_TX_PxOD         PCOD
#define UMU_LPUART0_TX_PxIN         PCIN
#define UMU_LPUART0_TX_PxOUT        PCOUT
#define UMU_LPUART0_TX_PxBSET       PCBSET
#define UMU_LPUART0_TX_PxBCLR       PCBCLR
#define UMU_LPUART0_TX_PxBSETCLR    PCBSETCLR

#define UMU_LPUART0_RX_P            (BITB)
#define UMU_LPUART0_RX_PxSEL        PC11_SEL
#define UMU_LPUART0_RX_PxSEL_LPUART0_RXD   (2)        //010 --- LPUART0_RXD 
#define UMU_LPUART0_RX_PxADS        PCADS
#define UMU_LPUART0_RX_PxDIR        PCDIR
#define UMU_LPUART0_RX_PxDR         PCDR
#define UMU_LPUART0_RX_PxPU         PCPU
#define UMU_LPUART0_RX_PxOD         PCOD
#define UMU_LPUART0_RX_PxIN         PCIN
#define UMU_LPUART0_RX_PxOUT        PCOUT
#define UMU_LPUART0_RX_PxBSET       PCBSET
#define UMU_LPUART0_RX_PxBCLR       PCBCLR
#define UMU_LPUART0_RX_PxBSETCLR    PCBSETCLR

//CAT1模组走LPUART1通道
#define CAT1_LPUART1_TX_P           (BIT0)
#define CAT1_LPUART1_TX_PxSEL       PA00_SEL
#define CAT1_LPUART1_TX_PxSEL_LPUART1_TXD   (2)        //010 --- LPUART1_TXD 
#define CAT1_LPUART1_TX_PxADS       PAADS												  
#define CAT1_LPUART1_TX_PxDIR       PADIR
#define CAT1_LPUART1_TX_PxDR        PADR
#define CAT1_LPUART1_TX_PxPU        PAPU
#define CAT1_LPUART1_TX_PxOD        PAOD
#define CAT1_LPUART1_TX_PxIN        PAIN
#define CAT1_LPUART1_TX_PxOUT       PAOUT
#define CAT1_LPUART1_TX_PxBSET      PABSET
#define CAT1_LPUART1_TX_PxBCLR      PABCLR
#define CAT1_LPUART1_TX_PxBSETCLR   PABSETCLR

#define CAT1_LPUART1_RX_P           (BIT1)
#define CAT1_LPUART1_RX_PxSEL       PA01_SEL												  
#define CAT1_LPUART1_RX_PxSEL_LPUART1_RXD   (2)        //010 --- LPUART1_RXD 
#define CAT1_LPUART1_RX_PxADS       PAADS												  
#define CAT1_LPUART1_RX_PxDIR       PADIR
#define CAT1_LPUART1_RX_PxDR        PADR
#define CAT1_LPUART1_RX_PxPU        PAPU
#define CAT1_LPUART1_RX_PxOD        PAOD
#define CAT1_LPUART1_RX_PxIN        PAIN
#define CAT1_LPUART1_RX_PxOUT       PAOUT
#define CAT1_LPUART1_RX_PxBSET      PABSET
#define CAT1_LPUART1_RX_PxBCLR      PABCLR
#define CAT1_LPUART1_RX_PxBSETCLR   PABSETCLR

#define POWER_ADC_CHANNEL           (ADC_AIN3)        
#define POWER_ADC_P                 (BIT3)
#define POWER_ADC_PxSEL             PA03_SEL
#define POWER_ADC_PxADS             PAADS
#define POWER_ADC_PxDIR             PADIR
#define POWER_ADC_PxDR              PADR
#define POWER_ADC_PxPU              PAPU
#define POWER_ADC_PxOD              PAOD
#define POWER_ADC_PxIN              PAIN
#define POWER_ADC_PxOUT             PAOUT
#define POWER_ADC_PxBSET            PABSET
#define POWER_ADC_PxBCLR            PABCLR
#define POWER_ADC_PxBSETCLR         PABSETCLR
												  												 												  											  
#define BUZZER_P                    (BIT8)
#define BUZZER_PxSEL                PB08_SEL
#define BUZZER_PxADS                PBADS												  
#define BUZZER_PxDIR                PBDIR
#define BUZZER_PxDR                 PBDR
#define BUZZER_PxPU                 PBPU
#define BUZZER_PxOD                 PBOD
#define BUZZER_PxIN                 PBIN
#define BUZZER_PxOUT                PBOUT
#define BUZZER_PxBSET               PBBSET
#define BUZZER_PxBCLR               PBBCLR
#define BUZZER_PxBSETCLR            PBBSETCLR
                                                              
#define MOTOR_OUTPUT2_P             (BIT3)
#define MOTOR_OUTPUT2_PxSEL         PB03_SEL
#define MOTOR_OUTPUT2_PxADS         PBADS												  
#define MOTOR_OUTPUT2_PxDIR         PBDIR
#define MOTOR_OUTPUT2_PxDR          PBDR
#define MOTOR_OUTPUT2_PxPU          PBPU
#define MOTOR_OUTPUT2_PxOD          PBOD
#define MOTOR_OUTPUT2_PxIN          PBIN
#define MOTOR_OUTPUT2_PxOUT         PBOUT
#define MOTOR_OUTPUT2_PxBSET        PBBSET
#define MOTOR_OUTPUT2_PxBCLR        PBBCLR
#define MOTOR_OUTPUT2_PxBSETCLR     PBBSETCLR

#define MOTOR_OUTPUT1_P             (BIT2)       
#define MOTOR_OUTPUT1_PxSEL         PD02_SEL
#define MOTOR_OUTPUT1_PxADS         PDADS												  
#define MOTOR_OUTPUT1_PxDIR         PDDIR
#define MOTOR_OUTPUT1_PxDR          PDDR
#define MOTOR_OUTPUT1_PxPU          PDPU
#define MOTOR_OUTPUT1_PxOD          PDOD
#define MOTOR_OUTPUT1_PxIN          PDIN
#define MOTOR_OUTPUT1_PxOUT         PDOUT
#define MOTOR_OUTPUT1_PxBSET        PDBSET
#define MOTOR_OUTPUT1_PxBCLR        PDBCLR
#define MOTOR_OUTPUT1_PxBSETCLR     PDBSETCLR

#define VIEW_KEY_P                  (BIT7)
#define VIEW_KEY_PxSEL              PB07_SEL
#define VIEW_KEY_PxADS              PBADS												  
#define VIEW_KEY_PxDIR              PBDIR
#define VIEW_KEY_PxDR               PBDR
#define VIEW_KEY_PxPU               PBPU
#define VIEW_KEY_PxOD               PBOD
#define VIEW_KEY_PxIN               PBIN
#define VIEW_KEY_PxOUT              PBOUT
#define VIEW_KEY_PxBSET             PBBSET
#define VIEW_KEY_PxBCLR             PBBCLR
#define VIEW_KEY_PxBSETCLR          PBBSETCLR
#define VIEW_KEY_PxFIE              PBFIE
#define VIEW_KEY_Px_ICLR            PB_ICLR
#define VIEW_KEY_Px_STAT            PB_STAT
       
//#define VOLUME_SNSR_1_P             (BIT6)
//#define VOLUME_SNSR_1_PxSEL         PD06_SEL
//#define VOLUME_SNSR_1_PxADS         PDADS												  
//#define VOLUME_SNSR_1_PxDIR         PDDIR
//#define VOLUME_SNSR_1_PxDR          PDDR
//#define VOLUME_SNSR_1_PxPU          PDPU
//#define VOLUME_SNSR_1_PxOD          PDOD
//#define VOLUME_SNSR_1_PxIN          PDIN
//#define VOLUME_SNSR_1_PxOUT         PDOUT
//#define VOLUME_SNSR_1_PxBSET        PDBSET
//#define VOLUME_SNSR_1_PxBCLR        PDBCLR
//#define VOLUME_SNSR_1_PxBSETCLR     PDBSETCLR
//
//#define VOLUME_SNSR_2_P             (BIT7)
//#define VOLUME_SNSR_2_PxSEL         PD07_SEL
//#define VOLUME_SNSR_2_PxADS         PDADS												  
//#define VOLUME_SNSR_2_PxDIR         PDDIR
//#define VOLUME_SNSR_2_PxDR          PDDR
//#define VOLUME_SNSR_2_PxPU          PDPU
//#define VOLUME_SNSR_2_PxOD          PDOD
//#define VOLUME_SNSR_2_PxIN          PDIN
//#define VOLUME_SNSR_2_PxOUT         PDOUT
//#define VOLUME_SNSR_2_PxBSET        PDBSET
//#define VOLUME_SNSR_2_PxBCLR        PDBCLR
//#define VOLUME_SNSR_2_PxBSETCLR     PDBSETCLR
//
//#define VOLUME_POWER_P              (BITF)    
//#define VOLUME_POWER_PxSEL          PA15_SEL
//#define VOLUME_POWER_PxADS          PAADS												  
//#define VOLUME_POWER_PxDIR          PADIR
//#define VOLUME_POWER_PxDR           PADR
//#define VOLUME_POWER_PxPU           PAPU
//#define VOLUME_POWER_PxOD           PAOD
//#define VOLUME_POWER_PxIN           PAIN
//#define VOLUME_POWER_PxOUT          PAOUT
//#define VOLUME_POWER_PxBSET         PABSET
//#define VOLUME_POWER_PxBCLR         PABCLR
//#define VOLUME_POWER_PxBSETCLR      PABSETCLR

#define OPERATE_CARD_P              (BIT5)    
#define OPERATE_CARD_PxSEL          PD05_SEL
#define OPERATE_CARD_PxADS          PDADS												  
#define OPERATE_CARD_PxDIR          PDDIR
#define OPERATE_CARD_PxDR           PDDR
#define OPERATE_CARD_PxPU           PDPU
#define OPERATE_CARD_PxOD           PDOD
#define OPERATE_CARD_PxIN           PDIN
#define OPERATE_CARD_PxOUT          PDOUT
#define OPERATE_CARD_PxBSET         PDBSET
#define OPERATE_CARD_PxBCLR         PDBCLR
#define OPERATE_CARD_PxBSETCLR      PDBSETCLR
#define OPERATE_CARD_PxFIE          PDFIE
#define OPERATE_CARD_Px_ICLR        PD_ICLR
#define OPERATE_CARD_Px_STAT        PD_STAT

#define SLE4442_I_O                 (BIT5)  
#define SLE4442_I_O_PxSEL           PA05_SEL
#define SLE4442_I_O_PxADS           PAADS												  
#define SLE4442_I_O_PxDIR           PADIR
#define SLE4442_I_O_PxDR            PADR
#define SLE4442_I_O_PxPU            PAPU
#define SLE4442_I_O_PxOD            PAOD
#define SLE4442_I_O_PxIN            PAIN
#define SLE4442_I_O_PxOUT           PAOUT
#define SLE4442_I_O_PxBSET          PABSET
#define SLE4442_I_O_PxBCLR          PABCLR
#define SLE4442_I_O_PxBSETCLR       PABSETCLR

#define SLE4442_VCC                 (BIT1)
#define SLE4442_VCC_PxSEL           PC01_SEL
#define SLE4442_VCC_PxADS           PCADS												  
#define SLE4442_VCC_PxDIR           PCDIR
#define SLE4442_VCC_PxDR            PCDR
#define SLE4442_VCC_PxPU            PCPU
#define SLE4442_VCC_PxOD            PCOD
#define SLE4442_VCC_PxIN            PCIN
#define SLE4442_VCC_PxOUT           PCOUT
#define SLE4442_VCC_PxBSET          PCBSET
#define SLE4442_VCC_PxBCLR          PCBCLR
#define SLE4442_VCC_PxBSETCLR       PCBSETCLR

#define SLE4442_CLK                 (BIT2)
#define SLE4442_CLK_PxSEL           PA02_SEL
#define SLE4442_CLK_PxADS           PAADS												  
#define SLE4442_CLK_PxDIR           PADIR
#define SLE4442_CLK_PxDR            PADR
#define SLE4442_CLK_PxPU            PAPU
#define SLE4442_CLK_PxOD            PAOD
#define SLE4442_CLK_PxIN            PAIN
#define SLE4442_CLK_PxOUT           PAOUT
#define SLE4442_CLK_PxBSET          PABSET
#define SLE4442_CLK_PxBCLR          PABCLR
#define SLE4442_CLK_PxBSETCLR       PABSETCLR

#define SLE4442_RST                 (BIT3)
#define SLE4442_RST_PxSEL           PC03_SEL
#define SLE4442_RST_PxADS           PCADS												  
#define SLE4442_RST_PxDIR           PCDIR
#define SLE4442_RST_PxDR            PCDR
#define SLE4442_RST_PxPU            PCPU
#define SLE4442_RST_PxOD            PCOD
#define SLE4442_RST_PxIN            PCIN
#define SLE4442_RST_PxOUT           PCOUT
#define SLE4442_RST_PxBSET          PCBSET
#define SLE4442_RST_PxBCLR          PCBCLR
#define SLE4442_RST_PxBSETCLR       PCBSETCLR

#define CAT1_PWRKEY_P               (BIT4)
#define CAT1_PWRKEY_PxSEL           PD04_SEL
#define CAT1_PWRKEY_PxADS           PDADS												  
#define CAT1_PWRKEY_PxDIR           PDDIR
#define CAT1_PWRKEY_PxDR            PDDR
#define CAT1_PWRKEY_PxPU            PDPU
#define CAT1_PWRKEY_PxOD            PDOD
#define CAT1_PWRKEY_PxIN            PDIN
#define CAT1_PWRKEY_PxOUT           PDOUT
#define CAT1_PWRKEY_PxBSET          PDBSET
#define CAT1_PWRKEY_PxBCLR          PDBCLR
#define CAT1_PWRKEY_PxBSETCLR       PDBSETCLR

#define CAT1VCC_CTRL_P              (BIT4)
#define CAT1VCC_CTRL_PxSEL          PA04_SEL
#define CAT1VCC_CTRL_PxADS          PAADS												  
#define CAT1VCC_CTRL_PxDIR          PADIR
#define CAT1VCC_CTRL_PxDR           PADR
#define CAT1VCC_CTRL_PxPU           PAPU
#define CAT1VCC_CTRL_PxOD           PAOD
#define CAT1VCC_CTRL_PxIN           PAIN
#define CAT1VCC_CTRL_PxOUT          PAOUT
#define CAT1VCC_CTRL_PxBSET         PABSET
#define CAT1VCC_CTRL_PxBCLR         PABCLR
#define CAT1VCC_CTRL_PxBSETCLR      PABSETCLR

#define UMU_RSTN_P                  (BIT4)
#define UMU_RSTN_PxSEL              PB04_SEL
#define UMU_RSTN_PxADS              PBADS
#define UMU_RSTN_PxDIR              PBDIR
#define UMU_RSTN_PxDR               PBDR
#define UMU_RSTN_PxPU               PBPU
#define UMU_RSTN_PxOD               PBOD
#define UMU_RSTN_PxIN               PBIN
#define UMU_RSTN_PxOUT              PBOUT
#define UMU_RSTN_PxBSET             PBBSET
#define UMU_RSTN_PxBCLR             PBBCLR
#define UMU_RSTN_PxBSETCLR          PBBSETCLR

//#define BLE_CONN_IND_P              (BIT9)
//#define BLE_CONN_IND_PxSEL          PB09_SEL
//#define BLE_CONN_IND_PxADS          PBADS												  
//#define BLE_CONN_IND_PxDIR          PBDIR
//#define BLE_CONN_IND_PxDR           PBDR
//#define BLE_CONN_IND_PxPU           PBPU
//#define BLE_CONN_IND_PxOD           PBOD
//#define BLE_CONN_IND_PxIN           PBIN
//#define BLE_CONN_IND_PxOUT          PBOUT
//#define BLE_CONN_IND_PxBSET         PBBSET
//#define BLE_CONN_IND_PxBCLR         PBBCLR
//#define BLE_CONN_IND_PxBSETCLR      PBBSETCLR
//
//#define BLE_PWRCTL_P                (BIT4)
//#define BLE_PWRCTL_PxSEL            PB04_SEL
//#define BLE_PWRCTL_PxADS            PBADS												  
//#define BLE_PWRCTL_PxDIR            PBDIR
//#define BLE_PWRCTL_PxDR             PBDR
//#define BLE_PWRCTL_PxPU             PBPU
//#define BLE_PWRCTL_PxOD             PBOD
//#define BLE_PWRCTL_PxIN             PBIN
//#define BLE_PWRCTL_PxOUT            PBOUT
//#define BLE_PWRCTL_PxBSET           PBBSET
//#define BLE_PWRCTL_PxBCLR           PBBCLR
//#define BLE_PWRCTL_PxBSETCLR        PBBSETCLR
//
//#define BLE_RSTN_P                  (BIT0)
//#define BLE_RSTN_PxSEL              PD00_SEL
//#define BLE_RSTN_PxADS              PDADS												  
//#define BLE_RSTN_PxDIR              PDDIR
//#define BLE_RSTN_PxDR               PDDR
//#define BLE_RSTN_PxPU               PDPU
//#define BLE_RSTN_PxOD               PDOD
//#define BLE_RSTN_PxIN               PDIN
//#define BLE_RSTN_PxOUT              PDOUT
//#define BLE_RSTN_PxBSET             PDBSET
//#define BLE_RSTN_PxBCLR             PDBCLR
//#define BLE_RSTN_PxBSETCLR          PDBSETCLR

//-------------------------

#define LCD_785178                  (0x00)           /*对应的液晶型号*/
#define LCD_784627D                 (0x01)
#define LCD_T10163A                 (0x00)
#define LCD_391b                    (0x00)   

/*显示*/                                                         
#define PER_VIEW_DIS_SEC            (4)     /*每屏显示时间,显示结束后直接显示剩余,舒总提议，时间调整短些，由5秒改成4秒*/
#define VIEW_REMAIN                 (50)
#define VIEW_PURCHASE               (51)											  
#define VIEW_TOTAL                  (52)
#define VIEW_STEP_TOTAL             (53) 												  
#define VIEW_STEP1_PRICE1           (54)   
#define VIEW_STEP2_PRICE2           (55)   
#define VIEW_STEP3_PRICE3           (56) 	
#define VIEW_DATE                   (57)
#define VIEW_TIME                   (58)												  												 												  
#define VIEW_MODULE_ERRCODE         (59)      												  
#define VIEW_FALSE                  (60) 												  
#define VIEW_METERID_H              (61) 
#define VIEW_METERID_L              (62) 
#define VIEW_VERSION                (63)												  
#define VIEW_CLIENT_ID              (64) 												  
#define VIEW_LCD_OFF                (65)  
#define VIEW_BLE_LINK               (66) 
#define VIEW_BLE_BINDING            (67) 
#define VIEW_METERID_ALWAYS         (68)      //液晶常显表号
//#define VIEW_CHR_BUSY               (69)
//#define VIEW_CHR_SLEEP              (70)      //显示SLEEP，表示按键已经被禁用（休眠），需等待20分钟
//#define VIEW_CHR_UPLINK             (71)												  
//#define VIEW_CHR_DOWNLINK           (72)
#define VIEW_CHR_UP                 (72)												  

//下面宏定义值会用于显示,和NBTO兼容,不可随意调整.
#define VIEW_XOR_ERR                (1)    /*卡片xor效验错误*/
#define VIEW_PWD_ERR                (2)    /*卡片密码错误*/
#define VIEW_POWER_2ND              (3)    /*二级低压，不操作卡 */
#define VIEW_COMPID_ERR             (4)    /*公司ID错误，指不是本公司系统生成的卡片*/
#define VIEW_USERID_ERR             (5)    /*用户卡卡号错误*/
#define VIEW_CARD_REMOVE            (6)    /*卡片已经被提前拔出。*/
//#define VIEW_OVER_MAX_V             (7)    /*超出最大购买量。*/
#define VIEW_NOT_REG                (8)    /*换表卡预换出未开户表数据*/
#define VIEW_ERR_CARD               (9)    /*无效卡片*/
//#define VIEW_PWD_PARA_ERR           (10)   /*卡片内的密码参数错误,非指定的默认参数.*/
#define VIEW_MODE_ERR               (13)   /*表示单前表运行模式错误，比如旧系统卡插入阶梯表。*/
#define VIEW_P_OR_V_OVER            (14)   /*单价或者剩余量超出允许转换值。单价1 >= 100元，或者剩余量 >= 10000立方 */
#define USER_CARD_USED              (16)   /*本表已经开户,不允许进行本项操作.*/
//#define ARRIVE_MAX_OVERTIME         (17)   /*允许透支量使用次数到达*/
#define PURCHASE_TIME_ERR           (18)   /*购买次数不符合，不是当前的有效用户卡。*/

//卡部分的故障代码,和NBTO兼容.

/*卡类型的定义*/
#define INIT_CARD                   (0x2020) 
#define TEST_CARD                   (0x7070)     
#define USER_CARD                   (0x5050)
#define MANAGE_CARD                 (0x3030)
#define RENEW_CARD                  (0x1010)
#define EXCHANGE_CARD               (0x4040)

/*ZP IC卡运算密码*/
//#define ENCRYPT_PSC0                (0x00)      //HZZP运算密码
//#define ENCRYPT_PSC1                (0x00)
//#define ENCRYPT_PSC2                (0x00)

/*ASAR IC卡运算密码*/
//#define ENCRYPT_PSC0                (0x0b)      //ASAR运算密码
//#define ENCRYPT_PSC1                (0x57)
//#define ENCRYPT_PSC2                (0x1c)

//
//#define INIT_PSC0                   (0x1f)
//#define INIT_PSC1                   (0x93)
//#define INIT_PSC2                   (0xc6)
//
//#define INIT_PWD0                   (INIT_PSC0 ^ ENCRYPT_PSC0)
//#define INIT_PWD1                   (INIT_PSC1 ^ ENCRYPT_PSC1)
//#define INIT_PWD2                   (INIT_PSC2 ^ ENCRYPT_PSC2)
//
//#define TEST_PSC0                   (0x1f)
//#define TEST_PSC1                   (0x93)
//#define TEST_PSC2                   (0xc6)
//
//#define TEST_PWD0                   (TEST_PSC0 ^ ENCRYPT_PSC0)
//#define TEST_PWD1                   (TEST_PSC1 ^ ENCRYPT_PSC1)
//#define TEST_PWD2                   (TEST_PSC2 ^ ENCRYPT_PSC2)
//
//#define USER_INIT_PSC0              (0x2a)
//#define USER_INIT_PSC1              (0x70)
//#define USER_INIT_PSC2              (0xb1)
//
//#define USER_INIT_PWD0              (USER_INIT_PSC0 ^ ENCRYPT_PSC0)
//#define USER_INIT_PWD1              (USER_INIT_PSC1 ^ ENCRYPT_PSC1)
//#define USER_INIT_PWD2              (USER_INIT_PSC2 ^ ENCRYPT_PSC2)
//
//#define MANAGE_PSC0                 (0x90)
//#define MANAGE_PSC1                 (0x8f)
//#define MANAGE_PSC2                 (0x21)
//
//#define MANAGE_PWD0                 (MANAGE_PSC0 ^ ENCRYPT_PSC0)
//#define MANAGE_PWD1                 (MANAGE_PSC1 ^ ENCRYPT_PSC1)
//#define MANAGE_PWD2                 (MANAGE_PSC2 ^ ENCRYPT_PSC2)
//
//#define EXCHANGE_PSC0               (0xff)
//#define EXCHANGE_PSC1               (0x34)
//#define EXCHANGE_PSC2               (0x18)
//
//#define EXCHANGE_PWD0               (EXCHANGE_PSC0 ^ ENCRYPT_PSC0)
//#define EXCHANGE_PWD1               (EXCHANGE_PSC1 ^ ENCRYPT_PSC1)
//#define EXCHANGE_PWD2               (EXCHANGE_PSC2 ^ ENCRYPT_PSC2)
//
//#define RENEW_PSC0                  (0x98)
//#define RENEW_PSC1                  (0x03)
//#define RENEW_PSC2                  (0xf1)
//
//#define RENEW_PWD0                 (RENEW_PSC0 ^ ENCRYPT_PSC0)
//#define RENEW_PWD1                 (RENEW_PSC1 ^ ENCRYPT_PSC1)
//#define RENEW_PWD2                 (RENEW_PSC2 ^ ENCRYPT_PSC2)


/*DLHA IC卡运算密码*/
#define ENCRYPT_PSC0                (0x00)
#define ENCRYPT_PSC1                (0x00)
#define ENCRYPT_PSC2                (0x00)

#define INIT_PSC0                   (0xff)
#define INIT_PSC1                   (0xff)
#define INIT_PSC2                   (0xff)

#define INIT_PWD0                   (INIT_PSC0 ^ ENCRYPT_PSC0)
#define INIT_PWD1                   (INIT_PSC1 ^ ENCRYPT_PSC1)
#define INIT_PWD2                   (INIT_PSC2 ^ ENCRYPT_PSC2)

#define TEST_PSC0                   (0x65)
#define TEST_PSC1                   (0x43)
#define TEST_PSC2                   (0x21)

#define TEST_PWD0                   (TEST_PSC0 ^ ENCRYPT_PSC0)
#define TEST_PWD1                   (TEST_PSC1 ^ ENCRYPT_PSC1)
#define TEST_PWD2                   (TEST_PSC2 ^ ENCRYPT_PSC2)

#define USER_INIT_PSC0              (0x45)
#define USER_INIT_PSC1              (0x04)
#define USER_INIT_PSC2              (0x47)

#define USER_INIT_PWD0              (USER_INIT_PSC0 ^ ENCRYPT_PSC0)
#define USER_INIT_PWD1              (USER_INIT_PSC1 ^ ENCRYPT_PSC1)
#define USER_INIT_PWD2              (USER_INIT_PSC2 ^ ENCRYPT_PSC2)

#define MANAGE_PSC0                 (0x71)
#define MANAGE_PSC1                 (0x93)
#define MANAGE_PSC2                 (0x14)

#define MANAGE_PWD0                 (MANAGE_PSC0 ^ ENCRYPT_PSC0)
#define MANAGE_PWD1                 (MANAGE_PSC1 ^ ENCRYPT_PSC1)
#define MANAGE_PWD2                 (MANAGE_PSC2 ^ ENCRYPT_PSC2)

#define EXCHANGE_PSC0               (0x27)
#define EXCHANGE_PSC1               (0x41)
#define EXCHANGE_PSC2               (0x12)

#define EXCHANGE_PWD0               (EXCHANGE_PSC0 ^ ENCRYPT_PSC0)
#define EXCHANGE_PWD1               (EXCHANGE_PSC1 ^ ENCRYPT_PSC1)
#define EXCHANGE_PWD2               (EXCHANGE_PSC2 ^ ENCRYPT_PSC2)

#define RENEW_PSC0                 (0x93)
#define RENEW_PSC1                 (0x93)
#define RENEW_PSC2                 (0x58)

#define RENEW_PWD0                 (RENEW_PSC0 ^ ENCRYPT_PSC0)
#define RENEW_PWD1                 (RENEW_PSC1 ^ ENCRYPT_PSC1)
#define RENEW_PWD2                 (RENEW_PSC2 ^ ENCRYPT_PSC2)

#endif

