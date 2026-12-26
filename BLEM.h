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
              2023.3.28：微调NB操作复位流程，上电复位,定时上报复位（如果复位），这两个复位需要从新进行小区重选，其它复位不进行小区从选，升级版本为U121
              2023.4.18：增加月用量返回,升级版本为U1.22
              2023.5.8: 按照光光的要求,调整了阀门到位的判断时间,升级版本为U1.24
              2023.5.13: 修复BleProcessed赋值,仅BLE_RESET_9600会被赋值到BleProcessed,升级版本U1.25
              2023.5.16:  MotorCtrlModule.c中调整时间,char忘记调整成int,阀门动作会出现异常,升级版本为U1.26
              2023.5.25: 经光光提醒,把MotorCtrlModule.c中开关阀门调整成和RFT5程序一致,一检测到到位,就立即退出.升级版本为U1.28
              2023.5.25: 增加二级低压明确上报,二级低压不操作指令,保持版本为U1.28
              2023.5.30: 为了干电池和锂电池在电压监测上,ADC由原来的VCC参考改为内部参考,硬件电阻需要从新匹配,电阻R4=680K,R5=200K,升级版本为U1.30
              2023.6.1: 新增BLEM2D款程序,新增同时,微调了BLEM2.c,升级版本为U1.31
              2023.6.2: 如果需要任何情况下都打开阀门,通过功能选项设置,还有CtrlBit清除保护关阀,就可以做到! 这样在保证安全的基础上,增加远程控制的灵活性,升级版本为U1.32
              2023.6.6: 程序默认接入电信AEP平台,升级版本为U133
              2023.6.14: 电信OC平台有插件,比AEP平台会多3个字节,在收到数据处通过OC_PLATFORM进行区别对待.
              2023.6.20: 改进磁攻击判断时间为3秒,升级版本为U1.34
              2023.6.25: bt为0.125秒中断,微调脉冲判断参数,使得更为合理,升级版本为U1.35
              2023.5.28: NB上报原来采用倒计时模式,更新上报间隔未能及时刷新上报,改正计数,调整间隔需要立马生效.升级版本为U1.36
              2023.7.16: 改监测FalseStatus不同进行NB上报为基表实际产生故障了才进行故障上报,这样排查了管理指令操作的影响,使得NB和BLE操作更为独立,
                         剩余报警标识和透支标识必需在每脉冲扣减中置位；在充值(运行模式改变)或报警，透支参数改变中都可以复位。升级版本为U1.37
              2023.7.17: 改上电初始化数据位置,电压检测应该在NB上报时候测试,原来在BLE动作时检测有考虑不周的地方,
              2023.7.18: 调整故障屏显示,确保和NBTO的兼容,升级版本为U1.38,开始整体测试
              2023.7.19: 设置报警值参数为0xff表示不报警,这样才周全,否则无限透支都需要伴随报警声 ^-^!,升级版本U1.39
              2023.7.21: 微调蓝牙报警器绑定和检测的处理动作,升级版本为U1.40
              2023.7.24: 西美IC卡也兼容进来,NB指令确定开启ATE1,表端主动上报调整到发送前实时装载数据, 升级版本为U1.41
              2023.7.24: 调整阀门端口线序,期望和西美的匹配,升级版本为U1.42,样品寄出!
              2023.8.2; 微调协议,去掉磁攻击次数,扩大OptionalFunc到一个字.升级版本为U1.43
              2023.8.3: 程序默认支持接继电器输入的报警器,功能选项默认关闭,
                        简化了单干簧管判定程序,默认丢0.5方气,判定为干簧管坏,如果启用单干簧管计数,考虑被判定为坏的干簧管突然恢复正常的情况,
                        表号推荐8位数字,小于等于99999999的表号,自动切换为单屏表号,升级版本为U1.44
              2023.8.4: ASK_BUY_F,REMAIN_RUN_OUT_OF_F处理做了优化,透支量从大改小实现及时关阀,升级版本为U1.45
              2023.8.6: 卡片做了优化,给鞍山安然的样品,升级版本为U1.46
              2023.9.7: 上电初始显示异常04感觉不妥,容易让用户误解,改显示异常00,卡片处做了微调,卡片完成操作前做二级故障管理,升级版本为U1.47
              2023.9.9: 报警器上报信号做调整,绑定和检测仅通过蜂鸣器提示,只有实际报警才做报警处理,不随意关阀,保持版本为U1.47
              2023.9.15: 对于BLE复位处理,做了软件复位和硬件复位的区分,软件复位失败的才使用硬件复位,升级版本为U1.48
              2023.9.20: 对于串口,不能简单的考虑串口故障复位处理,而是要细分模组RX引脚还是TX引脚问题,因为存在MCU能收到复位信息,但不能处理指令的情况,微调了NB的指令流程,
                         以往的版本,如果NB的RXD端口虚焊,则会进入无限复位的情况,这里改正,升级版本为U1.49 
              2023.9.27: 为了和nonmagnetic表故障代码兼容,调整了故障位顺序,升级版本为U1.50
              2023.10.10: 鞍山安然准备测试本款程序,思考再上,还是想新旧协议兼容,并尽可能和NBTO兼容,升级版本为U1.51
                          程序容量限制,卡片部分,去掉报警量,最大购买量等参数,这些参数可以通过NB实现.
              2023.10.11: 调整USER_CARD_SEG上报结构,卡片考虑计量和阶梯两种模式,和表的功能更为契合,升级版本为U1.52
              2023.10.13: 经过考虑,还是决定精简卡片,合并初始化卡和超级初始化卡以节约字节,升级版本为U1.53
              2023.11.1: 为配合无磁表数据段NON_MAGNETIC_SEG上报中通过Pres.UpExplain体现初始化信息,调整Pres.UpExplain定义,增加INIT_PRES_UPLINK,升级版本为U1.54
              2023.11.2: 蓝牙广播数据设置模式为掉电保存模式,这样能保证广播数据的正确性,否则掉电情况下,会显示LSD的默认数据,升级版本为U1.55
              2023.11.3: 更新BLEM协议,ADV_SEG统一格式不按clientId是否为0加以区分,保持版本为U1.55
              2023.11.3: EXE_AT_CGSN不能执行成功进行独立判断,如果停在EXE_AT_CGSN表示NB_RXD端口和MCU之间线路问题,升级版本为U1.56
              2023.11.4: 精简程序,去掉EXE_LISTEN_CTM2M步骤,升级版本为U1.57
              2023.11.8: 改进BLEM协议，增加带回参数SmallImpCnt，这样能做到液晶显示和后台数据完全对应！（很好），升级版本为U1.58
              2023.11.14: 给佳利的样品外接的报警器接口匹配的R56电阻未焊接，去掉LEAK_SIGNAL_P端口功能，按键增加防抖动处理，升级版本为U1.59
              2023.11.30：给HBHT样品，兼容水表，升级版本为U1.60
              2023.12.26: 为解决iso和andriod手机在BLE上返回的deviceId不同的情况，改动底层设计，以MeterId为主键，同时兼容两类手机，升级版本为U1.61
              2024.1.4：气表和水表的液晶字符长度部分，程序做了兼容，显示表号处有区别，升版本为U1.62
              2024.1.7：后续HHM302芯片的默认波特率为115200，这里要做兼容，原始模块首次上电要改波特率为9600，升级后的版本为U1.63
              2024.1.8: 水表和气表液晶（长度8和7）在设置表号处没有区分开，都按8位设计，这里做改进，改进后版本为U1.64
              2024.1.11：调整共用函数到_sub.c,BLEMC同步做了改进，升级版本为U1.65
              2024.1.12: 调整BASE_INFO_SEG结构，带入cardId，便于刷卡首次就能成功上报,升级版本为U1.66
              2024.1.16: BLEMC中在转移卡换出和初始化卡位置增加NB上报，第一时间反馈到后台，升级版本为U1.67
              2024.1.19:未开户的情况下，主动显示循环显示模组异常，开户后，不展示给用户，可通过按键查看，保持版本为U1.67
              2024.1.19：对于EXE_AT_CTM2MREG执行失败，不进行复位操作，如果是未注册的表或者是电信卡到期的表就会进行重复复位了，给鞍山安然的100个表会出现此问题，前提的电信卡到期。
                        这里做修复，升级版本为U1.68
              2024.1.20: 程序兼容从老系统计量表转移数据到新表，升级版本为U1.69
              2024.1.23: 改进AskBuyX_= 0，表示不设置报警值，这样可以确保无限透支的表通过设置报警量0，透支量0xff得以实现，升级版本为U1.70
              2024.1.25: 对于BLEMC款，用户卡开户或者转移卡换入要进行ClientId判断，必须确保公司号范围小于0x0fff，升级版本U1.71
              2024.3.15: 改获取IMEI号为获取IMSI做为默认表号,IMSI号上报到后台,这个是让电信帮助查询信号的依据,另为节约字节，去掉一级低压关阀可选项，该功能无大用，而且可通过后台交互，升级版本为U1.72
              2024.3.28: 微调磁攻击判断,由局部变量attack改成全局变量判断,保持版本U1.72
              2024.5.1: 用户卡开卡,无线远程开卡,总之有可能是首次上报的,都上报ADV_SEG,后台的处理,也只有是ADV_SEG才可进行首次存入tb_blemmeterdata数据,其它SEG,都只是更新(无磁表为NON_MAGNETIC_SEG为首次插入),升级版本为U1.73
              2024.5.6: 本来在初始化卡,测试卡屏蔽了故障管理操作以节约字节空间,结果导致刷测试卡居然不开阀,改进,升级版本为U1.74
              2024.5.7: 程序主循环前面部分还没执行完,就进入bt部分,导致AT指令混乱,程序出现错误,现修改,升级版本为U1.75
              2024.5.14: 发现BLEMS的MeterId如果和BLEMC一致,都取值IMSI,这会导致初次上电产生的ADV_SEG中的MeterId会为0,烧写好程序立即BLE扫描就会出现表号为0的情况,改回取值BLE_MAC做为MeterId的方式,保存U1.75版本
              2024.5.30:  为了方便安然的测试,加入每个霍尔吸合一次,立方米字符闪一下功能,升级版本为U1.77  
              2024.6.12: 程序兼容NB86芯片,模组进入低功耗后端口设置不同,通过获取模组固件版本,区分出是NB86还是NB862,然后区别处理,升级版本为U1.78
              2024.6.17: 改进EXE_AT_CFUN0故障判断,使得NbProcessed指向EXE_AT_CFUN0前一个指令,升级后版本为U1.79
              2024.7.10：更改底层协议ADV_SEG上报结构，适当缩短表号长度，用于Voltage参数返回，具体见协议，升级版本为U1.80
              2024.11.11: 低压掉电判断，由原来的5秒判断改为3秒判断，关阀时间由原来的1.5秒提升到1.7秒，上电时间由原来的5秒充电提升到7秒，升级版本为U1.81
              2024.12.25: 兼容了利尔达的MB26模组，升级版本未U1.81
              2025.1.13：全部完成，开始细节测试，升级版本为U1.82
              2025.1.15: voltage在上报前进行赋值，正常电源对应6.06V；一级低压对应5.05V；二级低压对应4.81V，升级版本为U1.83
              2025.2.20：串口是软串，bt设置为1/8秒，这样不知道是否影响软串，尽可能和4133版本一致，多测试软串，升级版本为U1.84
			  2025.3.3：CAT1模组设计初就兼容LSD和华弘的，ADV_NEW_SEG上报，便于后续的可能查看升级版本为U1.85
              2025.3.5：改正了电压的赋值匹配，应该赋值电压的ADC值
              2025.3.7：为避免二级低压后，旧电池电压回升导致反复上下电，在bt中判断电池上电部分增加了开模组操作，要求模组开启情况下，5秒高电平
              2025.3.17：二级低压的判断去掉一级低压后的天数判断（一级低压后15天强制二级低压），这样和BLEM_NB保持一致
              2025.4.3：当前的低压检测是通过比较器判断，比较器参考电压选择为1/2VCC，设想，通过更换参考电压为二级管（Diode reference is selected），是不是就可以不受制于输入电压，从而锂电，干电都可以？
                        实际测试结果是，当更换了稳压芯片后，设定的电压值也会影响，这样更改就无意义，保持原来的设置，维持一贯性，这次低压测试的两个表，当前设置下，（680K x 3）一级低压为5.11V，二级低压为4.83V
                        维持本设置，保持不变.

              2025.4.19: 注意UartTxStr函数的确认，！！
              --目前处于测试状态
              2025.4.20. UartModule.c中，采用UartTxStr_中的内容，即采用普通端口处理Uart发送，升级版本为1.86
              2025.4.21: 由于Cat1模组本身就是从上电开始的，复位操作意义不大，去掉复位操作。
              2025.4.23：原来判断掉电的参数时间为1.5秒，导致采用双鹿电池测试实验出现，电池还有电，但报二级低压，又马上上电恢复的情况，现在把时间改成和ASAR普通款一致的参数即4.5秒判断，升级版本为1.87
              2025.6.25：调整ADV_SEG中上报的Flg参数，用于区分430还是HC32L136芯片    
              2025.7.10： 上报数据带入    PrevCat1Processed      升级版本为U1.87
              2025.7.16：Pres内部数据调整，整理出VolData数据，用于掉电保存，保存到单独的FLASH_D,原来的FLASH_A,FLASH_B不参与掉电保存，增加数据可靠性，升级版本为U1.88
              2025.11.25：掉换BLEMCS_CAT1136_V15b_DLHA_Def.h的阀门端口，以匹配华通王工提出的要求，整理防爆样品，确定版本为U1.89
              2025.12.6：调整探测器数据协议，升级版本为U1.90
              2025.12.20：BLE最长连接时间由原来的1分钟调整成9秒，这样探测器首次连接失败后，可以更快的重新连接升级版本为U1.91
              2025.12.29: FalseStatus中增加了BLE_MODULE_ERR_F，DET_CHECKIN_ERR_F，响应功能都做了添加，包括液晶代码，升级版本为U1.92
              2025.12.30: 舒总希望，显示购入后直接显示剩余，要看剩余，自己按键查去 ，改！按舒总要求
              2025.12.31：UnlinkTrigger时间微调，每1小时表端冗余60秒，升级版本为U1.93  
              2026.1.12：去掉每小时冗余60秒，设定未连接上报参数时，要考虑冗余时间.
                         经过思考，测试，发现如果累计，剩余显示两位小数，会存在一些细节问题，比如百分位不能被转移卡转移，计量阶梯转换百分位也会被丢弃，如果用户通过液晶看到了百分位数据，就会多一些不必要的解释，后续正常情况不开启两位数显示.
                         结束帧如果收到应答，则清DetPass[]数据，如果没有新的DetPass产生，则避免重复发送.升级版本为U1.94
              2026.1.13:重新编码ADV_FLG中的低2bit，希望能更准确反应报警器状态，保持版本为U1.94
              2026.1.14:增加BLE_OPERATE_ENABLE功能项，这样就完全把CAT1，BLE，ICCARD整后到一个程序，保持版本为U1.94
              2026.1.17:更新表内时钟时，对于年阶梯/月阶梯模式，考虑阶梯累计量的跨年/跨月清0，一级管理也可清蓝牙模组故障，保持版本为U1.94
              2026.1.18：调整前面的更改，更新表内时钟，不考虑跨结算日清StepTotalV数据，而是通过控制位CLEAR_STEP_TOTAL_V单独控制，保持版本U1.94
              2026.1.20: 在主循环中进入休眠和rtc中退出休眠的判断加入BleProcess == BLE_IDLE 和 BleProcess != BLE_IDLE 的判断，升级版本为U1.95
              2026.1.22：应舒总要求，异常Cat1Processed屏显示中增加Rssi内容，保持版本为U1.95
              2026.1.23: 优化BleUartModule.c,Cat1UartModule.c在同一个项目中，实现通过配置文件能够灵活匹配LPUART0和LPUART1
              2026.1.24: 微调CAL_DATA_SEG字段结构，去掉UpExplain（后台解码采用默认值4），把second补充上，返回当前表内的完整时间，升级版本为U1.96
              2026.1.25：优化年阶梯，月阶梯结算处理，以往的方法校时可能导致跳过结算日的情况，默认时钟正常的情况，年阶梯每年的1月1日，月阶梯是每月的1日，但考虑个别表，结算日未正常上电，在非结算日换上电池，如果日期已经跨结算日，程序不是立即结算，而是推迟到下一个0时0分0秒结算 
                         调整CAL_DATA_SEG字段结构，增加StepStartYear, StepStartMonth返回，后台记录结算日期,保持版本U1.96
              2026.1.26: 再优化CAL_DATA_SEG，加入了结算日的日（day），保持版本U1.96
              2026.1.29：今天匹配BLEM_W4_V12硬件，发现LCDModule.c中LCD_POEN1寄存器设置的参数异常，导致功耗偏高。
              2026.1.30：按键，IC卡触发，都去掉外部上拉电阻，改用芯片内部上拉，增加禁止按键上报功能，预防性功能，希望以后用不到，保持版本U1.96
              2026.1.31：LCD找到了端口设置的小问题，那还需要设置VLCD1-VLCDH为模拟状态吗？设置成数字状态，并对比显示，升级版本为U1.97
              2026.2.2:为了便于正式版本测试阶梯功能，需要能关闭自动校准时间功能，所以增加标识位AUTO_TIME_CAL_ENABLED，默认情况下，自动校准时间是开启的，维持版本U1.97
              2026.2.3：POWER_LOW1_VOLT，POWER_LOW2_VOLT各增加0.05V，参数值变成475，455. （2026.2.13改477，455）
              2026.2.6：经考虑，阶梯模式互相转换，无论是卡片还是指令，都重新进行结算，这样卡片端也能和以前的一致。
              2026.2.7: 无论阶梯还是计量模式，CAL_DATA_SEG统一上报，这样不遗漏阶梯转计量的最后一次结算，StepTotalV仅在阶梯模式下统计。
              2026.3.26：显示阶梯量-单价屏，郭提供的液晶对应的段码为“状态”“单价”，改进去掉“状态”和“单价”，后续会增加信号强度的显示.
			  2026.4.7：和舒总交流后，决定把低压报警参数再往上抬一点，一级低压设定为4.85v，二级低压设定为4.65V
              2026.4.12：报警器断电，到时间表端会第一时间上报离线，如果接上报警器，会第一时间显示在线，可能由于报警器刚进行完成连接，马上启动CAT1上报
                         可能是因为CAT1模组上电不稳，获取CAT1模组启动开关不稳，导致异常停在EXE_AT_IPR指令，在BT中EXE_AT_IPR_中优化，启动三次补发机制，升级版本U1.98
              2026.4:25: 去掉BLE_OPERATE_ENABLE选择，通过Module中的参数来判定，只要头文件中包含了蓝牙模组（EXIST_BLE_MODULE），就处理蓝牙部分的程序否则就不处理蓝牙部分程序，升级版本为U1.99
              2026.4.27:改变数据上报和数据下发的表现手法，----> 表示按键上报数据；<---- 表示数据下发（接收到云端应答）
              2026.4.28: 本来开卡后的表不主动显示CAT1模组上报异常，经舒总要求，有故障就显示。如果Cat1模组执行异常，rssi显示99
              2026.5.7：增加数据上报动态显示，去掉Cat1模组执行异常，对rssi的强行赋值，升级版本为2.00
              2026.5.11：在液晶动态显示上报时，如果短按切屏后，要尽快动态显示；保留了常规的自动循环显示，便于用户采用手机录屏；常规显示单屏显示时间由5秒调整为4秒；按键长按时间由2.75秒调整到3秒；升级版本为U2.01
              2026.6.4：LCD_T10163A/LCD_784627D这两款液晶，显示负号，从右7位数字从新放回右8（左1）位置，目的是尽可能的显示一个更大的负数，版本保持U2.01
              2026.6.5：SNSR_MIN_VALID_TIME = 40时，通过风机测试，风机过快会不报霍尔坏故障，调整40到20.
              2026.6.8：液晶循环显示处做微调，未开户的表，排除提示报警，透支报警，报警器离线不循环显示，开户的表排除报警器离线不循环显示，其余，只要存在故障就循环显示，便于发现问题。
                        前期可能考虑BLE模组可开启，可关闭，所以可清，现在调整为蓝牙故障，一级管理不可清
                        CAT1上报故障屏不兼容显示BLE异常故障，BLE异常有固定的BLE_MODULE_ERR_F标志
                        如果存在BLE_MODULE_ERR_F，长按按键要进行BLE的初始化操作，看能否清故障
              2026.6.9：调整故障屏显示，BLE_MODULE_ERR_F故障用第7位显示，便于兼容水表款液晶.
                        OptionalFunc选项调整跟随一个二级管理指令，避免选项调整导致阀门自动开启. 升级版本为U2.02
              2026.8.19：舒总客户正式使用，脉冲采集参数兼容了6方的大表，采用舒总自己的域名，升级版本为U2.03
              2026.8.23: 在用户卡开卡和换表卡换入数据时都对CardId进行审核，要求CardId小于等于0xFFFFFF，否则和数据上报cardId协议有冲突，改进后升级版本为U2.04
              2026.9.8: CtrlBit中增加SET_POWER_LOW_1ST，作为备用选项，预留给后台灵活调整一级低压报警的可能,保持版本为U2.04
              2026.10.13：原来禁止按键功能标识是登记在SystemStatus中的，现在改到FalseStatus，也即如按键被禁止，后台能第一时间看到，液晶有提示代码显示，固定禁止时间为4小时，可以通过重新上电解除禁止。
			  2026.10.17：有一个测试表，曾经做过BLE串口异常测试，串口修复后，发现新的问题，该模块能正常进入广播状态，但探测器打卡连接该表或者小程序连接该表都不能正常通讯了，（小程序提示异常：writeBLECharacteristicValue:fail parameter error: parameter.characteristicId should be String instead of Null;）
                         BLE模组复位不能解决该问题，但是，对BLE模组通过指令恢复出厂值后，整个表模块恢复正常。这么看恢复出厂值的修复能力还是大于复位重启功效。为了模组更可靠，权衡后决定BLE_CMD_RESET指令执行恢复出厂值操作; 升级版本为U2.04
              2026.10.20：更改版本显示界面，"025-2.04" 表示口径25,版本U2.04，25对应G10，G16，G25口径，版本保持U2.04，此版本寄了3个样品给华通解工做型评。
              2026.10.27：从新规划版本号的返回，即版本号要带回原来有的版本信息外，要带回基表口径大小信息，仔细考虑，兼容以往版本，能明白，不干扰，定起始版本为5
              2026.12.16:调整协议中的CtrlBit，由原理的1个字节到2个字节
*****************************/
//版本信息在后台为1byte数据，范围为[0,255]，查了所有的历史版本记录，在用的版本区间为[166，204]
//百位用来表示公称流量档位：Nominal Flow对应值，受数据范围限制，仅3档0，1，2
//十位和个位对应软件版本 
#define SOFT_VERSION                (FLOW_VERSION * 100 + 5)   /*软件版本范围[5,55]*/ 

#define DFT_REQ_INTERVAL            (1440)            /* 60 x 24 = 1440；ReqInterval对应的单位是分钟.*/

unsigned short MainLoopOption;                        /*用于指示主循环操作内容*/

/*unsigned short MainLoopOption*/  
#define DO_ONE_VALID_IMP            (0x0001)          /*一个有效脉冲的处理*/    
#define DO_MAGNET_ATTACK            (0x0002)          /*磁攻击保护*/
#define DO_SNSR_BREAK               (0x0004)          /*干簧管1坏*/
#define DO_WDT_FEED                 (0x0008)          /*WDT喂狗操作*/
#define DO_POWER_ON                 (0x0010)          /*上电*/
#define DO_POWER_LOW_1ST            (0x0020)          /*处理一级低压*/
#define DO_POWER_LOW_2ND            (0x0040)          /*处理二级低压*/
#define DO_KEY_SHORT_PRESS          (0x0080)          /*按键短按*/
#define DO_KEY_LONG_PRESS           (0x0100)          /*按键长按*/
#define DO_BINDING_ACK__            (0x0200)          /*绑定操作时应答*/
#define DO_REFESH_DISPLAY           (0x0400)          /*刷新显示*/
#define DO_BEEP_LONG                (0x0800)          /*蜂鸣器长声*/
#define DO_BEEP_SHORT               (0x1000)          /*蜂鸣器短声*/  
#define DO_LEAK_SIGN_CTRL           (0x2000)          /*泄漏信号控制操作*/
#define DO_OPERATE_CARD             (0x4000)          /*刷卡操作*/

/*Pres.Module*/
#define BLE_S_MODULE                (BIT0)            /*BLE标准透传模组*/
//#define BLE_MS_MODULE               (BIT1)          /*BLE主从一体模组 - 暂不启用*/
//#define NB_MODULE                   (BIT2)          /*NB模组*/
#define CAT1_MODULE                 (BIT3)            /*CAT1模组*/

/*Pres.RunningMode*/
#define VOLUME_MODE                 (0x00)            /*计量模式，确切的说指定位不等于f，即认为是计量模式*/
#define MONTH_STEP_MODE             (0xf0)            /*月阶梯模式*/
#define YEAR_STEP_MODE              (0x50)            /*年阶梯模式*/

/*Pres.OptionalFunc*/ 
#define AUTO_TIME_CAL_ENABLED       (0x0002)            /*自动校时使能，置位后，模块通过AT指令从CAT1模组获取时间并校准，原则上，都启用自动校时，但这导致阶梯功能不可测试（测年阶梯不可能等一年啊），所以加开关，使正式程序能测！*/
#define LEAK_PORT_ENABLE            (0x0008)            /*气表: 泄露报警器硬件端口使能*/
//#define BLE_OPERATE_ENABLE        (0x0010)            /*蓝牙模组使能,去掉蓝牙模组使能功能,只要携带了蓝牙模组，蓝牙就自动开启*/
#define MOTOR_ARRIVE_ENABLE         (0x0020)            /*水表: 马达的到位开关启用功能*/
#define PREVENT_RUST_ENABLE         (0x0040)            /*水表: 阀门防锈功能使能，每月1号启动开关阀门一次，锂电水表使用*/
#define SNSR_BREAK_CLOSE            (0x0080)            /*干簧管坏故障主动关阀*/
#define MAGNET_ATTACK_CLOSE         (0x0100)            /*磁攻击故障主动关阀*/
//#define CHOOSE_ASK_BUY_CLOSE      (0x0200)            /*选择提示值关阀   此功能在NB版XJ鼎信客户有使用，该位不轻易使用*/
//#define POWER_LOW_1ST_CLOSE       (0x0400)            /*选择一级低压关阀*/
#define POWER_LOW_2ND_CLOSE         (0x0800)            /*二级低压需要关阀*/
#define CARD_OPERATE_ENABLE         (0x1000)            /*IC卡操作使能*/
#define LCD_DIS_ON_CEASELESS        (0x2000)            /*气表: 液晶常显 - 液晶不间断长显*/
//#define SNSR_SINGLE_CNT_ENABLE    (0x4000)            /*气表: 计量模式下单干簧管计数使能*/
#define FIXED_EFFECT_BIT            (0x8000)            /*OptionalFunc固定生效位,携带该位的参数,才能正常被更新到表端*/

/*Pres.FalseStatus*/
/*所有故障信息的位置不能随意调整,故障代码占1.5字节,低位0.5字节留给组合使用*/
//BIT0,BIT1,BIT2,BIT3禁止使用.
#define BLE_MODULE_ERR_F            (0x0001)          /*BLE模组异常*/         
#define DET_CHECKIN_ERR_F           (0x0002)          /*DET打卡异常*/ 
#define DET_OFFLINE_F               (0x0004)          /*报警器离线状态，置位表示报警器离线，如果有报警器连接表，复位该标志位，表示报警器在线*/

/*
NB模组的BLEM_302和BLEM_862,以及CAT1模组的BLEM_CAT1_415程序，FalseStatus的低4bit都是null
现在需要增加BLE模组异常和DET打卡异常，在表端程序之所以增加在FalseStatus而不另起变量，是为了复用FalseStatus变化上报功能
但上报位置，因为协议已经再用，只能通过AdvFlg位上报，后台的解码也只能解码在AdvFlg中，因为FlaseStatus有多个SEG会上报，不方便改底层协议，也没有必要
*/
#define POWER_LOW_2ND_F             (0x0010)          /*二级低压*/          //POWER_LOW_2ND_F
#define FLASH_DATA_ERR_F            (0x0020)          /*数据存储出错*/      //FRAM_DATA_ERR_F,这两个故障位,和nonmagnetic同,因nonmagnetic字节限制,此处不可随意调整.
#define MAGNET_ATTACK_F             (0x0040)          /*强磁标志, 磁攻击去除后,按键可开阀*/
#define SNSR_BREAK_F                (0x0080)          /*干簧管1坏*/
#define ASK_BUY_F                   (0x0100)          /*累计使用量到达设定的报警值*/
#define REMAIN_RUN_OUT_OF_F         (0x0200)          /*表内剩余量（金额）使用完标志*/
#define POWER_LOW_1ST_F             (0x0400)          /*一级低压*/
#define MANAGE_CLOSE_F              (0x0800)          /*管理关阀，要有管理指令清除故障状态。*/
#define VALVE_LEAK_F                (0x1000)          /*阀门泄露*/
#define PROTECT_CLOSE_F             (0x2000)          /*保护关阀，为防止故障管理后阀门直接开启，此标志通过长按按键或者小程序管理清除*/
#define CAP_LEAK_SIGN_F             (0x4000)          /*捕获泄漏信号*/
#define DISABLED_KEY_F              (0x8000)          /*禁止按键,预防按键失效，导致不停上报的可能（特别是触摸按键）*/

/*Pres.SystemStatus*/
#define KEY_PRESSING_F              (0x0001)          /*按键处于被按下状态*/
#define CAT1_UPLINKING_F_x          (0x0002)          /*CAT1模组上报中，按键时如果模组是休眠状态，则置位，上报完成（收应答结束）*/
#define VOLUME_SNSR_SIGN_F          (0x0004)          /*半个脉冲*/
#define USER_USED_F                 (0x0008)          /*用户使用标志*/ 
//#define UPLINK_UMU_ARRAY_F          (0x0010)
#define BLE_CONNECTING_F            (0x0020)          /*BLE连接中*/
#define GET_COULD_RSP_F             (0x0040)          /*收到云端应答标志*/
#define MOTOR_STATE_OPEN_F          (0x0080)          /*马达状态开标志，置位为开，复位为关*/
#define NEW_USER_CARD_F             (0x1000)          /*新上位机系统制作的用户卡（增加只读效验）*/
#define DISABLED_KEY_UPLINK_F_x     (0x2000)          /*禁止按键上报,预防按键失效，导致不停上报的可能（特别是触摸按键）*/

/*Pres.Explain, 上报数据注释，FalseStatusExplainCloseBit其中的BIT1,BIT2,BIT3*/   
#define ADV_UPLINK                  (0x00)            /*广播(主动)上报*/
#define WXMINI_LINK_UPLINK          (0x02)            /*微信小程序连接上报*/
#define OPERATION_EXECUTED_SUCC     (0x04)            /*操作成功执行上报*/ 
#define POWER_LOW_2ND_UPLINK        (0x06)            /*表端二级低压上报*/ 
#define INIT_PRES_UPLINK            (0x08)            /*表端初始化上报*/
#define DOWNINFO_PARA_MISMATCHING   (0x0A)            /*指令参数不匹配,比如运行模式不匹配,购入次数不匹配,退量金额不匹配,clientId或downlinkTime和表端的不匹配等*/
#define DOWNINFO_MODE_EX_EXCEPTION  (0x0C)            /*运行模式转换不允许,RemainV > 10000立方或者 price1 > 100, 或者price1 = 0*/
#define DOWNINFO_INVALID_DGRAM      (0x0E)            /*无效指令数据,包含数据长度错误,CRC效验错误,BleMac不匹配,以及参数中存在不可理解的数据,如: > 0x0fff的cliendId;  0x00, 0x50, 0xf0以为的runningMode; ==0的单价.*/

/*Pres.MotorState*/
#define MOTOR_STATE_OPEN            (0x00)            /*马达状态开启*/ 
#define MOTOR_STATE_CLOSE           (0x01)            /*马达状态关闭*/

/*LinkEvent：BLE上报事件，此定义,探测器端&表端程序须一致，如有调整，需考虑对方*/
#define EVT_NULL                    (0x00)            /*空闲*/
#define EVT_BINDING                 (0x01)            /*绑定*/
#define EVT_KEYALARM                (0x02)            /*按键或者报警上报*/
#define EVT_INTERVAL                (0x03)            /*定时上报*/  

/*当前的重要数据*/
typedef struct 
{ 
    char year;       // *ptr[0]        //range: 0 -- 99
    char month;      // *ptr[1]
    char day;        // *ptr[2]
    char hour;       // *ptr[3]
    char minute;     // *ptr[4]
    char second;     // *ptr[5]           
}Calendar;

typedef struct 
{ 
    char ip[4]; 
	unsigned short port;              
}ServerEndpoint;

typedef struct 
{ 
    char LinkInterval; 
	char UnlinkTrigger;              
}DetParaInfo;

typedef struct 
{ 
    char year; 
	char month; 
	char day;
}StepStartDate;


typedef struct
{   //                                                                                                                    
    unsigned long TotalV;                           /*！==位置不可更改，ValidFlashVolData会直接使用位置偏移量== 累计量,单位对应0.1立方；*/  
	char SmallImpCnt;                               /*！==位置不可更改，ValidFlashVolData会直接使用位置偏移量== 子脉冲计数，DLHA的表是0.02一圈，要通过该变量积累到0.1*/  
	char NewImp;                                    /*存在新流量脉冲标识，置位表示存在新增的流量（自从上次保存数据后）*/ 
	Calendar Cal;                                   /*日历时钟,年,月,日,时,分,秒*/ 	
    unsigned long StepTotalV;                       /*当前的阶梯周期内累计用量*/
    unsigned long PrevStepTotalV;                   /*上一个阶梯周期内累计用量*/  
	long RemainX;                                   /*根据RunningMode匹配RemainV,RemainRMB*/ 
	unsigned short MonthlyV[7];                     /*[0]当月月用量，[1]上月月用量，[2]...共保存最近6个月的月用量.*/
	unsigned short VolDataCrc;                      /*以上字节的效验, 和用量相关的参数，掉电保存数据仅保存该部分的数据.*/
	//以上共40bytes

	//
	unsigned long long MeterId;                      /*表号,使用低位的6字节.*/    
    unsigned long CardId;                            /*IC卡表对应用户卡号*/    
    long PurchaseX_;                                 /*根据RunningMode自动匹配PurchaseV,PurchaseRMB，计量模式，1代表0.1立方，金额模式1代表1元，需要表端匹配*/ 
	//unsigned long DetLinkElapsed;                    /*探测器连接后的时间长度，单位为秒，连接后清0，如果时长达到DetPara.UnlinkTrigger值（小时），则触发上报.*/ 
	unsigned long UmuTelegramSeq;	
	//本区块20bytes
	
	//
	unsigned short PurchaseTime;                     /*购入次数*/  	
    unsigned short DownlinkTime;                     /*指令下行次数*/       
    unsigned short FalseStatus;                      /*故障代码,为了便于在BleSeg-0里面返回,规定数据长度为1.5byte,0xFFFX,最低F留给其它使用*/
	unsigned short FalseStatusMi;                    /*故障代码镜像，在涉及FalseStatus上报的段里面同步，后台发现，如果FalseStatus和FalseStatusMi不同，启动上报*/
    unsigned short SystemStatus;                     /*系统状态*/
    unsigned short ClientId;                         /*公司代码*/    
    unsigned short PrevClientId;                     /*上一个公司代码,便于后台处理过期数据.*/ 
    unsigned short ConnectingTimer;                  /*BLE连接时长计时器,单位0.125秒*/ 
    unsigned short OptionalFunc;                     /*可选择功能，和MagnetAttackTime组合上报，占高位1.5bit*/   
	unsigned short FlashCrc;                         /*记录程序块的Crc，用于判断程序块的完整性，计算范围：0x0000 - 0x7bff*/
    unsigned short Step1V_;                          /*阶梯1*/            
    unsigned short Step2V_;                          /*阶梯2*/   
    unsigned short Price1Imp;                        /*单价1*/
    unsigned short Price2Imp;                        /*单价2*/
    unsigned short Price3Imp;                        /*单价3*/ 
	unsigned short ReqInterval;                      /*NB请求间隔,单位为分钟,该变量仅在起始帧上报时，实时同步Pres.ReqInterval*/ 	
	unsigned short Voltage_;                         /*在HC32L136程序中，Voltage_对应转换后的实际电压值，比如Voltage_ 值 625 表示6.25V*/
	
	//本区块34bytes
	//
	unsigned short CtrlBit;                          /*控制BIT*/
	ServerEndpoint Endpoint;  //6byte                /*服务器端口*/ 
	DetParaInfo DetPara;      //2byte                /*报警器参数*/ 	
	//本区块10bytes

	//
	char DetPass[16];                                /*探测器上报数据,整理后直接透传给后台解析*/ 
	char Imsi[6];                                    /*获取电信卡的IMSI号，方便后台查询*/
	char BleMac[6];                                  /*该变量放在首位，和ADV_DATA_UP,BLEM_DATA_UP上报结构一致，都为BLE_MAC打头*/
	//本区块28bytes
	
	//
    char AskBuyV_;                                   /*提示量*/
    char AskBuyRMB_;                                 /*提示金额*/   
    char OverdraftV_;                                /*允许透支量 -如果数值为0xff表示可以无限透支! */    
    char OverdraftRMB_;                              /*允许透支金额 -如果数值为0xff表示可以无限透支! */ 
	char NoCouldAckCnt;                              /*无云端应答计数，用于循环发new Endpoint / def Endpoint*/
	char Cat1ProcessedHist;                          /*Cat1Processed的历史记录，用于返回后台，便于后台判断，*/
	char BleSeg;                                     /*BLE上报地址段指示,数据范围[0,5],标识当前上行的数据*/ 
    char Attack;                                     /*记录两干簧管同时吸合的次数,用于判断磁攻击*/   
    char ModuleModel;                                /*模组型号：分配2个bit，范围[0,3],这样可以在ADV_SEG中上报，按照模组采样开发的顺序规划：0 - 未知模组； 1 - NT26；2 - HM609A；3 - 预留 */    
	//char DetLinkEvent;                             /*探测器事件*/
	char DetEventTab;                                /*探测器事件标签*/			    
    char ListenTime;                                 /*侦听时长,单位秒,和扫描参数中的"一次扫描任务持续的最长时间"以及连接参数中的" 连接失败监测超时"有关联.*/ 
    char ConnectTime;                                /*连接超时次数*/
    char UpLocation;                                 /*上传信息定位指示*/ 
    char Rssi;                                       /*NB信号强度*/ 
    char Module;                                     /*指示程序包含的模组，本参数在程序起始固定*/ 
    char RunningMode;                                /*运行模式*/ 
    char UpExplain;                                  /*上行数据段的解释说明.*/  
	StepStartDate StepStart;                         /*阶梯起始日期-记录表端实际的阶梯结算日*/ 	
	//本区块20bytes
	
    unsigned short CheckSum;                         /*以上字节的效验, 效验所有存储fram数据.*/
}PresInfo;  
PresInfo Pres;

#define PRES_INFO_LEN               (154)             /*PresInfo整体长度,会存储FRAM, 便于CRC效验,长度保持为偶数.*/  
#define PRES_VOL_DATA_LEN           (40)              /*从TotalV到CheckCrc长度用于掉电保存,长度保持为偶数.*/  

#define START_FRAME_LEN             (20)              /*起始帧长度,起始帧数据从BleMac[0] 至 CheckSum ,用于起始帧上报。*/  

#define CARD_ALL_DATA_LEN           (0x5a)            //读卡时读出的所有数据长度。
#define CARD_WHOLE_XOR_WORD_LEN     (0x2c)            //卡片中的数据整体效验字长度，注意是字长，非字节。
#define CARD_INFO_CRC_LEN           (0x08)            //卡类型、客户代码、卡号、共8字节数据。
#define CARD_READDATA_CRC_LEN       (0x28)            //卡片上只读数据区。

#define PURCHASE_MARK               (0x55)            /*购买标识,表示上位机刚充值到卡片的*/
#define PURCHASING_MARK             (0x66)            /*表示表正在充值处理中*/
#define PURCHASED_MARK              (0x00)            /*表示卡中的数据已经正确的充入表内*/

#define FLASH_A                     (0xfa00UL)        /* Sector - 125*/
#define FLASH_B                     (0xfc00UL)        /* Sector - 126*/
#define FLASH_D                     (0xfe00UL)        /* Sector - 127;  用于存储掉电保存数据 */

#define FLASH_CRC_LEN               (0x9000)          /* 计算flash crc的字节长度，这要求程序量小于0x9000，即：36864*/

/*Down.CtrlBit, 执行顺序从BIT0到BITF*/
#define INIT_PRES_INFO              (0x0001)          /*远程初始化,初始化相应数据, 不需要恢复出厂值指令，可以通过参数达到目的。注意: smm中直接匹配0x01,该参数位不可随意调整*/
#define ADMINISTRATOR_MANAGE        (0x0002)          /*管理员管理*/ 
#define MINI_PROGRAM_MANAGE         (0x0004)          /*小程序管理，一般由小程序连接的时候，后台实时生成*/
#define SET_MANAGE_CLOSE            (0x0008)          /*置位管理关阀标志*/
#define SET_PROTECT_CLOSE           (0x0010)          /*置位保护关阀标志*/
#define SET_DISABLED_KEY            (0x0020)          /*禁止按键上报数据，即长按按键启动上报功能失效，设置该标志位的目的，避免触摸按键的不稳定，导致一直上报，也预留阻止用户一直按键手段*/
#define SET_POWER_LOW_1ST           (0x0040)          /*置位一级低压标志标志,预防性参数，实际应用中，预留灵活调整一级低压报警点位置*/
//#define SET_LED_ON                (0x0080)          /*置位LED点亮，此处占位，在BLEM_CAT1_021版中使用*/
#define GET_UMU_RECORD              (0x0100)          /*置位获取表端的UmuRecord[]*/

//BLE下行指令
#define MANAGE_CMD                  (0x01)            //管理
#define UPDATE_METERID_CMD          (0x02)            //更新表号，如果Para[6] = 25H，则为更新累计量
#define UPDATE_CLIENTID_CMD         (0x03)
#define UPDATE_STEPV_CMD            (0x04)
#define UPDATE_PRICE_CMD            (0x05)
#define UPDATE_ALARM_CMD            (0x06)
#define UPDATE_CAL_CMD              (0x07)
#define PURCHASE_CMD                (0x08)            //充值(退值)
#define UPDATE_INTERVAL_CMD         (0x09)
#define READ_MONTHLY_CMD            (0x0A)
#define READ_IMSI_CMD               (0x0B)
#define SERVER_ENDPOINT_CMD         (0x0C)
#define DET_PARA_CMD                (0x0F)            //探测器参数指令

//BleUp.BleSeg，参数和BlemData.cs匹配
#define ADV_SEG                     (0x00)            //广播数据段 
#define BASE_INFO_SEG               (0x01)            //基础信息段
#define STEP_PARA_SEG               (0x02)            //阶梯参数段
#define ALARM_PARA_SEG              (0x03)            //报警参数段
#define CAL_DATA_SEG                (0x04)            //时钟数据段
#define MANAGE_SEG                  (0x05)            //管理指令段 
#define PURCHASE_SEG                (0x06)            //充值指令段 
#define MONTHLY_STR_SEG             (0x07)            //月用量字串段
#define USER_CARD_SEG               (0x08)            //用户卡段
#define IMSI_STR_SEG                (0x09)            //IMSI段
#define SERVER_ENDPOINT_SEG         (0x0A)            //ServerEndpoint段
//
#define DET_PARA_SEG                (0x0D)            //报警器参数段,设置表端的参数,透传给报警器.
#define DET_PASS_SEG                (0x0E)            //报警器透传段
#define ACK_DET_SEG                 (0x0F)            //应答报警器段,数据是反馈给报警器的.

typedef struct                                        //BLE模组有MTU(可传输的有效数据字节数)限制,单次最高20字节.
{    
    unsigned short ClientId;                          /*公司代码，下行数据长度符合,clientId = 0xffff的指令,可以清保护关阀标识, 微信小程序端下发.*/ 
    
    //上面2字节ClientId明文,
    //下面16字节表端收到的为加密数据,程序需要先解密，然后判断crc，
    //解密过程为8bytes+8bytes解密，数组BleMac[],Para[],谨慎更改，调整。
    //char BleMac[6];                                /*BLE MAC*/     
    char MeterId[6];                                 /*下行数据由原来的核对bleMac改为核对表号*/       
    char Para[7];                                    /*参数数据,根据Cmd判断具体内容,见<BLEM 通讯协议>*/ 
    char Cmd;
    unsigned short DownlinkTime;                      /*指令下行次数,下行次数必须为当前表内记录的下行次数+1*/     
    //
    unsigned short CheckSum;                          /*以上字节的效验*/
}BleDownInfo; 

BleDownInfo BleDown;   

#define BLE_DOWN_INFO_LEN           (20)              /*通过BLE下行的数据长度,控制字节数在20,再长手机蓝牙工具nRF Connect不便显示.*/

typedef struct
{   
    unsigned short BleSegClientId;                    /*BleSeg占高位0.5byte, ClientId对应低位1.5byte*/ 

    //16bit加密数据.
    char Data[16];                                   /*根据BleSeg匹配PresInfo中对应数据段*/  
    //以上数据先计算出checkSum,然后对前16byte数据进行加密.
    //服务器端收到数据,先对前16byte数据解密,然后判断crc是否正确.  
    
    unsigned short CheckSum;                          /*以上字节的效验*/
}BleUpInfo; 
BleUpInfo BleUp;

#define BLE_UP_INFO_LEN             (20)             /*通过BLE上行的数据长度.*/

typedef struct
{   
	unsigned long TelegramSeq;          //报文序号
	char InspectionMode;                //检查模式，非0：inspection mode； 0：normal mode      
    char OutputType;                    //数据输出类型 0：标准输出  1：增益输出  2：温度输出  3：压力输出	
	char State;                         //数据分析状态，指示该条数据处理情况
	char Reserved;                      //预留
	unsigned long long Timestamp;       //报文时间戳 
	long Qusm;                          //瞬时流量
	unsigned long Tup;                  //顺流时间
	unsigned long Tdown;                //逆流时间
	unsigned long Pressure;             //压力
	short Temp;                         //温度	
	char Gainup;                        //增益up
	char Gaindw;                        //增益dw	
    unsigned short Crc;                 //以上字节crc校验         
}UmuRecord;

#define UMU_RECORD_DATA_LEN         (38) 

#define UMU_RECORD_LEN              (300)   //允许最大值为250
UmuRecord Umu[UMU_RECORD_LEN];


unsigned short UmuDownlinkOffset;    //超声波数据下发偏移
unsigned short UmuUplinkOffset;     //上报超声数据到后台指针偏移
unsigned short UmuUplinkCnt;        //记录数据条数
char UmuUplinkFlg;        //上报标识，为1表示需要上报数据到后台

//全局变量,临时变量
union
{
    unsigned long long LL[0x0C];                     /*判断设置表号或者是更新totalV*/
    long L[0x19];                                    /*应用purchaseX运算,必须为有符号类型*/
    unsigned short S[0x32];
    char B[0x64];                                    
}Temp;

char DisView;                                       /*指示当前的显示*/
char DisTimer;                                      /*用于每一屏显示的计时*/
char DeepSleep;                                     /*用于标识当前的DeepSleep状态，为1表示进入低功耗状态，为0表示退出低功耗状态*/
char WDTFeedCnt;   
//char BindingAckCnt;
char DisabledKeyCnt;                                /*禁止按键上报功能计数，单位为分钟，DISABLED_KEY_UPLINK_F置位后，设定时间内，长按不上报*/


#define WDT_FEED_INTERVAL        (25)               /* 溢出时间设置为 -1111：52.4s  注意： – 由于WDT振荡器是低精度的RC振荡器，强烈建议在WDT计数器计数值到达溢; 出值的一半之前对WDT进行清零。*/
//#define WDT_FEED_INTERVAL      (70)               /*设定超出溢出时间，用于测试*/

#define DEVICE_NAME_LEN               (0x04)
char DEVICE_NAME[DEVICE_NAME_LEN] = {'B','L','E','M'};










