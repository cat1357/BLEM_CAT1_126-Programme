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
char BleProcess;                     //准备下发或正在下发指令
char BleProcessing;                  //指令已经发给模组,模组正在执行指令,等待指令响应.
char BleProcessed;                   //退出指令操作前的指令.
char BleProcessingTime;              //记录模组执行指令时间(秒）。

//BleProcess
#define BLE_IDLE                      (0x00)
#define BLE_CMD_RESET                 (0x01)        //模组指令复位
#define BLE_PIN_RESET                 (0x02)        //模组引脚复位
#define GET_DEVICE_MAC                (0x03)        //获取设备MAC
#define GET_DEVICE_NAME               (0x04)        //设备名称查询
#define SET_DEVICE_NAME               (0x05)        //              设备名称设置  (不符则设置)
#define GET_ADV_INTERVAL              (0x06)        //广播间隔查询
#define SET_ADV_INTERVAL              (0x07)        //              广播间隔设置  (不符则设置)
#define SET_RAW_DATA                  (0x08)        //广播数据设置
#define GET_DEVICE_STATE              (0x09)        //设备状态查询
#define SET_DEVICE_STATE_BROADCAST    (0x0a)        //设备状态设置 - 02-切换到广播状态（无论什么状态，都切换到广播状态）
//#define SET_DEVICE_STATE_OFF          (0x0b)        //设备状态设置 - 00-关闭蓝牙（断开连接（如果处于连接状态)，关闭广播）  //由于蓝牙模组E66和E95的差异,不能统一采用切换广播状态
//#define SET_DEVICE_STATE_ON           (0x0c)        //设备状态设置 - 01-开启蓝牙（开启广播（连接状态下无效））             //而是如果连接状态,先关闭蓝牙,再开启蓝牙的方式.
#define BLE_GO_LISTEN                 (0x0d)        //BLE从广播状态被主机连接.
#define TRANSMIT_DATA                 (0x0e)        //发送数据,数据存放在UplinkFrame[]中
#define BLE_GO_SLEEP                  (0x0f)        //结束BleProcess,进入低功耗设置.

//Ble指令ID.
#define SET_DEVICE_NAME_ID            (0x07)        //设备名称设置.
#define GET_DEVICE_NAME_ID            (0x08)        //设备名称查询.
#define SET_ADV_INTERVAL_ID           (0x09)        //广播间隔设置.
#define GET_ADV_INTERVAL_ID           (0x0a)        //广播间隔查询.
#define SET_RAW_DATA_ID               (0x0d)        //广播数据设置.
#define SET_DEVICE_STATE_ID           (0x13)        //设备状态设置
#define GET_DEVICE_STATE_ID           (0x14)        //设备状态查询
#define GET_DEVICE_MAC_ID             (0x18)        //设备MAC查询.
#define BLE_RESET_RESTORE_ID          (0x19)        //模组复位和恢复出厂值
#define TRANSMIT_DATA_ID              (0x41)        //发送数据.
#define RECEIVED_DATA_ID              (0x42)        //接收到数据.

#define MAX_CMD_LEN                   (52)           //允许最大指令长度.
char BleFrame[MAX_CMD_LEN];                        //BLE指令.

#define DFT_E55_ADV_INTERVAL          (2000)        /*E55蓝牙模组，蓝牙广播间隔,单位,毫秒*/
