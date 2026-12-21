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

char Cat1Process;                     //准备下发或正在下发指令
char Cat1Processing;                  //指令已经发给模组,模组正在执行指令,等待指令响应.
char Cat1Processed;                   //退出指令操作前的指令.
char Cat1ProcessingTime;              //记录模组执行指令时间(秒）。

//Cat1Process步骤：
#define POWERED_CLOSED_OR_CAT1_IDLE (0)          //线路断电,或者处于指令空闲状态（指令已经执行，等待响应中的状态）
#define POWERED_OPEN                (2)          //线路上电
#define ON_PWRKEY_DOWN              (4)          //模组PWRKEY键按下      将PWR_ON/OFF引脚拉低2s ~ 3.5s
#define ON_PWRKEY_UP                (6)          //模组PWRKEY键弹开
//#define EXE_AT                      (12)         //                                           最大响应时间 5s
#define EXE_AT_IPR_                 (12)         //查询Cat1模组的波特率                         最大响应时间 5s
#define EXE_AT_IPR                  (14)         //设置Cat1模组的波特率                         最大响应时间 5s
#define EXE_AT_CGSN                 (16)         //获取IMEI号                                   最大响应时间 5s
#define EXE_ATE0                    (18)         //设置命令回显模式，0设置为不回显                最大响应时间 5s                    
#define EXE_ATI                     (20)         //返回产品标识信息                             最大响应时间 5s     
#define EXE_AT_CPIN_                (22)         //AT+CPIN? 查询是否识卡,READY:已识卡           最大响应时间 25s   可重复查询  （硬件正常，电信卡缺失会停在此步！！）
#define EXE_AT_CFUN_                (24)         //AT+CFUN? 选择UE的功能等级                    最大响应时间 25s   可重复查询
#define EXE_AT_CIMI                 (26)         //获取IMSI号，该指令要求在AT+CFUN=1成功后执行  最大响应时间 5s  
#define EXE_AT_CGATT_               (28)         //AT+CGATT?查询是否激活了网络                  最大响应时间 70s
#define EXE_AT_CGPADDR              (30)         //该命令返回设备IP地址                         最大响应时间 5s
#define EXE_AT_CSQ                  (32)         //获取信号强度指示                             最大响应时间 5s
#define EXE_AT_CEREG_               (34)         //查询网络注册状态                             最大响应时间 5s
//#define EXE_AT_CCLK_                (62)         //查询模块实时时钟（RTC）                       最大响应时间 300ms
#define EXE_AT_OPEN                 (36)         //打开Socket; 缓存模式下的UDP连接              最大响应时间 5s
#define EXE_AT_STATE_               (38)         //26H - AT+LIPSTATE?  查询Socket状态                 最大响应时间 5s
#define EXE_AT_SEND                 (40)         //发送十六进制字符串/文本数据                  最大响应时间 30s
#define EXE_SEND_DATA               (42)         //
#define EXE_SEND_DATA_QUERY         (44)         //发送十六进制字符串/文本数据                  最大响应时间 30s	
#define EXE_AT_RD                   (46)         //AT+LIPRD读取缓存消息                         最大响应时间 5s
#define EXE_AT_CLOSE                (48)         //关闭Socket                                   最大响应时间 5s
#define EXE_AT_POWD                 (50)         //模组指令关机                                 最大响应时间 5s
#define OFF_PWRKEY_DOWN             (52)         //模组PWRKEY键按下         将PWR_ON/OFF引脚拉低3.5s ~ 4s
#define OFF_PWRKEY_UP               (54)         //模组PWRKEY键弹开
#define KEEP_POWER                  (56)         //<<Lierda NT26-FCN&NT26-KCN系列模组_Q兼容指令_TCPIP应用指导_Rev1.0>> 推荐关机后维持电源12秒时间再下电
#define POWERED_CLOSE               (58)         //线路断电

#define EXE1_AT_IPR                 (60)         //针对ML307R，在9600波特率的基础上改波特率为9600，目的是调整自适应波特率模式为固定，便于获取模组的开机打印信息（自适应波特率不打印）     最大响应时间 5s
#define EXE_AT_CCLK_                (62)         //查询模块实时时钟（RTC）                       最大响应时间 300ms

/*NbProcessingTime 时间分配*/
#define SEND_INTERVAL               (15)           /*SEND指令的执行间隔*/
#define THE_REST_INTERVAL           (5)            /*除SEND指令外的其它指令执行间隔,此参数不能小于3，因为设置上电间隔等都是2秒*/

//#define START_DURATION              (15)         /*复位指令持续时间*/
//#define CFUN_DURATION               (25)
//#define CEREG__DURATION             (70)
//#define NMSTATUS_DURATION           (15)           
//#define SEND_DURATION               (45)
//#define READ_DURATION               (15)           
//#define THE_REST_DURATION           (15)

/*Pres.UpLocation*/
//一: 网关主动上报数据,后台收到上报数据后下发指令,下发指令可能类型: 1.NB模组的AT指令; 2.BLE模组的执行指令(如: 扫描广播信息指令); 3.需要透传给指定表的数据; 4.网关参数设置数据
#define COMPLETED_UP                (0)           /*上传结束，无待上传数据*/ 
#define START_FRAME_UP              (2)           /*定时间隔上传*/ 

//二: 下发数据不符合要求上报
#define NBDOWN_INFO_ERR_UP          (12)          /*下发指令中的指令非法,不允许执行更改波特率为非9600的指令,避免造成不可逆的误操作*/ 

//三: 执行NB指令,BLE指令过程可能出现的异常 
#define BLE_ACK_FRAME_UP            (20)          /*BLE响应异常上报*/
#define BLE_NO_ACK_UP               (21)          /*BLE指令无应答上传*/

//四: 成功执行
#define ADV_DATA_UP                 (30)          /*表端ADV数据上报*/
#define BLEM_DATA_UP                (31)          /*表端指令应答或透传数据上报*/
#define SET_PARA_SUCC_UP            (32)          /*参数设置上传*/ 

#define UMU_INFO_ARRAY_UP           (35)

//五: 上传结束帧
#define END_FRAME_UP                (40)          /*结束帧,上传发起后必须以结束帧结束本次上行,目前的通过结束帧可以获取平台的交互指令*/ 

#define MAX_REQ_INTERVAL_SEC        (3932100)     /*最大上报间隔秒数*/
unsigned long Cat1ReqTimer;                       /*Cat1上报请求计时器*/

char LeftoverUpTime;                              /*Nb剩余补发次数.*/
#define DFT_RELINK_TIME             (2)           /*参数为2表示补发2次,(共3次上传)上传数据后,如果没有收到云端应答,则补发上行的数据,如果是透传其它平台的数据,补发次数设置为0*/
 
typedef struct
{   // 
    char Sort;                                     //下行数据的种类区分,0x01表示下行BLE指令,BLE去执行;0x02表示下行的数据为透传给表的数据,0x03表示参数设置, 其它数据都为无效数据.                                                             //info[]数据,如果是ble指令,则必须满足指令格式, 如果是透传给表端的数据,则格式为Mac[6] + data[20].
    char Mac[6];                                   //表端BleMac,Text如果是透传给表端的数据,需要携带Mac参数,如果是BLE指令,则Mac不关注.
    char Info[70];                                 //BLE指令或透传数据或待设置参数,已知最长可能指令为设置扫描参数-52byte.
}NbDownInfo;                                        //数据下行结构
NbDownInfo NbDown;
#define MAX_NB_DOWN_INFO_LEN        (77)            //NbDownInfo最大允许长度,超出认为是无效数据.  

#define SORT_NULL                   (0x00)          //无效的Info,针对通过nb模组下行的指令,验证无效后需要反写NbDown.Sort.                  
#define SORT_BLE_CMD                (0x01)          //BLE指令
#define SORT_PASS_DATA              (0x02)          //透传数据
#define SORT_SET_PARA               (0x03)          //参数设置,Info[]中依次携带ReqInterval,ListenTime,ConnectTime

//
#define FRAME_BUF_LEN               (64)
#define DATA_BUF_LEN                (27)            //数据长度之所以是27字节,因为是网关获取扫描数据,整体截取的就是27字节,bleMac-[6B]，rssi-[1B]，bleUp[20B] 
#define MAX_ARRAY_LEN               (2)             //广播数据的最大行数.

typedef struct
{   //
    char Frame[FRAME_BUF_LEN];                               //BLE指令或者BLE指令应答缓存,[0]=0x04.[1]=0xFC,表示数组中的数据有效.
    char Data[DATA_BUF_LEN];                                 //BLE连接从机获取到从机的数据缓存.
    char Array[MAX_ARRAY_LEN][DATA_BUF_LEN];                 //缓存扫描获得的表端广播数据,或者缓存读取的数据.
}BleBuf;
BleBuf Buf;

char AdvArrayLen;          //0表示Data2[][]中没有数据,1表是1条数据.

//typedef struct
//{   //   
//    unsigned int writeUUID;           //特征值权限为write的特征值UUID
//    unsigned int notifyUUID;          //特征值权限为notify的特征值UUID
//    char addr[6];                      //实时连接中的设备地址.
//    char role;                         //该链接中本机的主从角色, 0-本机是从机 1-本机是主机  
//}realConnectedPara;                     //实时链接参数.
//realConnectedPara connected;      

