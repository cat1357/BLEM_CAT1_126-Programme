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
#define CAT1_UARTBUF_LEN     400   
                                         
char Cat1UartBuf[CAT1_UARTBUF_LEN];          //收发数据的缓存。
char Cat1UartRxOk;                           //收到数据置位为1
char Cat1UartFlg;    

//以下为内部变量
unsigned short Cat1UartOffset;                   //数据的偏移量。
unsigned short Cat1UartLength;                   //用于整理Uart发送字节长度.
char Cat1CMENotify;                              //平台下发的通知信息,0表示无平台下发的信息,
char Cat1UartAckEnter;                           //响应Enter，即该参非0表示收到\r\n（回车并换行）就退出接收状态，无需等待OK或ERROR.

//const char CAT1_UART_WAIT        =   (0x00);
const char CAT1_UART_RX_ING      =   (0x00);
const char CAT1_UART_RX_OK       =   (0x01);        
const char CAT1_UART_TX_ING      =   (0x02);
const char CAT1_UART_TX_OK       =   (0x03);
const char CAT1_UART_STOP        =   (0x04);
const char CAT1_UART_RX_RSP      =   (0x05); 
