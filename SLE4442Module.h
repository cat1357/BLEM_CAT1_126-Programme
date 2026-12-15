/*端口的定义*/

//公司水表DEMO对应的端口。
#if 0
#define SLE4442_VCC         BIT7
#define SLE4442_VCC_PxOUT   P6OUT
#define SLE4442_VCC_PxDIR   P6DIR

#define SLE4442_RST         BIT6
#define SLE4442_RST_PxOUT   P6OUT
#define SLE4442_RST_PxDIR   P6DIR

#define SLE4442_CLK         BIT5
#define SLE4442_CLK_PxOUT   P6OUT
#define SLE4442_CLK_PxDIR   P6DIR

#define SLE4442_I_O         BIT4  /*I:in; O:out*/
#define SLE4442_I_O_PxOUT   P6OUT
#define SLE4442_I_O_PxDIR   P6DIR
#define SLE4442_I_O_PxIN    P6IN
#endif 


//北京震宇水表对应的端口。
#if 0
#define SLE4442_VCC         BIT7
#define SLE4442_VCC_PxOUT   P1OUT
#define SLE4442_VCC_PxDIR   P1DIR

#define SLE4442_RST         BIT6
#define SLE4442_RST_PxOUT   P1OUT
#define SLE4442_RST_PxDIR   P1DIR

#define SLE4442_CLK         BIT5
#define SLE4442_CLK_PxOUT   P1OUT
#define SLE4442_CLK_PxDIR   P1DIR

#define SLE4442_I_O         BIT2  /*I:in; O:out*/
#define SLE4442_I_O_PxOUT   P2OUT
#define SLE4442_I_O_PxDIR   P2DIR
#define SLE4442_I_O_PxIN    P2IN
#endif 

//长清或福禄克
#if 0
#define SLE4442_VCC         BIT0
#define SLE4442_VCC_PxOUT   P6OUT
#define SLE4442_VCC_PxDIR   P6DIR

#define SLE4442_RST         BIT1
#define SLE4442_RST_PxOUT   P1OUT
#define SLE4442_RST_PxDIR   P1DIR

#define SLE4442_CLK         BIT2
#define SLE4442_CLK_PxOUT   P1OUT
#define SLE4442_CLK_PxDIR   P1DIR

#define SLE4442_I_O         BIT3  /*I:in; O:out*/
#define SLE4442_I_O_PxOUT   P1OUT
#define SLE4442_I_O_PxDIR   P1DIR
#define SLE4442_I_O_PxIN    P1IN
#endif 
