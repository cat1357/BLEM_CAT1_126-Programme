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
#define BLE_UARTBUF_LEN     200   
                                         
char BleUartBuf[BLE_UARTBUF_LEN];          //收发数据的缓存。
//char BleUartRxOk;                           //收到数据置位为1
char BleUartFlg;    

//以下为内部变量
unsigned short BleUartOffset;                   //数据的偏移量。
unsigned short BleUartLength;                   //用于整理Uart发送字节长度.
//char BleCMENotify;                              //平台下发的通知信息,0表示无平台下发的信息,
//char BleUartAckEnter;                           //响应Enter，即该参非0表示收到\r\n（回车并换行）就退出接收状态，无需等待OK或ERROR.

//#define PWRCTL_DELAY            7                //单位ms,休眠控制引脚延时时间.
#define PWRCTL_DELAY            10                //单位ms,休眠控制引脚延时时间.

const char BLE_UART_WAIT        =   (0x00);
const char BLE_UART_RX_OK       =   (0x01);        
const char BLE_UART_TX_ING      =   (0x02);
const char BLE_UART_TX_OK       =   (0x03);
const char BLE_UART_STOP        =   (0x04);
const char BLE_UART_RX_RSP      =   (0x05); 

//#define TAUART_WAIT                 (0x00)
//#define TAUART_RX_ING               (0x01)        //开始接收,接收中.
//#define TAUART_RX_OK                (0x02)        //收到待处理数据.
//#define TAUART_TX_ING               (0x03)
//#define TAUART_TX_OK                (0x04)        //此处可以调整和Cat1处理类似


//char frameStep;     //当前的帧步骤
//char bleCmdLen;     //指令长度
//char bleDataCnt;
//
//#define GET_START_BYTE         (0x00)       //获取起始符
//#define GET_CMD_ID             (0x01)       //获取指令ID
//#define GET_CMD_LEN            (0x02)       //获取指令长度
//#define GET_CMD_STATUS         (0x03)       //获取指令状态
//#define GET_RSP_DATA           (0x04)       //获取应答数据

char cmdId;
char cmdLen;