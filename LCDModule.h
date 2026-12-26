#ifndef __LCDModule
#define __LCDModule

/****************************
Function:       
Description:  
Input:                           
Output:         
Return:         
Others:    针对MSP430FR4133的配置,具体匹配原理图.    
********************************/

#if LCD_T10163A   

#define SEG_rf           (0x00000001UL)
#define SEG_rg           (0x00000002UL)
#define SEG_re           (0x00000004UL)
#define SEG_rd           (0x00000008UL)

#define SEG_ma           (0x00000100UL)
#define SEG_mb           (0x00000200UL)
#define SEG_mc           (0x00000400UL)
#define SEG_mh           (0x00000800UL)

#define SEG_mf           (0x00010000UL)
#define SEG_mg           (0x00020000UL)
#define SEG_me           (0x00040000UL)
#define SEG_md           (0x00080000UL)

#define SEG_la           (0x01000000UL)
#define SEG_lb           (0x02000000UL)
#define SEG_lc           (0x04000000UL)
#define SEG_lh           (0x08000000UL)

#define CHR_R_0         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_0         (SEG_rd|SEG_re|SEG_rf)
#define CHR_M_0         (SEG_ma|SEG_mb|SEG_mc|SEG_md|SEG_me|SEG_mf)

#define CHR_R_1         (SEG_lb|SEG_lc)
#define CHR_L_1         (0x00)
#define CHR_M_1         (SEG_mb|SEG_mc)

#define CHR_R_2         (SEG_la|SEG_lb)
#define CHR_L_2         (SEG_rd|SEG_re|SEG_rg)
#define CHR_M_2         (SEG_ma|SEG_mb|SEG_md|SEG_me|SEG_mg)

#define CHR_R_3         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_3         (SEG_rd|SEG_rg)
#define CHR_M_3         (SEG_ma|SEG_mb|SEG_mc|SEG_md|SEG_mg)

#define CHR_R_4         (SEG_lb|SEG_lc)
#define CHR_L_4         (SEG_rf|SEG_rg)
#define CHR_M_4         (SEG_mb|SEG_mc|SEG_mf|SEG_mg)

#define CHR_R_5         (SEG_la|SEG_lc)
#define CHR_L_5         (SEG_rd|SEG_rf|SEG_rg)
#define CHR_M_5         (SEG_ma|SEG_mc|SEG_md|SEG_mf|SEG_mg)

#define CHR_R_6         (SEG_la|SEG_lc)
#define CHR_L_6         (SEG_rd|SEG_re|SEG_rf|SEG_rg)
#define CHR_M_6         (SEG_ma|SEG_mc|SEG_md|SEG_me|SEG_mf|SEG_mg)

#define CHR_R_7         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_7         (0x00)
#define CHR_M_7         (SEG_ma|SEG_mb|SEG_mc)

#define CHR_R_8         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_8         (SEG_rd|SEG_re|SEG_rf|SEG_rg)
#define CHR_M_8         (SEG_ma|SEG_mb|SEG_mc|SEG_md|SEG_me|SEG_mf|SEG_mg)

#define CHR_R_9         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_9         (SEG_rd|SEG_rf|SEG_rg)
#define CHR_M_9         (SEG_ma|SEG_mb|SEG_mc|SEG_md|SEG_mf|SEG_mg)

const long DigRight[10] = {CHR_R_0,
                           CHR_R_1,
                           CHR_R_2,
                           CHR_R_3,
                           CHR_R_4,
                           CHR_R_5,
                           CHR_R_6,
                           CHR_R_7,
                           CHR_R_8,
                           CHR_R_9,
};

const long DigLeft[10]  = {CHR_L_0,
                           CHR_L_1,
                           CHR_L_2,
                           CHR_L_3,
                           CHR_L_4,
                           CHR_L_5,
                           CHR_L_6,
                           CHR_L_7,
                           CHR_L_8,
                           CHR_L_9,
};

const long DigMiddle[10] = {CHR_M_0,
                            CHR_M_1,
                            CHR_M_2,
                            CHR_M_3,
                            CHR_M_4,
                            CHR_M_5,
                            CHR_M_6,
                            CHR_M_7,
                            CHR_M_8,
                            CHR_M_9,
};

#define DisLCD_purchase        LCD_RAM4 |= SEG_mh   //购入
#define DisLCD_remain          LCD_RAM4 |= SEG_mc   //剩余
#define DisLCD_total           LCD_RAM4 |= SEG_mb   //累计

#define DisLCD_please_buy      LCD_RAM4 |= SEG_ma    //请充值

#define DisLCD_please           __asm volatile ("NOP")       //请
#define DisLCDOff_please        __asm volatile ("NOP")       //请熄灭

#define DisLCD_exchange_batt      LCD_RAM3 |= SEG_lh   //换电池
#define DisLCDOff_exchange_batt   LCD_RAM3 &= ~SEG_lh  //换电池熄灭
#define DisLCDXor_exchange_batt   LCD_RAM3 ^= SEG_lh   //换电池闪烁

//#define DisLCD_step_v          LCD_RAM3 |= SEG_mh   //阶梯量 或者状态
#define DisLCD_rssi_low           LCD_RAM3 |= SEG_mh   //rssi 低

//#define DisLCD_unit_price      LCD_RAM2 |= SEG_lh   //单价
#define DisLCD_rssi_middle        LCD_RAM2 |= SEG_lh   //rssi 中

#define DisLCD_motor_open      LCD_RAM2 |= SEG_mh   //阀开
#define DisLCDOff_motor_open   LCD_RAM2 &= ~SEG_mh  //阀开熄灭
#define DisLCDXor_motor_open   LCD_RAM2 ^= SEG_mh   //阀开闪烁

//#define DisLCD_dot3            LCD_RAM1 |= SEG_lh   //右边第3个小数点
#define DisLCD_rssi_high       LCD_RAM1 |= SEG_lh   //rssi 高

#define DisLCD_dot2            LCD_RAM1 |= SEG_mh   //右边第2个小数点
#define DisLCD_dot1            LCD_RAM0 |= SEG_lh   //右边第1个小数点

#define DisLCD_m3                 LCD_RAM0 |= SEG_mh   //立方米
#define DisLCDOff_m3              LCD_RAM0 &= ~SEG_mh   //立方米熄灭

#define DisLCD_per             LCD_RAM0 |= SEG_rd   //每 “/ ”
#define DisLCD_yuan            LCD_RAM0 |= SEG_re   //元
#define DisLCD_false           LCD_RAM0 |= SEG_rg   //异常

#define DisLCD_motor_close     LCD_RAM0 |= SEG_rf    //阀关
#define DisLCDOff_motor_close  LCD_RAM0 &= ~SEG_rf   //阀关熄灭
#define DisLCDXor_motor_close  LCD_RAM0 ^= SEG_rf    //阀关闪烁

//#define DisLCD_minus           LCD_RAM3 |= SEG_mg   //负号 “- ”，右边第7位。
#define DisLCD_minus           LCD_RAM4 |= SEG_rg     //负号 “- ”，右边第8位。（左边第1位）

#define DisLCD_Chr_U_r5        LCD_RAM2 |= SEG_mb + SEG_mc + SEG_md + SEG_me + SEG_mf     //右边第5个数字显示字符U, DisplaySoftVersion
#define DisLCD_Chr_S_r5        LCD_RAM2 |= SEG_ma + SEG_mc + SEG_md + SEG_mf + SEG_mg     //右边第5个数字显示字符S, DisplayBindingStep

#define DisLCD_SEG_g_r6        LCD_RAM3 |= SEG_rg     //右边第6个数字显示SEG_g
#define DisLCD_SEG_g_r5        LCD_RAM2 |= SEG_mg     //右边第5个数字显示SEG_g
#define DisLCD_SEG_g_r4        LCD_RAM2 |= SEG_rg     //右边第4个数字显示SEG_g
#define DisLCD_SEG_g_r3        LCD_RAM1 |= SEG_mg     //右边第3个数字显示SEG_g

#define DisLCD_Chr_b_r6        LCD_RAM2 |= SEG_lc; LCD_RAM3 |= SEG_rd + SEG_re + SEG_rf + SEG_rg 
//#define DisLCD_Chr_U_r5        LCD_RAM2 |= SEG_mb + SEG_mc + SEG_md + SEG_me + SEG_mf     //右边第5个数字显示字符U
#define DisLCD_Chr_S_r4        LCD_RAM1 |= SEG_la + SEG_lc; LCD_RAM2 |= SEG_rd + SEG_rf + SEG_rg
#define DisLCD_Chr_n_r4        LCD_RAM1 |= SEG_lc; LCD_RAM2 |= SEG_re + SEG_rg

#define DisLCD_Chr_y_r3        LCD_RAM1 |= SEG_mb + SEG_mc + SEG_md + SEG_mf + SEG_mg
#define DisLCD_Chr_d_r3        LCD_RAM1 |= SEG_mb + SEG_mc + SEG_md + SEG_me + SEG_mg

//#define DisLCD_Chr_b_r6        LCD_RAM2 |= SEG_lc; LCD_RAM3 |= SEG_rd + SEG_re + SEG_rf + SEG_rg  
#define DisLCD_Chr_L_r5        LCD_RAM2 |= SEG_md + SEG_me + SEG_mf     
#define DisLCD_Chr_E_r4        LCD_RAM1 |= SEG_la; LCD_RAM2 |= SEG_rd + SEG_re + SEG_rf + SEG_rg

#define DisLCD_Chr_u_r5        LCD_RAM2 |= SEG_mc + SEG_md + SEG_me     
#define DisLCD_Chr_P_r4        LCD_RAM1 |= SEG_la + SEG_lb; LCD_RAM2 |= SEG_re + SEG_rf + SEG_rg

#endif   /* #if LCD_T10163A */


#if LCD_784627D   

#define SEG_rf           (0x00000001UL)
#define SEG_rg           (0x00000002UL)
#define SEG_re           (0x00000004UL)
#define SEG_rd           (0x00000008UL)

#define SEG_ma           (0x00000100UL)
#define SEG_mb           (0x00000200UL)
#define SEG_mc           (0x00000400UL)
#define SEG_mh           (0x00000800UL)

#define SEG_mf           (0x00010000UL)
#define SEG_mg           (0x00020000UL)
#define SEG_me           (0x00040000UL)
#define SEG_md           (0x00080000UL)

#define SEG_la           (0x01000000UL)
#define SEG_lb           (0x02000000UL)
#define SEG_lc           (0x04000000UL)
#define SEG_lh           (0x08000000UL)

#define CHR_R_0         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_0         (SEG_rd|SEG_re|SEG_rf)
#define CHR_M_0         (SEG_ma|SEG_mb|SEG_mc|SEG_md|SEG_me|SEG_mf)

#define CHR_R_1         (SEG_lb|SEG_lc)
#define CHR_L_1         (0x00)
#define CHR_M_1         (SEG_mb|SEG_mc)

#define CHR_R_2         (SEG_la|SEG_lb)
#define CHR_L_2         (SEG_rd|SEG_re|SEG_rg)
#define CHR_M_2         (SEG_ma|SEG_mb|SEG_md|SEG_me|SEG_mg)

#define CHR_R_3         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_3         (SEG_rd|SEG_rg)
#define CHR_M_3         (SEG_ma|SEG_mb|SEG_mc|SEG_md|SEG_mg)

#define CHR_R_4         (SEG_lb|SEG_lc)
#define CHR_L_4         (SEG_rf|SEG_rg)
#define CHR_M_4         (SEG_mb|SEG_mc|SEG_mf|SEG_mg)

#define CHR_R_5         (SEG_la|SEG_lc)
#define CHR_L_5         (SEG_rd|SEG_rf|SEG_rg)
#define CHR_M_5         (SEG_ma|SEG_mc|SEG_md|SEG_mf|SEG_mg)

#define CHR_R_6         (SEG_la|SEG_lc)
#define CHR_L_6         (SEG_rd|SEG_re|SEG_rf|SEG_rg)
#define CHR_M_6         (SEG_ma|SEG_mc|SEG_md|SEG_me|SEG_mf|SEG_mg)

#define CHR_R_7         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_7         (0x00)
#define CHR_M_7         (SEG_ma|SEG_mb|SEG_mc)

#define CHR_R_8         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_8         (SEG_rd|SEG_re|SEG_rf|SEG_rg)
#define CHR_M_8         (SEG_ma|SEG_mb|SEG_mc|SEG_md|SEG_me|SEG_mf|SEG_mg)

#define CHR_R_9         (SEG_la|SEG_lb|SEG_lc)
#define CHR_L_9         (SEG_rd|SEG_rf|SEG_rg)
#define CHR_M_9         (SEG_ma|SEG_mb|SEG_mc|SEG_md|SEG_mf|SEG_mg)

const long DigRight[10] = {CHR_R_0,
                           CHR_R_1,
                           CHR_R_2,
                           CHR_R_3,
                           CHR_R_4,
                           CHR_R_5,
                           CHR_R_6,
                           CHR_R_7,
                           CHR_R_8,
                           CHR_R_9,
};

const long DigLeft[10]  = {CHR_L_0,
                           CHR_L_1,
                           CHR_L_2,
                           CHR_L_3,
                           CHR_L_4,
                           CHR_L_5,
                           CHR_L_6,
                           CHR_L_7,
                           CHR_L_8,
                           CHR_L_9,
};

const long DigMiddle[10] = {CHR_M_0,
                            CHR_M_1,
                            CHR_M_2,
                            CHR_M_3,
                            CHR_M_4,
                            CHR_M_5,
                            CHR_M_6,
                            CHR_M_7,
                            CHR_M_8,
                            CHR_M_9,
};

#define DisLCD_purchase        LCD_RAM4 |= SEG_mh   //购入
#define DisLCD_remain          LCD_RAM4 |= SEG_mc   //剩余
#define DisLCD_total           LCD_RAM4 |= SEG_mb   //累计

#define DisLCD_please_buy      LCD_RAM4 |= SEG_ma    //请充值

#define DisLCD_please           __asm volatile ("NOP")       //请
#define DisLCDOff_please        __asm volatile ("NOP")       //请熄灭

#define DisLCD_exchange_batt      LCD_RAM3 |= SEG_lh   //换电池
#define DisLCDOff_exchange_batt   LCD_RAM3 &= ~SEG_lh  //换电池熄灭
#define DisLCDXor_exchange_batt   LCD_RAM3 ^= SEG_lh   //换电池闪烁

//#define DisLCD_step_v          LCD_RAM3 |= SEG_mh   //阶梯量 或者状态
#define DisLCD_unit_price      LCD_RAM2 |= SEG_lh   //单价

#define DisLCD_motor_open      LCD_RAM2 |= SEG_mh   //阀开
#define DisLCDOff_motor_open   LCD_RAM2 &= ~SEG_mh  //阀开熄灭
#define DisLCDXor_motor_open   LCD_RAM2 ^= SEG_mh   //阀开闪烁

#define DisLCD_dot3            LCD_RAM1 |= SEG_lh   //右边第3个小数点
#define DisLCD_dot2            LCD_RAM1 |= SEG_mh   //右边第2个小数点
#define DisLCD_dot1            LCD_RAM0 |= SEG_lh   //右边第2个小数点

#define DisLCD_m3                 LCD_RAM0 |= SEG_mh   //立方米
#define DisLCDOff_m3              LCD_RAM0 &= ~SEG_mh   //立方米熄灭

#define DisLCD_per             LCD_RAM0 |= SEG_rd   //每 “/ ”
#define DisLCD_yuan            LCD_RAM0 |= SEG_re   //元
#define DisLCD_false           LCD_RAM0 |= SEG_rg   //异常

#define DisLCD_motor_close     LCD_RAM0 |= SEG_rf    //阀关
#define DisLCDOff_motor_close  LCD_RAM0 &= ~SEG_rf   //阀关熄灭
#define DisLCDXor_motor_close  LCD_RAM0 ^= SEG_rf    //阀关闪烁

//#define DisLCD_minus           LCD_RAM3 |= SEG_mg   //负号 “- ”，右边第7位。
#define DisLCD_minus           LCD_RAM4 |= SEG_rg     //负号 “- ”，右边第8位。（左边第1位）

#define DisLCD_Chr_U_r5        LCD_RAM2 |= SEG_mb + SEG_mc + SEG_md + SEG_me + SEG_mf     //右边第5个数字显示字符U, DisplaySoftVersion
#define DisLCD_Chr_S_r5        LCD_RAM2 |= SEG_ma + SEG_mc + SEG_md + SEG_mf + SEG_mg     //右边第5个数字显示字符S, DisplayBindingStep

#define DisLCD_SEG_g_r6        LCD_RAM3 |= SEG_rg     //右边第6个数字显示SEG_g
#define DisLCD_SEG_g_r5        LCD_RAM2 |= SEG_mg     //右边第5个数字显示SEG_g
#define DisLCD_SEG_g_r4        LCD_RAM2 |= SEG_rg     //右边第4个数字显示SEG_g
#define DisLCD_SEG_g_r3        LCD_RAM1 |= SEG_mg     //右边第3个数字显示SEG_g

#define DisLCD_Chr_b_r6        LCD_RAM2 |= SEG_lc; LCD_RAM3 |= SEG_rd + SEG_re + SEG_rf + SEG_rg 
//#define DisLCD_Chr_U_r5        LCD_RAM2 |= SEG_mb + SEG_mc + SEG_md + SEG_me + SEG_mf     //右边第5个数字显示字符U
#define DisLCD_Chr_S_r4        LCD_RAM1 |= SEG_la + SEG_lc; LCD_RAM2 |= SEG_rd + SEG_rf + SEG_rg
#define DisLCD_Chr_n_r4        LCD_RAM1 |= SEG_lc; LCD_RAM2 |= SEG_re + SEG_rg

#define DisLCD_Chr_y_r3        LCD_RAM1 |= SEG_mb + SEG_mc + SEG_md + SEG_mf + SEG_mg
#define DisLCD_Chr_d_r3        LCD_RAM1 |= SEG_mb + SEG_mc + SEG_md + SEG_me + SEG_mg

//#define DisLCD_Chr_b_r6        LCD_RAM2 |= SEG_lc; LCD_RAM3 |= SEG_rd + SEG_re + SEG_rf + SEG_rg  
#define DisLCD_Chr_L_r5        LCD_RAM2 |= SEG_md + SEG_me + SEG_mf     
#define DisLCD_Chr_E_r4        LCD_RAM1 |= SEG_la; LCD_RAM2 |= SEG_rd + SEG_re + SEG_rf + SEG_rg

#define DisLCD_Chr_u_r5        LCD_RAM2 |= SEG_mc + SEG_md + SEG_me     
#define DisLCD_Chr_P_r4        LCD_RAM1 |= SEG_la + SEG_lb; LCD_RAM2 |= SEG_re + SEG_rf + SEG_rg

#endif   /* #if LCD_784627D */


#if LCD_785178   

#define SEG_ra           (0x00000001UL)
#define SEG_rb           (0x00000002UL)
#define SEG_rc           (0x00000008UL)
#define SEG_rd           (0x00000800UL)
#define SEG_re           (0x00000400UL)
#define SEG_rf           (0x00000200UL)
#define SEG_rg           (0x00000004UL)
#define SEG_rh           (0x00000100UL)

#define SEG_la           (0x00010000UL)
#define SEG_lb           (0x00020000UL)
#define SEG_lc           (0x00080000UL)
#define SEG_ld           (0x08000000UL)
#define SEG_le           (0x04000000UL)
#define SEG_lf           (0x02000000UL)
#define SEG_lg           (0x00040000UL)
#define SEG_lh           (0x01000000UL)

#define CHR_R_0         (SEG_ra|SEG_rb|SEG_rc|SEG_rd|SEG_re|SEG_rf)
#define CHR_L_0         (SEG_la|SEG_lb|SEG_lc|SEG_ld|SEG_le|SEG_lf)

#define CHR_R_1         (SEG_rb|SEG_rc)
#define CHR_L_1         (SEG_lb|SEG_lc)

#define CHR_R_2         (SEG_ra|SEG_rb|SEG_rd|SEG_re|SEG_rg)
#define CHR_L_2         (SEG_la|SEG_lb|SEG_ld|SEG_le|SEG_lg)

#define CHR_R_3         (SEG_ra|SEG_rb|SEG_rc|SEG_rd|SEG_rg)
#define CHR_L_3         (SEG_la|SEG_lb|SEG_lc|SEG_ld|SEG_lg)

#define CHR_R_4         (SEG_rb|SEG_rc|SEG_rf|SEG_rg)
#define CHR_L_4         (SEG_lb|SEG_lc|SEG_lf|SEG_lg)

#define CHR_R_5         (SEG_ra|SEG_rc|SEG_rd|SEG_rf|SEG_rg)
#define CHR_L_5         (SEG_la|SEG_lc|SEG_ld|SEG_lf|SEG_lg)

#define CHR_R_6         (SEG_ra|SEG_rc|SEG_rd|SEG_re|SEG_rf|SEG_rg)
#define CHR_L_6         (SEG_la|SEG_lc|SEG_ld|SEG_le|SEG_lf|SEG_lg)

#define CHR_R_7         (SEG_ra|SEG_rb|SEG_rc)
#define CHR_L_7         (SEG_la|SEG_lb|SEG_lc)

#define CHR_R_8         (SEG_ra|SEG_rb|SEG_rc|SEG_rd|SEG_re|SEG_rf|SEG_rg)
#define CHR_L_8         (SEG_la|SEG_lb|SEG_lc|SEG_ld|SEG_le|SEG_lf|SEG_lg)

#define CHR_R_9         (SEG_ra|SEG_rb|SEG_rc|SEG_rd|SEG_rf|SEG_rg)
#define CHR_L_9         (SEG_la|SEG_lb|SEG_lc|SEG_ld|SEG_lf|SEG_lg)

const long DigRight[10] = {CHR_R_0,
                           CHR_R_1,
                           CHR_R_2,
                           CHR_R_3,
                           CHR_R_4,
                           CHR_R_5,
                           CHR_R_6,
                           CHR_R_7,
                           CHR_R_8,
                           CHR_R_9,
};

const long DigLeft[10]  = {CHR_L_0,
                           CHR_L_1,
                           CHR_L_2,
                           CHR_L_3,
                           CHR_L_4,
                           CHR_L_5,
                           CHR_L_6,
                           CHR_L_7,
                           CHR_L_8,
                           CHR_L_9,
};


#define DisLCD_purchase        LCD_RAM4 |= SEG_rc   //购入

#define DisLCD_remain          LCD_RAM3 |= SEG_rh   //剩余
#define DisLCD_total           LCD_RAM2 |= SEG_lh   //累计

#define DisLCD_please_buy      LCD_RAM3 |= SEG_lg; LCD_RAM4 |= SEG_rc    //请充值

#define DisLCD_please          LCD_RAM3 |= SEG_lg       //请
#define DisLCDOff_please       LCD_RAM3 &= ~SEG_lg      //请熄灭

#define DisLCD_exchange_batt      LCD_RAM4 |= SEG_rg   //换电池
#define DisLCDOff_exchange_batt   LCD_RAM4 &= ~SEG_rg  //换电池熄灭
#define DisLCDXor_exchange_batt   LCD_RAM4 ^= SEG_rg   //换电池闪烁

#define DisLCD_step_v          LCD_RAM1 |= SEG_lh   //阶梯量 或者状态
#define DisLCD_unit_price      LCD_RAM3 |= SEG_lc   //单价

#define DisLCD_motor_open      LCD_RAM1 |= SEG_rh   //阀开
#define DisLCDOff_motor_open   LCD_RAM1 &= ~SEG_rh  //阀开熄灭
#define DisLCDXor_motor_open   LCD_RAM1 ^= SEG_rh   //阀开闪烁

#define DisLCD_dot6            LCD_RAM3 |= SEG_lb   //右边第6个小数点
#define DisLCD_dot5            LCD_RAM3 |= SEG_ld   //右边第5个小数点

#define DisLCD_dot4up          LCD_RAM3 |= SEG_lh   //右边第4个小数点上面的那个点。
#define DisLCD_dot4            LCD_RAM3 |= SEG_lf   //右边第4个小数点

#define DisLCD_dot3            LCD_RAM3 |= SEG_le   //右边第3个小数点
#define DisLCD_dot2up          LCD_RAM4 |= SEG_ra   //右边第4个小数点上面的那个点。
#define DisLCD_dot2            LCD_RAM4 |= SEG_rb   //右边第2个小数点
#define DisLCD_dot1            LCD_RAM0 |= SEG_rh   //右边第1个小数点

#define DisLCD_m3                 LCD_RAM4 |= SEG_rf   //立方米
#define DisLCDOff_m3              LCD_RAM4 &= ~SEG_rf   //立方米熄灭

#define DisLCD_per             LCD_RAM4 |= SEG_re   //每 “/ ”
#define DisLCD_yuan            LCD_RAM4 |= SEG_rd   //元
#define DisLCD_false           LCD_RAM2 |= SEG_rh   //异常

#define DisLCD_motor_close     LCD_RAM0 |= SEG_lh    //阀关
#define DisLCDOff_motor_close  LCD_RAM0 &= ~SEG_lh   //阀关熄灭
#define DisLCDXor_motor_close  LCD_RAM0 ^= SEG_lh    //阀关闪烁

#define DisLCD_minus           LCD_RAM3 |= SEG_rg   //负号 “- ”，右边第7位。

#define DisLCD_Chr_U_r5        LCD_RAM2 |= SEG_rb + SEG_rc + SEG_rd + SEG_re + SEG_rf     //右边第5个数字显示字符U, DisplaySoftVersion


#define DisLCD_SEG_g_r6        LCD_RAM2 |= SEG_lg     //右边第6个数字显示SEG_g
#define DisLCD_SEG_g_r5        LCD_RAM2 |= SEG_rg     //右边第5个数字显示SEG_g
#define DisLCD_SEG_g_r4        LCD_RAM1 |= SEG_lg     //右边第4个数字显示SEG_g
#define DisLCD_SEG_g_r3        LCD_RAM1 |= SEG_rg     //右边第3个数字显示SEG_g

#define DisLCD_Chr_b_r6        LCD_RAM2 |= SEG_lc + SEG_ld + SEG_le + SEG_lf + SEG_lg 
#define DisLCD_Chr_S_r4        LCD_RAM1 |= SEG_la + SEG_lc + SEG_ld + SEG_lf + SEG_lg
#define DisLCD_Chr_y_r3        LCD_RAM1 |= SEG_rb + SEG_rc + SEG_rd + SEG_rf + SEG_rg

#define DisLCD_Chr_L_r5        LCD_RAM2 |= SEG_rd + SEG_re + SEG_rf     
#define DisLCD_Chr_E_r4        LCD_RAM1 |= SEG_la + SEG_ld + SEG_le + SEG_lf + SEG_lg

#define DisLCD_Chr_u_r5        LCD_RAM2 |= SEG_rc + SEG_rd + SEG_re     
#define DisLCD_Chr_P_r4        LCD_RAM1 |= SEG_la + SEG_lb + SEG_le + SEG_lf + SEG_lg

#endif   /* #if LCD_785178 */

#endif   /* #ifndef __LCDModule */
