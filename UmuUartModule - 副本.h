/*******************************
** 版权:   
** 文件名:
** 版本：
** 工作环境:
** 作者:      
** 生成日期:
** 功能:     头文件收集MG2639的AT指令
** 相关文件:
** 修改日志:  
*****************************/
#define UMU_UARTBUF_LEN     50   
                                         
char UmuUartBuf[UMU_UARTBUF_LEN];               //收发数据的缓存。
char UmuUartFlg;    

//以下为内部变量
unsigned short UmuUartOffset;                   //数据的偏移量。
unsigned short UmuUartLength;                   //用于整理Uart发送字节长度.

const char UMU_UART_WAIT        =   (0x00);
const char UMU_UART_RX_OK       =   (0x01);        
const char UMU_UART_TX_ING      =   (0x02);
const char UMU_UART_TX_OK       =   (0x03);
const char UMU_UART_STOP        =   (0x04);

char UmuMode;
const char UMU_NORMAL_MODE      =   (0x00);     //标准模式
const char UMU_INSPECITION_MODE =   (0x01);     //检测模式

char UmuOutput;
const char UMU_NORMAL_OUTPUT    =   (0x00);     //标准输出           |
const char UMU_GAIN_OUTPUT      =   (0x01);     //增益输出           |
const char UMU_TEMP_OUTPUT      =   (0x02);     //温度输出           |
const char UMU_PRESSURE_OUTPUT  =   (0x03);     //压力输出           |-后一项的输出都包含前面一项的输出内容

//#define UMU_NORMAL_OUTPUT           (0x00)     //标准输出           |
//#define UMU_GAIN_OUTPUT             (0x01)     //增益输出           |
//#define UMU_TEMP_OUTPUT             (0x02)     //温度输出           |
//#define UMU_PRESSURE_OUTPUT         (0x03)     //压力输出           |-后一项的输出都包含前面一项的输出内容

const char UMU_NORMAL_OUT_LEN   =   (11 + 3);      
const char UMU_GAIN_OUT_LEN     =   (13 + 3);       
const char UMU_TEMP_OUT_LEN     =   (15 + 3);       
const char UMU_PRESSURE_OUT_LEN =   (18 + 3);    

char UmuState;
#define CAT1_RUNNING_F              (0x01)     
#define MOTOR_RUNNING_F             (0x02)     
#define BUZZER_RUNNING_F            (0x04)      


volatile unsigned long LPTIM1_OV_CNT;  //记录LPTIM1_CNT溢出次数

unsigned long UmuTimestamp1;    //时间戳1
unsigned short UmuTimestamp0;   //时间戳0










