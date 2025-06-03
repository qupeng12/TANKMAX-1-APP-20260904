/* Header */
/**
  ******************************************************************************
  * @file           : hmi.h
  * @brief          : hmi
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           ：串口空闲中断+DMA自定接收数据配置步骤流程（新版库函数）
  *                 0、CubeMX中需要打开串口的全局中断(DMA中断不需要)，并且把串口DMA接收方式设置成Circle循环模式
  *                 1、当串口接收到数据长度超过设定(uint16_t)hmiREC_BUFF_LEN或串口发生空闲帧时，会进入stm32f1xx_it.c->void USART2_IRQHandler(void)->HAL_UART_IRQHandler(&huart2);
  *                 而该函数的回调函数名为void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)，HAL库定义它为弱函数
  *                 故，CallBack.c下重新编写该函数即可，执行完回调函数后，返回stm32f1xx_it.c->void USART2_IRQHandler(void)->HAL_UART_IRQHandler(&huart2);的下方重新打开串口空闲中断DMA接收HMI.Start();
  *                 2、HMI.Init初始化：开启DMA空闲中断接收HAL_UARTEx_ReceiveToIdle_DMA(&hmiHUART_HMI,HMI.ucRec_Buff,(uint16_t)hmiREC_BUFF_LEN);
  *                 3、CallBack.c文件进行空闲中断回调函数的具体实现void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
  *                 做如下两件事:1-解析协议HMI.Protocal()->开始解析之前需要停止串口空闲中断DMA接收HMI.Stop();
  *                              2-释放二值信号量给HMI_TASK去处理指令：HMI.Handler()；
  ******************************************************************************
  */
/* Header */
#ifndef __HMI_H__
#define __HMI_H__

#include "myapp.h"
//宏定义
#define hmiHUART_HMI       (huart2)          //定义UART3与HMI进行通讯(RS232)
#define hmiREC_BUFF_SIZE   ((uint8_t)15)      //缓冲区接收指令最大条数
#define hmiREC_BUFF_LEN    ((uint8_t)60)      //接收缓冲区长度，目前上位机给下位机发送指令的最大长度是16(考虑三条指令同时发)
#define hmiSEND_BUFF_LEN   ((uint8_t)63)      //发送（反馈）缓冲区长度 ，固定10个字节+最长的52个字节+1(预留)
#define hmiSENDTIMEOVER    ((uint8_t)0x0A)    //发送超时时间设定10ms

//串口通讯协议：数据包由包头、包长度、命令、数据、校验和、包尾6部分组成，
//AA 55 SIZE CMD DATA SUM CC 33 例如[AA 55] [00 0A] [00 01] [] [00 00] [CC 33]
//包头：长度2字节，必须为AA 55；
//包长度（SIZE）：长度2字节，高字节在前，低字节在后，整个数据包长度；
//命令（CMD）：长度2字节，区分不同的功能；
//数据（DATA）：长度为SIZE-0A；长度可为0；
//校验和（SUM）：长度2字节，高字节在前，低字节在后(HH LL)，由SIZE、CMD、DATA三项逐字节按无符号数累加； 
//包尾：长度2字节，必须为 CC 33

//上位机发指令：hmiHEADBIT0 hmiHEADBIT1 SIZE hmiCMDHMIBIT0 hmiHANDSHAKEBIT1 SUM hmiTAILBIT0 hmiTAILBIT1
//下位机发指令：hmiHEADBIT0 hmiHEADBIT1 SIZE hmiCMDMCUBIT0 hmiHANDSHAKEBIT1   00   SUM hmiTAILBIT0 hmiTAILBIT1

/***********************************公共部分***********************************/
#define hmiHEADBIT0          ((uint8_t)0xAA)       //串口通讯协议 包头1标志
#define hmiHEADBIT1          ((uint8_t)0x55)       //串口通讯协议 包头2标志
#define hmiTAILBIT0          ((uint8_t)0xCC)       //串口通讯协议 包尾1标志
#define hmiTAILBIT1          ((uint8_t)0x33)       //串口通讯协议 包尾2标志
#define hmiCMDHMIBIT0        ((uint8_t)0x00)       //上位机发送CMD命令的第0位
#define hmiCMDMCUBIT0        ((uint8_t)0x80)       //下位机发送CMD的命令的第0位
#define hmiSTATUSOK          ((uint8_t)0x00)       //仪器状态正常
#define hmiSTATUSERR         ((uint8_t)0x01)       //仪器状态故障

#define hmiECFAULT0          ((uint8_t)0x00)       //故障弹窗（停止并跳复位）0x00
#define hmiECFAULT1          ((uint8_t)0x01)       //故障不弹窗（停止并跳复位） 0x01（指令执行异常）
#define hmiECFAULT2          ((uint8_t)0x02)       //故障不弹窗（停止并跳复位） 0x02(不具备运行条件)
#define hmiECALARM3          ((uint8_t)0x03)       //警告弹窗（继续执行）       0x03
#define hmiECALARM4          ((uint8_t)0x04)       //警告不弹窗（继续执行）     0x04
/***********************************指令0x00~0x0F***********************************/
#define hmiHANDSHAKEBIT1     ((uint8_t)0x00)       //CMD握手00 


#define hmiBLONBIT1          ((uint8_t)0x01)       //打开BL模式
#define hmiBLOFFBIT1         ((uint8_t)0x02)       //关闭BL模式
#define hmiLIFEBIT1          ((uint8_t)0x03)       //上位机状态指令

#define hmiSHUTDOWNBIT1      ((uint8_t)0x0A)       //CMD上位机要关机0A
#define hmiSETSERIALBIT1     ((uint8_t)0x0B)       //CMD设置序列号0B
#define hmiSETPWDBIT1        ((uint8_t)0x0C)       //CMD设置云密码0C
#define hmiREADPWDBIT1       ((uint8_t)0x0D)       //CMD读取云密码0D




#define hmiPOSTALARMBIT1     ((uint8_t)0x0E)       //CMD报警0E


/***********************************指令0x10~0x1F***********************************/
//开始加热
#define hmiHEATONBIT1       ((uint8_t)0x10)       //CMD开始加热10
//暂停加热
#define hmiHEATPAUSEBIT1    ((uint8_t)0x11)       //CMD暂停加热11
//停止加热
#define hmiHEATOFFBIT1      ((uint8_t)0x12)       //CMD停止加热12


//升温检测功能设置及参数设定
#define hmiHUCHKFUNBIT1     ((uint8_t)0x15)       //Heating Up Check Function升温检测功能设置及参数设定 15
//压力检测功能设置及参数设定
#define hmiPCHKFUNBIT1      ((uint8_t)0x16)       //Pressure Check Function压力检测功能设置及参数设定 16
//冷却检测功能设置及参数设定
#define hmiCDCHKFUNBIT1     ((uint8_t)0x17)       //Cooling Down Check Function冷却检测功能设置及参数设定 17

/***********************************指令0x20~0x2F***********************************/
//转开
#define hmiDIVERSIONBIT1     ((uint8_t)0x20)       //CMD转开罐盖20
//归中
#define hmiREGRESSBIT1       ((uint8_t)0x21)       //CMD归中罐盖21
//提升
#define hmiLIFTUPBIT1        ((uint8_t)0x22)       //CMD提升罐盖22
//下降
#define hmiPUTDOWNBIT1       ((uint8_t)0x23)       //CMD下降罐盖23
//松开
#define hmiRELEASEBIT1       ((uint8_t)0x24)       //CMD松开罐盖24
//夹紧
#define hmiCLAMPBIT1         ((uint8_t)0x25)       //CMD夹紧罐盖25
//上锁
#define hmiLOCKBIT1          ((uint8_t)0x26)       //CMD安全锁上锁26
//解锁
#define hmiUNLOCKBIT1        ((uint8_t)0x27)       //CMD安全锁解锁27
//开门
#define hmiOPENBIT1          ((uint8_t)0x28)       //CMD打开门28
//关门
#define hmiCLOSEBIT1         ((uint8_t)0x29)       //CMD关闭门29
//打开取罐
#define hmiBLOWONBIT1        ((uint8_t)0x2A)       //CMD打开取罐2A
//关闭取罐
#define hmiBLOWOFFBIT1       ((uint8_t)0x2B)       //CMD关闭取罐2B
//打开泄压阀
#define hmiDISCHARGEONBIT1   ((uint8_t)0x2C)       //CMD打开泄压阀2C
//关闭泄压阀
#define hmiDISCHARGEOFFBIT1  ((uint8_t)0x2D)       //CMD关闭泄压阀2D



/***********************************指令0x40~0x4F***********************************/
//打开低压气源
#define hmiAIRPRESSONBIT1       ((uint8_t)0x40)       //CMD打开低压气源40
//关闭低压气源
#define hmiAIRPRESSOFFBIT1      ((uint8_t)0x41)       //CMD关闭低压气源41
//打开风扇
#define hmiFANONBIT1            ((uint8_t)0x42)       //CMD打开抽风42
//关闭风扇
#define hmiFANOFFBIT1           ((uint8_t)0x43)       //CMD关闭抽风43
//打开预加压
#define hmiPRECHARGEONBIT1      ((uint8_t)0x44)       //CMD打开预加压44
//关闭预加压
#define hmiPRECHARGEOFFBIT1     ((uint8_t)0x45)       //CMD关闭预加压45
//打开微波电源
#define hmiWAVEPOWERONBIT1      ((uint8_t)0x46)       //CMD打开微波电源46
//关闭微波电源
#define hmiWAVEPOWEROFFBIT1     ((uint8_t)0x47)       //CMD关闭微波电源47
//打开罐盖冷却电机
#define hmiFANCOOLINGONBIT1     ((uint8_t)0x48)       //CMD打开罐盖冷却电机
//关闭罐盖冷却电机
#define hmiFANCOOLINGOFFBIT1    ((uint8_t)0x49)       //CMD关闭罐盖冷却电机

/***********************************指令0x50~0x5F***********************************/
//预加压流程
#define hmiPRECHARGEPRSBIT1             ((uint8_t)0x50)
//泄压流程
#define hmiDISCHARGEPRSBIT1             ((uint8_t)0x51)

//预加压超时时间设定(PreCharge Process Time Out)
#define hmiPRECHARGEPRSTIMEOUTBIT1      ((uint8_t)0x53)
//预加压流程清洗时间参数设定
#define hmiPRECHARGEPRSTIMECLEARBIT1    ((uint8_t)0x54)
//冷却流量上限设定
#define hmiCOOLINGHLBIT1                ((uint8_t)0x55)
//冷却流量下限设定
#define hmiCOOLINGLLBIT1                ((uint8_t)0x56)
//泄压流程超时时间设定(DisCharge Process Time Out)
#define hmiDISCHARGEPRSTIMEOUTBIT1      ((uint8_t)0x57)
//泄压流程延时时间设定
#define hmiDISCHARGEPRSDELAYBIT1        ((uint8_t)0x58)

/***********************************指令0x60~0x6F***********************************/
//查询罐盖是否在初始位置(Origin Position Check)
#define hmiORIGINPOSCHKBIT1     ((uint8_t)0x60)      //查询罐盖是否在初始位置60
//查询能源平台状态(Energy Platform Check)
#define hmiENERGYPLATCHKBIT1    ((uint8_t)0x61)      //查询能源平台状态61 
//查询传感器-电磁阀状态(Sensor Valve Check)
#define hmiSVCHKBIT1            ((uint8_t)0x62)               //查询传感器-电磁阀状态62
//查询设备序列号
#define hmiREADSERIALBIT1       ((uint8_t)0x63)      //读取序列号63
//查询设备固件版本
#define hmiREADVERBIT1          ((uint8_t)0x64)      //读取设备固件版本号64
//上报设备参数
#define hmiPOSTPARASBIT1        ((uint8_t)0x65)      //主动上报设备参数65
//查询罐盖是否在闭合位置(Close Position Check)
#define hmiCLOSEPOSCHKBIT1      ((uint8_t)0x66)       //查询罐盖是否在闭合位置66
//查询急停按钮状态(Emergency Button Check)
#define hmiEMBTNCHKBIT1         ((uint8_t)0x67)       //查询急停按钮是否被按下


/***********************************指令0x70~0x7F***********************************/

//开位置互锁
#define hmiCROSSCHKONBIT1           ((uint8_t)0x70)
//关位置互锁
#define hmiCROSSCHKOFFBIT1          ((uint8_t)0x71)
//压力传感器调零(Press Sensor Zero)
#define hmiPRESSSENSORZEROBIT1      ((uint8_t)0x72)


//仪器日期属性设定(Date Set)
#define hmiDATESETBIT1              ((uint8_t)0x75)
//打印EEPROM信息(仅限内部使用)
#define hmiPRTEEPROMBIT1            ((uint8_t)0x76)
//发送本次磁控管工作时间
#define hmiMAGWORKTIMEBIT1          ((uint8_t)0x77)
//读取磁控管总工作时间
#define hmiMAGWORKTOTALTIMEBIT1     ((uint8_t)0x78)
//仪器属性最高温度限制
#define hmiTEMPMAXLIMITBIT1         ((uint8_t)0x79)
//复位默认开罐温度设定(Default Temperature of Reset)
#define hmiDEFTEMPOFRESETBIT1       ((uint8_t)0x7A)
//单次加热最长时间设定
#define hmiHEATTIMELIMITBIT1        ((uint8_t)0x7B)

//压力传感器零点参数设定
#define hmiPRESSSENSORZEROPARABIT1  ((uint8_t)0x7C)
//打印日志功能设置
#define hmiLOGFUNBIT1               ((uint8_t)0x7F)
/***********************************指令0x80~0x8F***********************************/
//开指示灯红
#define hmiLEDREDBIT1        ((uint8_t)0x80)
//开指示灯绿
#define hmiLEDGREENBIT1      ((uint8_t)0x81) 
//开指示灯蓝
#define hmiLEDBLUEBIT1       ((uint8_t)0x82)

/*******************************报警0x00~0x0F***********************************/
//打开BL模式异常
#define hmiECBLON              ((uint8_t)0x01)
//关闭BL模式异常
#define hmiECBLOFF             ((uint8_t)0x02)
/*******************************报警0x10~0x1F***********************************/
//加热不具备条件
#define hmiECHEATON         ((uint8_t)0x10)
//总加热时间超时故障
#define hmiECHEATTIMEOVER   ((uint8_t)0x14)
//升温速率异常
#define hmiECHEATRATE       ((uint8_t)0x15)
//加热过程中压力速率异常
#define hmiECPRESSRATE      ((uint8_t)0x16)
//冷却速率异常
#define hmiECCOOLRATE       ((uint8_t)0x17)
//罐内超压异常
#define hmiECPRESSOVER      ((uint8_t)0x18)
//罐内超温异常
#define hmiECTEMPOVER       ((uint8_t)0x19)
//加热过程中罐内闭合位置(EC Close Position Check Err)
#define hmiECCLOSEPOSCHKERR ((uint8_t)0x1A) 
//加热过程中当前压力值经过计算后超过了预警值
#define hmiECCALPRESSOVER   ((uint8_t)0x1B)



/*******************************报警0x20~0x2F***********************************/
//气缸转开异常或不具备执行条件
#define hmiECDIVERSION      ((uint8_t)0x20)
//气缸归中异常或不具备执行条件
#define hmiECREGRESS        ((uint8_t)0x21)
//气缸提升异常或不具备执行条件
#define hmiECLIFTUP         ((uint8_t)0x22)
//气缸下降异常或不具备执行条件
#define hmiECPUTDOWN        ((uint8_t)0x23)
//气缸松开异常或不具备执行条件
#define hmiECRELEASE        ((uint8_t)0x24)
//气缸夹紧异常或不具备执行条件
#define hmiECCLAMP          ((uint8_t)0x25)
//气缸上锁异常或不具备执行条件
#define hmiECLOCK           ((uint8_t)0x26)
//气缸解锁异常或不具备执行条件
#define hmiECUNLOCK         ((uint8_t)0x27)
//气缸开门异常或不具备执行条件
#define hmiECDOOROPEN       ((uint8_t)0x28)
//气缸关门异常或不具备执行条件
#define hmiECDOORCLOSE      ((uint8_t)0x29)
//打开取罐指令不具备执行条件
#define hmiECBLOW           ((uint8_t)0x2A)
//气缸泄压异常或不具备执行条件
#define hmiECDISCHARGE      ((uint8_t)0x2C)
//气缸保压异常或不具备执行条件
#define hmiECPRESERVE       ((uint8_t)0x2D)


/*******************************报警0x30~0x3F***********************************/
//急停按钮被按下
#define hmiECEMBTNDOWN      ((uint8_t)0x30)
//急停按钮被取消
#define hmiECEMBTNUP        ((uint8_t)0x31)

/*******************************报警0x40~0x4F***********************************/
//打开低压气源不具备执行条件
#define hmiECAIRPRESSON         ((uint8_t)0x40)
//关闭低压气源不具备执行条件
#define hmiECAIRPRESSOFF        ((uint8_t)0x41)
//打开预加压阀不具备执行条件或异常
#define hmiECPRECHARGEON        ((uint8_t)0x44)
//关闭预加压阀异常
#define hmiECPRECHARGEOFF       ((uint8_t)0x45)
//打开微波电源不具备执行条件
#define hmiECWAVEPOWERON        ((uint8_t)0x46)

/*******************************报警0x50~0x5F***********************************/
//预加压流程异常
#define hmiECPRECHARGEPRS       ((uint8_t)0x50)
//泄压流程异常
#define hmiECDISCHARGEPRS       ((uint8_t)0x51)

//冷却水流量过大
#define hmiECCOOLRATEOVER       ((uint8_t)0x55)
//冷却水流量过小
#define hmiECCOOLRATELOW        ((uint8_t)0x56)
//仪器未关门
#define hmiECDOORCLOSENG        ((uint8_t)0x57)
//加热过程中仪器舱门被打开
#define hmiECDOOROPENED         ((uint8_t)0x58)
//舱门区域有异物(红外检测)
#define hmiECINFRAREDDET        ((uint8_t)0x59)
//仪器未清洗
#define hmiECNOCLEAN            ((uint8_t)0x5A)
//仪器保压异常
#define hmiECDWELLPRESSNG       ((uint8_t)0x5B)
//低压气源异常
#define hmiECPRESSNG            ((uint8_t)0x5C)
//加热过程中罐内闭合位置(EC Close Position Check Err)
//#define hmiECCLOSEPOSCHKERR     (uint8_t)0x5D


/*******************************报警0x60~0x6F***********************************/
//压力传感器零点异常(Press Sensor Zero Err)
#define hmiECPRESSSENSORZEROERR ((uint8_t)0x66)
//磁控管温度异常
#define hmiECMAGTEMPERR         ((uint8_t)0x67)
//MCU温度异常
#define hmiECMCUTEMPERR         ((uint8_t)0x68)
//罐内温度传感器异常
#define hmiECTEMPSENSORERR      ((uint8_t)0x69)
//罐内压力传感器异常
#define hmiECPRESSSENSORERR     ((uint8_t)0x6A)
//风机异常
#define hmiECFANERR             ((uint8_t)0x6B)
//环境湿度异常(Humidty Environment Err)
#define hmiECHUMENTERR          ((uint8_t)0x6C)
//环境温度异常(Temperature Environment Err)
#define hmiECTEMPENTERR         ((uint8_t)0x6D)
//环境湿度超限警告(Humidty Environment Alarm)
#define hmiECHUMENTALARM        ((uint8_t)0x6E)
//环境温度超限警告(Temperature Environment Alarm)
#define hmiECTEMPENTALARM       ((uint8_t)0x6F)



//定义枚举类型




//定义结构体类型
typedef struct
{
    uint8_t ucRecX;                                                         //收到的指令将被存放在二维数组第x行（共10行）
    uint8_t ucRec_Buff[hmiREC_BUFF_SIZE][hmiREC_BUFF_LEN];                  //接收缓存
    void(*Init)(void);                                                      //HMI初始化
    void(*Start)(void);                                                     //HMI启动
    void(*Stop)(void);                                                      //HMI停止
    void(*SendArr)(uint8_t,uint8_t,uint16_t);                               //下位机反馈给HMI
    void(*SendStr)(uint8_t *,uint16_t);                                     //发送字符串给HMI
    void(*Protocal)(void);                                                  //接口协议
    void(*Handler)(void);                                                   //数据处理
} HMI_t;

/* extern variables-----------------------------------------------------------*/
extern HMI_t  HMI;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
