/* Header */
/**
  ******************************************************************************
  * @file           : hmi.c
  * @brief          : hmi
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           
  ******************************************************************************
  **/
/* Header */
    
    
/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static uint8_t ucHMI_Rec_Buff[hmiSEND_BUFF_LEN]={0};    //这里是一个大的缓冲区可以使用发送缓冲区的大小即60
static void HMI_Init(void);                             //HMI初始化
static void HMI_Start(void);                            //HMI启动
static void HMI_Stop(void);                             //HMI停止
static void HMI_SendArr(uint8_t ,uint8_t,uint16_t);     //发送数组数据HMI，用于给上位机反馈消息
static void HMI_SendStr(uint8_t *,uint16_t);            //发送字符串给HMI，用于给上位机反馈消息
static void HMI_Protocol(void);                         //接收接口协议,用于判定接收到的数据是否合格
static void HMI_Handler(void);                          //数据处理
/* Public variables-----------------------------------------------------------*/
 
HMI_t HMI = 
{
    0,                                          //uint8_t ucRecX;
    {{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}},  //uint8_t ucRec_Buff[hmiREC_BUFF_SIZE][hmiREC_BUFF_LEN];                //接收缓存
    HMI_Init,                                   //void(*Init)(void);                                                      //HMI初始化
    HMI_Start,                                  //void(*Start)(void);                                                     //HMI启动
    HMI_Stop,                                   //void(*Stop)(void);                                                      //HMI停止
    HMI_SendArr,                                //void(*SendArr)(uint8_t,uint8_t,uint16_t);                               //下位机反馈给HMI
    HMI_SendStr,                                //void(*SendStr)(uint8_t *,uint16_t);                                     //发送字符串给HMI
    HMI_Protocol,                               //void(*Protocal)(void);                                                  //接口协议
    HMI_Handler                                 //void(*Handler)(void);                                                   //数据处理

};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   HMI_Init
    * @brief  HMI初始化函数
    * @param  None 
    * @retval None      
*/
static void HMI_Init(void)
{
    //开启DMA空闲中断自动接收
    HAL_UARTEx_ReceiveToIdle_DMA(&hmiHUART_HMI,ucHMI_Rec_Buff,(uint16_t)hmiREC_BUFF_LEN);

}
/*
    * @name   HMI_Start
    * @brief  HMI启动函数
    * @param  None 
    * @retval None      
*/
static void HMI_Start(void)
{

    //开启DMA空闲中断自动接收
    HAL_UARTEx_ReceiveToIdle_DMA(&hmiHUART_HMI,ucHMI_Rec_Buff,(uint16_t)hmiREC_BUFF_LEN);

}

/*
    * @name   HMI_Stop
    * @brief  HMI停止函数
    * @param  None 
    * @retval None      
*/
static void HMI_Stop(void)
{

    //停止DMA空闲中断自动接收
    HAL_UART_DMAStop(&hmiHUART_HMI);

}

/*
    * @name   HMI_SendStr                                    
    * @brief  下位机发送字符串给HMI
    * @param   
    * @retval None      
*/
static void HMI_SendStr(uint8_t *pucTmpStr,uint16_t usTmpLen)
{ 
    HAL_UART_Transmit(&hmiHUART_HMI,pucTmpStr,usTmpLen,hmiSENDTIMEOVER);  //strlen((const char*)tmpStr)  
}


/*
    * @name   HMI_SendArr                                    
    * @brief  下位机反馈给HMI
    * @param  ucCmd->指令代码  ucLen->反馈数组长度（最大下标+1） usData->反馈数据 
    * @retval None      
*/
static void HMI_SendArr(uint8_t ucCmd,uint8_t ucLen,uint16_t usData)
{
    //AA 55 SIZE CMD DATA SUM CC 33
    uint8_t ucTmpStr[hmiSEND_BUFF_LEN],ucI;
    uint16_t usTmpSum=0;

    //1.构造包头
    ucTmpStr[0]=hmiHEADBIT0;          //包头bit0
    ucTmpStr[1]=hmiHEADBIT1;          //包头bit1
    //2.构造SIZE
    ucTmpStr[2]=0x00;                //SIZE bit0
    ucTmpStr[3]=ucLen;               //SIZE bit1
    //3.构造CMD
    ucTmpStr[4]=hmiCMDMCUBIT0;        //CMD bit0
    ucTmpStr[5]=ucCmd;               //CMD bit1
    //4.构造DATA
    switch(ucCmd)
    {
/***********************************0x00~0x0F***********************************/
        case hmiHANDSHAKEBIT1:      //0x00握手
             ucTmpStr[6]=(uint8_t)(usData>>8);       //机器状态00为正常
        break;
        
        case hmiBLONBIT1:                                            //打开BL模式 0x01
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiBLOFFBIT1:                                            //关闭BL模式 0x02
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        //上位机状态指令无需反馈
//        case hmiLIFEBIT1:                                            //上位机状态 0x03
//             ucTmpStr[6]=(uint8_t)(usData>>8); 
//        
//        break;
        
        case hmiSHUTDOWNBIT1:        //上0x03位机要关机
             ucTmpStr[6]=(uint8_t)(usData>>8);        //机器状态00为正常
        break;

        case hmiSETSERIALBIT1:       //0x04设置序列号18个字符，占18个字节
            ucTmpStr[6]=TMSN[0];//0x50;//P
            ucTmpStr[7]=TMSN[1];//0x53;//S
            ucTmpStr[8]=TMSN[2];//0x31;//1
            ucTmpStr[9]=TMSN[3];//0x32;//2
            ucTmpStr[10]=TMSN[4];//0x31;//1
            ucTmpStr[11]=TMSN[5];//0x37;//7
            ucTmpStr[12]=TMSN[6];//0x42;//B
            ucTmpStr[13]=TMSN[7];//0x32;//2
            ucTmpStr[14]=TMSN[8];//0x39;//9
            ucTmpStr[15]=TMSN[9];//0x32;//2
            ucTmpStr[16]=TMSN[10];//0x38;//8
            ucTmpStr[17]=TMSN[11];//0x30;//0
            ucTmpStr[18]=TMSN[12];//0x30;//0
            ucTmpStr[19]=TMSN[13];//0x30;//0
            ucTmpStr[20]=TMSN[14];//0x31;//1
            ucTmpStr[21]=TMSN[15];//0x20;//0x20;
            ucTmpStr[22]=TMSN[16];//0x20;//0x20;
            ucTmpStr[23]=TMSN[17];//0x20;//0x20;
        break;

        case hmiSETPWDBIT1:          //0x05设置云密码
            ucTmpStr[6]=0x00;
            ucTmpStr[7]=0x01;
            ucTmpStr[8]=0x02;
            ucTmpStr[9]=0x03;
            ucTmpStr[10]=0x04;
            ucTmpStr[11]=0x05;
            ucTmpStr[12]=0x06;
            ucTmpStr[13]=0x07;
            ucTmpStr[14]=0x08;
            ucTmpStr[15]=0x09;
            ucTmpStr[16]=0x0A;
            ucTmpStr[17]=0x0B;
            ucTmpStr[18]=0x0C;
            ucTmpStr[19]=0x0D;
            ucTmpStr[20]=0x0E;
            ucTmpStr[21]=0x0F;
            ucTmpStr[22]=0x10;
            ucTmpStr[23]=0x11;
            ucTmpStr[24]=0x04;
            ucTmpStr[25]=0x05;
            ucTmpStr[26]=0x06;
            ucTmpStr[27]=0x07;
            ucTmpStr[28]=0x08;
            ucTmpStr[29]=0x09;
            ucTmpStr[30]=0x0A;
            ucTmpStr[31]=0x0B;
            ucTmpStr[32]=0x0C;
            ucTmpStr[33]=0x0D;
            ucTmpStr[34]=0x0E;
            ucTmpStr[35]=0x0F;
            ucTmpStr[36]=0x10;
            ucTmpStr[37]=0x11;
        break;

        case hmiREADPWDBIT1:             //0x06读取云密码
            ucTmpStr[6]=0x00;
            ucTmpStr[7]=0x01;
            ucTmpStr[8]=0x02;
            ucTmpStr[9]=0x03;
            ucTmpStr[10]=0x04;
            ucTmpStr[11]=0x05;
            ucTmpStr[12]=0x06;
            ucTmpStr[13]=0x07;
            ucTmpStr[14]=0x08;
            ucTmpStr[15]=0x09;
            ucTmpStr[16]=0x0A;
            ucTmpStr[17]=0x0B;
            ucTmpStr[18]=0x0C;
            ucTmpStr[19]=0x0D;
            ucTmpStr[20]=0x0E;
            ucTmpStr[21]=0x0F;
            ucTmpStr[22]=0x10;
            ucTmpStr[23]=0x11;
            ucTmpStr[24]=0x04;
            ucTmpStr[25]=0x05;
            ucTmpStr[26]=0x06;
            ucTmpStr[27]=0x07;
            ucTmpStr[28]=0x08;
            ucTmpStr[29]=0x09;
            ucTmpStr[30]=0x0A;
            ucTmpStr[31]=0x0B;
            ucTmpStr[32]=0x0C;
            ucTmpStr[33]=0x0D;
            ucTmpStr[34]=0x0E;
            ucTmpStr[35]=0x0F;
            ucTmpStr[36]=0x10;
            ucTmpStr[37]=0x11;
        break;

        case hmiPOSTALARMBIT1:       //仪器异常，发送故障码  0E 等级：01 异常 02 不具备执行条件
                //第二层switch~case嵌套
                 switch((uint8_t)(usData>>8))                     
                 {
                     /***************************报警0x00~0x0F****************************/
                     case hmiECBLON:               //打开BL模式异常 0x01
                          ucTmpStr[6]=hmiECBLON;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECBLOFF:              //关闭BL模式异常 0x02
                          ucTmpStr[6]=hmiECBLOFF;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     /***************************报警0x10~0x1F****************************/
                     case hmiECHEATON:          // 开始加热异常 0x10
                          ucTmpStr[6]=hmiECHEATON;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF); 

                     break;
                          
                     case hmiECHEATTIMEOVER:      //加热时间超时故障 0x14
                          ucTmpStr[6]=hmiECHEATTIMEOVER;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECHEATRATE:          //升温速率异常 0x15
                          ucTmpStr[6]=hmiECHEATRATE;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);

                     break;
                 
                     case hmiECPRESSRATE:          //加热过程中压力异常 0x16
                          ucTmpStr[6]=hmiECPRESSRATE;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECCOOLRATE:          //冷却速率异常 0x17
                          ucTmpStr[6]=hmiECCOOLRATE;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECPRESSOVER:          //罐内超压异常 0x18
                          ucTmpStr[6]=hmiECPRESSOVER;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECTEMPOVER:          //罐内超温异常 0x19
                          ucTmpStr[6]=hmiECTEMPOVER;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECCLOSEPOSCHKERR:          //加热过程中罐内闭合位置有变动 0x1A
                          ucTmpStr[6]=hmiECCLOSEPOSCHKERR;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     /***************************报警0x20~0x2F****************************/
                     case hmiECDIVERSION:          //气缸转开异常 0x20
                          ucTmpStr[6]=hmiECDIVERSION;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECREGRESS:          //气缸归中异常 0x21
                          ucTmpStr[6]=hmiECREGRESS;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECLIFTUP:          //气缸提升异常 0x22
                          ucTmpStr[6]=hmiECLIFTUP;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECPUTDOWN:          //气缸下降异常 0x23
                          ucTmpStr[6]=hmiECPUTDOWN;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECRELEASE:       //气缸松开异常 0x24
                          ucTmpStr[6]=hmiECRELEASE;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECCLAMP:       //气缸夹紧异常 0x25
                          ucTmpStr[6]=hmiECCLAMP;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECLOCK:       //气缸上锁异常 0x26
                          ucTmpStr[6]=hmiECLOCK;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECUNLOCK:       //气缸解锁异常 0x27
                          ucTmpStr[6]=hmiECUNLOCK;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECDOOROPEN:       //气缸开舱异常 0x28
                          ucTmpStr[6]=hmiECDOOROPEN;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECDOORCLOSE:       //气缸关舱异常 0x29
                          ucTmpStr[6]=hmiECDOORCLOSE;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECBLOW:       //气缸吹罐不具备执行条件 0x2A
                          ucTmpStr[6]=hmiECBLOW;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                                          
                     case hmiECDISCHARGE:       //气缸泄压异常 0x2C
                          ucTmpStr[6]=hmiECDISCHARGE;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECPRESERVE:       //气缸保压异常 0x2D
                          ucTmpStr[6]=hmiECPRESERVE;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     /***************************报警0x30~0x3F****************************/
                     case hmiECEMBTNDOWN:       //急停按钮被按下 0x30
                          ucTmpStr[6]=hmiECEMBTNDOWN;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECEMBTNUP:       //急停按钮被恢复 0x31
                          ucTmpStr[6]=(uint8_t)hmiECEMBTNUP;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;

                     
                     /***************************报警0x40~0x4F****************************/
                     case hmiECAIRPRESSON:       //打开低压气源 0x40
                          ucTmpStr[6]=hmiECAIRPRESSON;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECAIRPRESSOFF:       //关闭低压气源 0x41
                          ucTmpStr[6]=hmiECAIRPRESSOFF;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECPRECHARGEON:       //打开预加压阀 0x44
                          ucTmpStr[6]=hmiECPRECHARGEON;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECPRECHARGEOFF:       //关闭预加压阀 0x45
                          ucTmpStr[6]=hmiECPRECHARGEOFF;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                                          
                     case hmiECWAVEPOWERON:       //打开微波电源 0x46
                          ucTmpStr[6]=hmiECWAVEPOWERON;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     /***************************报警0x50~0x5F****************************/
                     case hmiECPRECHARGEPRS:       //预加压流程异常 0x50
                          ucTmpStr[6]=hmiECPRECHARGEPRS;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECDISCHARGEPRS:       //泄压流程异常 0x51
                          ucTmpStr[6]=hmiECDISCHARGEPRS;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECCOOLRATEOVER:       //冷却水流量过大 0x55
                          ucTmpStr[6]=hmiECCOOLRATEOVER;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECCOOLRATELOW:       //冷却水流量过小 0x56
                          ucTmpStr[6]=hmiECCOOLRATELOW;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECDOORCLOSENG:       //仪器未关门 0x57
                          ucTmpStr[6]=hmiECDOORCLOSENG;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECDOOROPENED:       //仪器舱门被打开 0x58
                          ucTmpStr[6]=hmiECDOOROPENED;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECINFRAREDDET:       //舱门区域有异物(红外检测) 0x59
                          ucTmpStr[6]=hmiECINFRAREDDET;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECNOCLEAN:       //仪器未清洗 0x5A
                          ucTmpStr[6]=hmiECNOCLEAN;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECDWELLPRESSNG:       //仪器保压异常 0x5B
                          ucTmpStr[6]=hmiECDWELLPRESSNG;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECPRESSNG:       //低压气源异常 0x5C
                          ucTmpStr[6]=hmiECPRESSNG;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     
                     break;
                     
                     case hmiECPRESSSENSORZEROERR:       //压力传感器零点异常 0x5D
                          ucTmpStr[6]=hmiECPRESSSENSORZEROERR;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     
                     break;
                                          
                     /***************************报警0x60~0x6F****************************/
                     case hmiECMAGTEMPERR:       //磁控管温度异常 0x67
                          ucTmpStr[6]=hmiECMAGTEMPERR;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECMCUTEMPERR:       //MCU温度异常 0x68
                          ucTmpStr[6]=hmiECMCUTEMPERR;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECTEMPSENSORERR:       //罐内内温度传感器异常 0x69
                          ucTmpStr[6]=hmiECTEMPSENSORERR;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECPRESSSENSORERR:       //罐内内压力传感器异常 0x6A
                          ucTmpStr[6]=hmiECPRESSSENSORERR;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECFANERR:       //机异常 0x6B
                          ucTmpStr[6]=hmiECFANERR;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECHUMENTERR:       //环境湿度异常 0x6C
                          ucTmpStr[6]=hmiECHUMENTERR;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECTEMPENTERR:       //环境温度异常 0x6D
                          ucTmpStr[6]=hmiECTEMPENTERR;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECHUMENTALARM:       //环境湿度超限警告 0x6E
                          ucTmpStr[6]=hmiECHUMENTALARM;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     
                     case hmiECTEMPENTALARM:       //仪环境温度超限警告 0x6F
                          ucTmpStr[6]=hmiECTEMPENTALARM;
                          ucTmpStr[7]=(uint8_t)(usData&0x00FF);
                     break;
                     /***************************报警0x70~0x7F****************************/

                 }
        break;
        
/***********************************0x10~0x1F***********************************/
        case hmiHEATONBIT1:       //开始加热            10

            ucTmpStr[6]=(uint8_t)(usData>>8);         //开始加热    11
        
        break;
        
        case hmiHEATPAUSEBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //暂停加热    11
        break;
        
        case hmiHEATOFFBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //停止加热    12
        break;
        
        case hmiHUCHKFUNBIT1:                       

            ucTmpStr[6]=(uint8_t)(usData>>8);         //升温检测功能设置及参数设定    15
        
        break;
        
        case hmiPCHKFUNBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //压力检测功能设置及参数设定    16
        break;
        
        case hmiCDCHKFUNBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         ////冷却检测功能设置及参数设定    17
        break;
        
/***********************************0x20~0x2F***********************************/
        case hmiDIVERSIONBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //转开  20
        break;

        case hmiREGRESSBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //归中  21
        break;
        
        case hmiLIFTUPBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //提升  22
        break;
        
        case hmiPUTDOWNBIT1:
             ucTmpStr[6]=(uint8_t)(usData>>8);         //下降 23
        break;
        
        case hmiRELEASEBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //松开  24
        break;
        
        case hmiCLAMPBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //夹紧  25
        break;
        
        case hmiLOCKBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //上锁  26
        break;
        
        case hmiUNLOCKBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //解锁  27
        break;
        
        case hmiOPENBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //开门  28
        break;
        
        case hmiCLOSEBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //关门  29
        break;
        
        case hmiBLOWONBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //打开取罐  2A
        break;
        
        case hmiBLOWOFFBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //关闭取罐  2B
        break;
        
        case hmiDISCHARGEONBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //打开泄压阀   2C
        break;
        
        case hmiDISCHARGEOFFBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8);         //关闭泄压阀   2D
        break;
        
/***********************************0x40~0x4F***********************************/
        case hmiAIRPRESSONBIT1:         //打开低压气源  40
            ucTmpStr[6]=(uint8_t)(usData>>8);
        break;
        
        case hmiAIRPRESSOFFBIT1:         //关闭低压气源  41
            ucTmpStr[6]=(uint8_t)(usData>>8);
        break;
        
        case hmiFANONBIT1:         //打开风扇    42
            ucTmpStr[6]=(uint8_t)(usData>>8);
        break;
        
        case hmiFANOFFBIT1:         //关闭风扇    43
            ucTmpStr[6]=(uint8_t)(usData>>8);
        break;

        case hmiPRECHARGEONBIT1:    //打开预加压   44
            
            ucTmpStr[6]=(uint8_t)(usData>>8);

        break;
        
        case hmiPRECHARGEOFFBIT1:    //关闭预加压   45
                                
            ucTmpStr[6]=(uint8_t)(usData>>8);
        
        break;
        
        case hmiWAVEPOWERONBIT1:       //打开微波电源  46
            ucTmpStr[6]=(uint8_t)(usData>>8);  
        break;
        
        case hmiWAVEPOWEROFFBIT1:      //关闭微波电源  47
            ucTmpStr[6]=(uint8_t)(usData>>8);   
        break;
        
        case hmiFANCOOLINGONBIT1:         //打开罐盖冷却电机    48
            ucTmpStr[6]=(uint8_t)(usData>>8);
        break;
        
        case hmiFANCOOLINGOFFBIT1:         //关闭罐盖冷却电机    49
            ucTmpStr[6]=(uint8_t)(usData>>8);
        break;
/***********************************0x50~0x5F***********************************/
        case hmiPRECHARGEPRSBIT1:                   //预加压流程 0x50
             ucTmpStr[6]=(uint8_t)(usData>>8);         
        
        break;
        
        case hmiDISCHARGEPRSBIT1:                   //泄压流程0x51
             ucTmpStr[6]=(uint8_t)(usData>>8);         
        
        break;
        
        case hmiPRECHARGEPRSTIMEOUTBIT1:            //预加压超时时间设定 0x53
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiPRECHARGEPRSTIMECLEARBIT1:          //预备加压流程清洗参数设定 0x54
             ucTmpStr[6]=(uint8_t)(usData>>8);         
        
        break;
                
        case hmiCOOLINGHLBIT1:                      //冷却流量上限设定 0x55
             ucTmpStr[6]=(uint8_t)(usData>>8);         
        
        break;
        
        case hmiCOOLINGLLBIT1:                      //冷却流量下限设定 0x56
             ucTmpStr[6]=(uint8_t)(usData>>8);         
        
        break;
        
        case hmiDISCHARGEPRSTIMEOUTBIT1:            //泄压流程超时时间设定 0x57
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiDISCHARGEPRSDELAYBIT1:              //泄压流程延时时间设定 0x58
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
/***********************************0x60~0x6F***********************************/
        case hmiORIGINPOSCHKBIT1:             //查询仪器是否在初始位置 0x60
             ucTmpStr[6]=(uint8_t)(usData>>8);         
        
        break;
        
        case hmiENERGYPLATCHKBIT1:             //查询仪器能源平台是否正常 0x61
             ucTmpStr[6]=(uint8_t)(usData>>8);         
        
        break;
        
        case hmiSVCHKBIT1:             //查询传感器-电磁阀状态     0x62
            //传感器 15个字节
            ucTmpStr[6]=!FlowSensor.ubErr;          //冷却水
            ucTmpStr[7]=CylLift.ubOutOk;            //罐盖提升
            ucTmpStr[8]=CylLift.ubInOk;             //罐盖下降
            ucTmpStr[9]=CylRotate.ubOutOk;          //罐盖转开
            ucTmpStr[10]=CylRotate.ubInOk;          //罐盖归中
            ucTmpStr[11]=CylLock.ubInOk;            //安全锁上锁
            ucTmpStr[12]=CylLock.ubOutOk;           //安全锁解锁
            ucTmpStr[13]=CylClamp.ubInOk;           //罐盖松开
            ucTmpStr[14]=CylClamp.ubOutOk;          //罐盖夹紧
            ucTmpStr[15]=CylDrain.ubOpenOk;         //泄压阀打开
            ucTmpStr[16]=CylDrain.ubCloseOk;        //泄压阀关闭
            ucTmpStr[17]=CylDoor.ubOutOk;           //舱门打开
            ucTmpStr[18]=CylDoor.ubInOk;            //舱门关闭
            ucTmpStr[19]=!ISensor.ubErr;            //夹手检测(红外线传感器)
            ucTmpStr[20]=!AirPress.ubErr;           //低压气源
            //机器数据 18个字节
            ucTmpStr[21]=TPSensor.ucTemp_H;         //罐内温度H
            ucTmpStr[22]=TPSensor.ucTemp_L;         //罐内温度L
        
            ucTmpStr[23]=TPSensor.ucPress_H;        //罐内压力H
            ucTmpStr[24]=TPSensor.ucPress_L;        //罐内压力L
            
            ucTmpStr[25]=Magnetron.ucMagPower_HH;   //微波电源输出功率HH
            ucTmpStr[26]=Magnetron.ucMagPower_H;    //微波电源输出功率H
            ucTmpStr[27]=Magnetron.ucMagPower_L;    //微波电源输出功率L
            ucTmpStr[28]=Magnetron.ucMagPower_LL;   //微波电源输出功率LL
            
            ucTmpStr[29]=Magnetron.ucMagPower_HH;   //磁控管功率HH
            ucTmpStr[30]=Magnetron.ucMagPower_H;    //磁控管功率H
            ucTmpStr[31]=Magnetron.ucMagPower_L;    //磁控管功率L
            ucTmpStr[32]=Magnetron.ucMagPower_LL;   //磁控管功率LL
            
            ucTmpStr[33]=THSensor.ucHumEnt_H;       //机器内湿度H
            ucTmpStr[34]=THSensor.ucHumEnt_L;       //机器内湿度L
            
            ucTmpStr[35]=TPSensor.ucTempMag_H;      //磁控管温度H
            ucTmpStr[36]=TPSensor.ucTempMag_L;      //磁控管温度L
            
            ucTmpStr[37]=THSensor.ucTempEnt_H;      //机器内温度H
            ucTmpStr[38]=THSensor.ucTempEnt_L;      //机器内温度L
           //电磁阀 19个字节
            ucTmpStr[39]=AirPress.ubValve;          //总气源
            ucTmpStr[40]=CylLift.ubValveUp;         //提升罐盖
            ucTmpStr[41]=CylLift.ubValveDown;       //下降罐盖
            ucTmpStr[42]=CylRotate.ubValveDiv;      //转开罐盖
            ucTmpStr[43]=CylRotate.ubValveReg;      //归中罐盖
            ucTmpStr[44]=CylLock.ubValveLock;       //上锁安全锁
            ucTmpStr[45]=CylLock.ubValveUnlock;     //解锁安全锁
            ucTmpStr[46]=CylClamp.ubValveRelease;   //松开罐盖
            ucTmpStr[47]=CylClamp.ubValveClamp;     //夹紧罐盖
            ucTmpStr[48]=CylPreChg.ubValvePreOn;    //打开预加压（电磁阀）
            ucTmpStr[49]=CylDrain.ubValveDisOn;     //泄压
            ucTmpStr[50]=CylDrain.ubValveDisOff;    //保压
            ucTmpStr[51]=CylDoor.ubValveOpen;       //开舱门
            ucTmpStr[52]=CylDoor.ubValveClose;      //关舱门
            ucTmpStr[53]=TnkBlow.ubValve;           //取罐
            ucTmpStr[54]=FanExhaust.ubValve;        //风机
            ucTmpStr[55]=CylPreChg.ubValvePreOff;   //关闭预加压（电磁阀）
            ucTmpStr[56]=CylPreChg.ubOpenOk;        //预加压打开位置到达（传感器）
            ucTmpStr[57]=CylPreChg.ubCloseOk;       //预加压关闭位置到达（传感器）

        break;

        case hmiREADSERIALBIT1:             //查询设备序列号  0x63
            ucTmpStr[6]=TMSN[0];//0x50;//P
            ucTmpStr[7]=TMSN[1];//0x53;//S
            ucTmpStr[8]=TMSN[2];//0x31;//1
            ucTmpStr[9]=TMSN[3];//0x32;//2
            ucTmpStr[10]=TMSN[4];//0x31;//1
            ucTmpStr[11]=TMSN[5];//0x37;//7
            ucTmpStr[12]=TMSN[6];//0x42;//B
            ucTmpStr[13]=TMSN[7];//0x32;//2
            ucTmpStr[14]=TMSN[8];//0x39;//9
            ucTmpStr[15]=TMSN[9];//0x32;//2
            ucTmpStr[16]=TMSN[10];//0x38;//8
            ucTmpStr[17]=TMSN[11];//0x20;// 
        break;
        
        case hmiREADVERBIT1:             //查询设备固件版本号  0x64 TANK-MAX-V1.1-20240701
            ucTmpStr[6]=TMVER[0];//0x54;   //T
            ucTmpStr[7]=TMVER[1];//0x41;   //A
            ucTmpStr[8]=TMVER[2];//0x4E;   //N
            ucTmpStr[9]=TMVER[3];//0x4B;   //K
            ucTmpStr[10]=TMVER[4];//0x2D;  //-
            ucTmpStr[11]=TMVER[5];//0x4D;  //M
            ucTmpStr[12]=TMVER[6];//0x41;  //A
            ucTmpStr[13]=TMVER[7];//0x58;  //X
            ucTmpStr[14]=TMVER[8];//0x2D;  //-
            ucTmpStr[15]=TMVER[9];//0x56;  //V
            ucTmpStr[16]=TMVER[10];//0x31;  //1
            ucTmpStr[17]=TMVER[11];//0x2E;  //.
            ucTmpStr[18]=TMVER[12];//0x31;  //1
            ucTmpStr[19]=TMVER[13];//0x2D;  //-
            ucTmpStr[20]=TMVER[14];//0x32; //2
            ucTmpStr[21]=TMVER[15];//0x30; //0
            ucTmpStr[22]=TMVER[16];//0x32; //2
            ucTmpStr[23]=TMVER[17];//0x34; //4
            ucTmpStr[24]=TMVER[18];//0x30; //0
            ucTmpStr[25]=TMVER[19];//0x37; //7
            ucTmpStr[26]=TMVER[20];//0x30; //0
            ucTmpStr[27]=TMVER[21];//0x31; //1
            ucTmpStr[28]=TMVER[22];//0x20;
            ucTmpStr[29]=TMVER[23];//0x20;
            ucTmpStr[30]=TMVER[24];//0x20;
            ucTmpStr[31]=TMVER[25];//0x20;
            ucTmpStr[32]=TMVER[26];//0x20;
            ucTmpStr[33]=TMVER[27];//0x20;
        break;
        
        case hmiPOSTPARASBIT1:                        //主动上报仪器参数     0x65
            ucTmpStr[6]=TPSensor.ucTemp_H;            //罐内温度H
            ucTmpStr[7]=TPSensor.ucTemp_L;            //罐内温度L
            ucTmpStr[8]=0x00;                         //目标温度H,Magnetron.ucTarTemp_H目标温度作废，强制传0
            ucTmpStr[9]=0x00;                         //目标温度L,Magnetron.ucTarTemp_L目标温度作废，强制传0
            ucTmpStr[10]=Magnetron.ucMagPower_HH;     //微波电源输出功率HH
            ucTmpStr[11]=Magnetron.ucMagPower_H;      //微波电源输出功率H
            ucTmpStr[12]=Magnetron.ucMagPower_L;      //微波电源输出功率L
            ucTmpStr[13]=Magnetron.ucMagPower_LL;     //微波电源输出功率LL
            ucTmpStr[14]=TPSensor.ucPress_H;          //罐内压力H
            ucTmpStr[15]=TPSensor.ucPress_L;          //罐内压力L
            ucTmpStr[16]=FlowSensor.ucFlowRate;       //当前冷却液流量*10的数值
            ucTmpStr[17]=!AirPress.ubErr;             //低压气源状态
            ucTmpStr[18]=TPSensor.ucTempMag_H;        //磁控管温度H
            ucTmpStr[19]=TPSensor.ucTempMag_L;        //磁控管温度L
            ucTmpStr[20]=!FlowSensor.ubErr;           //冷却水状态
            ucTmpStr[21]=TMPry.ubOriginPosPry;        //仪器是否在初始位置，1在初始位置，0不在初始位置
            ucTmpStr[22]=TMPry.ubEnergyPlatPry;       //能源平台是否正常，1正常，0异常
            ucTmpStr[23]=TPSensor.ucPressLimCal_H;    //极限压力预警计算值*100后取整高字节数据
            ucTmpStr[24]=TPSensor.ucPressLimCal_L;    //极限压力预警计算值*100后取整低字节数据
            ucTmpStr[25]=!CylDoor.ubInOk;             //舱门状态 1表示舱门开 0表示舱门关(只要门没有关好，均表示门是打开的)
            ucTmpStr[26]=FanExhaust.ubValve;          //风扇状态 1表示风扇开 0表示风扇关
        
        break;
        
        case hmiCLOSEPOSCHKBIT1:                         //查询仪器是否在闭合位置
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiEMBTNCHKBIT1:                            //查询急停按钮状态
             ucTmpStr[6]=(uint8_t)(usData>>8);
        
        break;
/***********************************0x70~0x7F***********************************/
        case hmiCROSSCHKOFFBIT1:                         //关闭位置互锁 0x70
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
                
        case hmiCROSSCHKONBIT1:                          //打开位置互锁    0x71
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiPRESSSENSORZEROBIT1:                     //压力传感器调零 0x72
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        

        case hmiDATESETBIT1:                             //仪器属性日期设定 0x75
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;

        
        case hmiPRTEEPROMBIT1:                           //打印EEPROM芯片内部信息 0x76
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiMAGWORKTIMEBIT1:                         //磁控管本次工作时间 0x77
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiMAGWORKTOTALTIMEBIT1:                    //磁控管总工作时间 0x78
             ucTmpStr[6]=Magnetron.ucMagWorkTotalTime_HH;
             ucTmpStr[7]=Magnetron.ucMagWorkTotalTime_H;
             ucTmpStr[8]=Magnetron.ucMagWorkTotalTime_L;
             ucTmpStr[9]=Magnetron.ucMagWorkTotalTime_LL;
        break;                                             
         
        case hmiTEMPMAXLIMITBIT1:                         //仪器属性最高温度限制 0x79
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;

        case hmiDEFTEMPOFRESETBIT1:                       //默认复位开罐温度 0x7A
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiHEATTIMELIMITBIT1:                        //单次加热总时间限制设定 0x7B
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiPRESSSENSORZEROPARABIT1:                  //压力传感器零点参数设定 0x7C
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiLOGFUNBIT1:                                //打印日志功能设置 0x7F
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
/***********************************0x80~0x8F***********************************/
        case hmiLEDREDBIT1:
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiLEDGREENBIT1:
             ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        case hmiLEDBLUEBIT1:
            ucTmpStr[6]=(uint8_t)(usData>>8); 
        
        break;
        
        default:
        break;
    }
    //AA 55 SIZE CMD DATA SUM CC 33
    //5.构造SUM
    for(ucI=2;ucI<ucLen-4;ucI++)
    {
       usTmpSum+=ucTmpStr[ucI];           
    }
    ucTmpStr[ucLen-4]=(uint8_t)(usTmpSum >>8);            //取高8位
    ucTmpStr[ucLen-3]=(uint8_t)(usTmpSum &0x00FF);        //取低8位
    //6.构造包尾
    ucTmpStr[ucLen-2]=hmiTAILBIT0;            //包尾 bit0
    ucTmpStr[ucLen-1]=hmiTAILBIT1;            //包尾 bit1      

//发送一位需要时间1/115200，发送1个字节8+2位校验需要10/115200，发送60个字节需要600/115200约等5.2ms ,故设定超时时间为10ms
    HAL_UART_Transmit(&hmiHUART_HMI,ucTmpStr,ucLen,hmiSENDTIMEOVER);  //strlen((const char*)ucTmpStr)
//    HAL_Delay(10);//延时10ms
}

/*
    * @name   HMI_Protocol
    * @brief  HMI协议解析
    * @param  None 
    * @retval None      
*/
static void HMI_Protocol(void)
{
   
    uint8_t ucI,ucJ,ucK=0,ucTmpCount=0;
    uint16_t usTmpSum=0;
    uint8_t ucTmpBuff[hmiREC_BUFF_LEN]={0};
    ubool_t ubHead0=FALSE;
    ubool_t ubHead1=FALSE;
    //先停止DMA,DMA接收方式为Circle（如果是Normal意思是只接收一次，就不需要停止）
    HMI.Stop();
    
    for(ucI=0;ucI<hmiREC_BUFF_LEN;ucI++)
    {
        //包头检测
        if(ucHMI_Rec_Buff[ucI]==hmiHEADBIT0)                                //0xAA
        {
            ubHead0=TRUE;
            //记下AA的位置
            ucK=ucI;
        }
        else if(ubHead0&&ucHMI_Rec_Buff[ucI]==hmiHEADBIT1&&ucI==(ucK+1) )   //0xAA后面确实是0x55
        {
            ubHead0=FALSE;
            ubHead1=TRUE;
            ucTmpCount=0;
            usTmpSum=0;
        }
        else
        {
            ubHead0=FALSE;
        }
        
        //存储数据
        if(ubHead1)                                                       //确认0xAA后面跟着0x55,数据存起来（不包括0xAA）
        {
            //数组边界检查
            if(ucTmpCount>hmiREC_BUFF_LEN-1)
                return;
            ucTmpBuff[ucTmpCount++]=ucHMI_Rec_Buff[ucI]; //ucTmpBuff[0]=0x55(AA没有存)
        }

        //如果满足最小帧数据长度要求 且不超限
        if(ucTmpCount>=9&&ucTmpCount<hmiREC_BUFF_LEN-1)//一帧完成的数据长度最小为10(不包括AA的是9)
        {
            //包尾检测 0xCC 0x33
            if((ucTmpBuff[ucTmpCount - 2] == hmiTAILBIT0)&&(ucTmpBuff[ucTmpCount - 1] == hmiTAILBIT1))
            {
                //统计数据和（不包括包头0xAA 0x55及包尾0xCC 0x33 以及校验和本身）
                for(ucJ = 1; ucJ < (ucTmpCount - 4); ucJ++)
                    usTmpSum += ucTmpBuff[ucJ];

                //长度与求和校验（目前下位机收到的指令最大长度是00 0F）
                if(   (ucTmpBuff[1]==0x00&&ucTmpBuff[2]== (ucTmpCount + 1) )  &&(  ((uint8_t)(usTmpSum>>8) ==ucTmpBuff[ucTmpCount-4])&&( (uint8_t)(usTmpSum&0x00FF)==ucTmpBuff[ucTmpCount-3]   ) ) )
                {
                    //把0xAA补上
                    HMI.ucRec_Buff[HMI.ucRecX][0]=hmiHEADBIT0;
                    //ucJ从1开始存，第一个数据为0x55
                    for(ucJ = 1; ucJ < ucTmpCount+1; ucJ++)
                    {
                        //把符合要求的指令存进二维数组
                        HMI.ucRec_Buff[HMI.ucRecX][ucJ] = ucTmpBuff[ucJ-1];
                    }
                    //HMI.ucRecX加1，并检查是否超过限定
                    if(++HMI.ucRecX > hmiREC_BUFF_SIZE-1)
                        HMI.ucRecX = 0;
                }
                //最后清零
                ubHead0=FALSE;
                ubHead1=FALSE;
                ucTmpCount=0;
                usTmpSum=0;
                //清除临时缓冲区
                memset(ucTmpBuff,0,hmiREC_BUFF_LEN);
            }
        }
    }
    //最后清除接收数据缓冲区
    memset(ucHMI_Rec_Buff,0,hmiREC_BUFF_LEN);

}
/*
    * @name   HMI_Handler
    * @brief  数据处理
    * @param  None 
    * @retval None      
*/
static void HMI_Handler(void)
{
    uint8_t ucI;
//    uint8_t ucJ;
//    for(ucI=0;ucI<hmiREC_BUFF_SIZE;ucI++)
//    {
//        for(ucJ=0;ucJ<hmiREC_BUFF_LEN;ucJ++)
//        {
//            Log_printf(TMPry.ubLogFun,"%c",HMI.ucRec_Buff[ucI][ucJ]) ;
//        }
//       Log_printf(TMPry.ubLogFun,"\r\n\r\n\r\n");
//    }
    
 
    for(ucI=0;ucI<hmiREC_BUFF_SIZE;ucI++)
    {
     //判定一下包头是否已经被处理(被处理的是0)
     if(HMI.ucRec_Buff[ucI][0]==hmiHEADBIT0)
     {
        switch(HMI.ucRec_Buff[ucI][5])
        {
/***********************************0x00~0x0F***********************************/
            case hmiHANDSHAKEBIT1:       //0x00 握手 
               TMPry.ubHandShakeTreat=TRUE;
            break;
            
            case hmiBLONBIT1:                                        //打开BL模式 0x01

                    STMFLASH.ubBLONTreat=TRUE;
            break;
            
            case hmiBLOFFBIT1:                                       //关闭BL模式 0x02

                    STMFLASH.ubBLOFFTreat=TRUE;
            break;
            
            case hmiLIFEBIT1:                                       //上位机状态指令 0x03
                    TMPry.ucAliveCnt=pubALIVENUM;                   //上位机状态计数器赋初值
                    TMPry.ubAliveHeat=TRUE;                         //上位机状态加热标志
            break;
            
            case hmiSHUTDOWNBIT1:        //0x0A 上位机要关机 
               //这里写to do.... 
            break;

            case hmiSETSERIALBIT1:       //0x0B 设置序列号18个字节
                ;
            break;

            case hmiSETPWDBIT1:      //0x0C 设置云密码
                ;
            break;

            case hmiREADPWDBIT1:     //0x0D 读取云密码
                ;
            break;

            case hmiPOSTALARMBIT1:       //0x0E 仪器异常，发送故障码

            break;
/***********************************0x10~0x1F***********************************/
            case hmiHEATONBIT1:       //0x10 开始加热
                Magnetron.usTarTemp=(uint16_t)(HMI.ucRec_Buff[ucI][6] <<8 | HMI.ucRec_Buff[ucI][7]);    //两个字节数据组装成双字节数据
                Magnetron.ucHType=(uint8_t)HMI.ucRec_Buff[ucI][8];                                      //加热类型0-标准；1-爬坡；2-功率
                Magnetron.usHSec=(uint16_t)(HMI.ucRec_Buff[ucI][9] <<8 | HMI.ucRec_Buff[ucI][10]);      //爬坡时间，单位秒，最大3600
                Magnetron.ucHPara=(uint8_t)HMI.ucRec_Buff[ucI][11];                                     //加热系数（通讯协议更新后V3.2）
                //Magnetron.ucHPara=20;                                                                 //通讯协议更新前V3.1
                Magnetron.usHTime=0;                                                                    //对加热次数清零
                Magnetron.ucMRun=1;                                                                     //可加热运行标志置1
                Magnetron.ubHRun=FALSE;                                                                 //未保温
                Magnetron.ubHeatOnTreat=TRUE;                                                           //开始加热指令需要处理
            break; 
            
            case hmiHEATPAUSEBIT1:       //0x11 暂停加热
                Magnetron.ucMRun=2;                                                                     //可加热运行标志置2
                Magnetron.ubHeatPauseTreat=TRUE;                                                        //暂停加热指令需要处理
            break;
            
            case hmiHEATOFFBIT1:       //0x11 停止加热
                Magnetron.usCTime=0;                                                                    //对冷却次数清零
                Magnetron.ucMRun=0;                                                                     //可加热运行标志置0
                Magnetron.ubEnFlag=FALSE;                                                               //可持续加热标志置0，用于多段加热的时候给 加热时间限制 清零的标志
                Magnetron.ubHeatOffTreat=TRUE;                                                          //停止加热指令需要处理
            break;
            
           case hmiHUCHKFUNBIT1:        //0x15  升温检测功能设置及参数设定    
                Magnetron.ubHeatTempChkFun=(ubool_t)((uint8_t)HMI.ucRec_Buff[ucI][6]);
                Magnetron.ucHeatUpRate=(uint8_t)((uint16_t)(HMI.ucRec_Buff[ucI][7] <<8 | HMI.ucRec_Buff[ucI][8]));    //两个字节数据组装成双字节数据
                Magnetron.ubHeatTempChkFunTreat=TRUE;
            break;
            
            case hmiPCHKFUNBIT1:        //0x16  压力检测功能设置及参数设定
                Magnetron.ubPressChkFun=(ubool_t)((uint8_t)HMI.ucRec_Buff[ucI][6]);
                Magnetron.ucPressChkHeatUpPara=(uint8_t)((uint16_t)(HMI.ucRec_Buff[ucI][7] <<8 | HMI.ucRec_Buff[ucI][8]));    //两个字节数据组装成双字节数据
                Magnetron.ucPressChkHeatKeepPara=(uint8_t)((uint16_t)(HMI.ucRec_Buff[ucI][9] <<8 | HMI.ucRec_Buff[ucI][10]));    //两个字节数据组装成双字节数据
                Magnetron.ubPressChkFunTreat=TRUE;
            break;
            
            case hmiCDCHKFUNBIT1:       //0x17  冷却检测功能设置及参数设定
                Magnetron.ubCoolTempChkFun=(ubool_t)((uint8_t)HMI.ucRec_Buff[ucI][6]);
                Magnetron.ucCoolDownRate=(uint8_t)((uint16_t)(HMI.ucRec_Buff[ucI][7] <<8 | HMI.ucRec_Buff[ucI][8]));    //两个字节数据组装成双字节数据
                Magnetron.ubCoolTempChkFunTreat=TRUE;
            break;
            
            
            
            
            
/***********************************0x20~0x2F***********************************/
            case hmiDIVERSIONBIT1:   //0x20 转开罐盖
                CylRotate.ubDivTreat=TRUE;
            break;

            case hmiREGRESSBIT1:     //0x21 归中罐盖
                CylRotate.ubRegTreat=TRUE;
            break;


            case hmiLIFTUPBIT1:      //0x22 提升罐盖
                CylLift.ubUpTreat=TRUE;
            break;
            
            case hmiPUTDOWNBIT1:     //0x23下降罐盖
                CylLift.ubDownTreat=TRUE;
            break;
            

            case hmiRELEASEBIT1:     //0x24 松开罐盖
                CylClamp.ubReleaseTreat=TRUE;
            break;
            
            case hmiCLAMPBIT1:       //0x25 夹紧罐盖
                CylClamp.ubClampTreat=TRUE;
            break;
            

            
            case hmiLOCKBIT1:        //0x26 上锁
                CylLock.ubLockTreat=TRUE;
               
            break;
            
            case hmiUNLOCKBIT1:      //0x27 解锁
                CylLock.ubUnlockTreat=TRUE;
            break;
            
            case hmiOPENBIT1:        //0x28 开门
                CylDoor.ubOpenTreat=TRUE;
            break;
            
            case hmiCLOSEBIT1:       //0x29 关门
                CylDoor.ubCloseTreat=TRUE;
            break;
            
            case hmiBLOWONBIT1:         //0x2A   打开取罐
                TnkBlow.ubBlowOnTreat=TRUE;
            break;
            
            case hmiBLOWOFFBIT1:         //0x2B  关闭取罐
                TnkBlow.ubBlowOffTreat=TRUE;
            break;
            
            case hmiDISCHARGEONBIT1:     //0x2C 打开泄压阀
                CylDrain.ubDisChargeOnTreat=TRUE;    //打开泄压阀指令需要处理
            break;
            
            case hmiDISCHARGEOFFBIT1:    //0x2D 关闭泄压阀
                //CylDrain.ucFlag=2;        //保留，通过关闭泄压阀指令来 停止泄压流程51指令
                CylDrain.ubDisChargeOffTreat=TRUE;   //关闭泄压阀指令需要处理
            break;
            

/***********************************0x40~0x4F***********************************/
            case hmiAIRPRESSONBIT1:         //0x40    打开低压气源
                AirPress.ubAirPressOnTreat=TRUE;
            break;
            
            case hmiAIRPRESSOFFBIT1:       //0x41  关闭低压气源
                AirPress.ubAirPressOffTreat=TRUE;
            break;
            
            case hmiFANONBIT1:       //0x42 打开风扇成功
                FanExhaust.ubExhaustOnTreat=TRUE;
            break;
            
            case hmiFANOFFBIT1:      //0x43 关闭风扇成功
                FanExhaust.ubExhaustOffTreat=TRUE;
            break;
            

            case hmiPRECHARGEONBIT1:         //0x44 打开预加压阀
                CylPreChg.ubPreChargeOnTreat=TRUE;      //打开预加压阀指令 需要处理
            break;
            
            case hmiPRECHARGEOFFBIT1:        //0x45 关闭预加压
                CylPreChg.ubFlag=FALSE;             //保留，目的是可以通过45指令来关闭预加压流程50指令
                CylPreChg.ubPreChargeOffTreat=TRUE;     //关闭预加压阀指令 需要处理
            break;
            

            case hmiWAVEPOWERONBIT1:     //0x46 打开微波电源成功
                SldRelay.ubWavePowerOnTreat=TRUE;
            break;
            
            case hmiWAVEPOWEROFFBIT1:        //0x47 关闭微波电源成功
                SldRelay.ubWavePowerOffTreat=TRUE;
            break;
            
            case hmiFANCOOLINGONBIT1:       //0x48 打开罐盖冷却电机成功
                FanCooling.ubCoolingOnTreat=TRUE;
            break;
            
            case hmiFANCOOLINGOFFBIT1:      //0x43 关闭罐盖冷却电机成功
                FanCooling.ubCoolingOffTreat=TRUE;
            break;
/***********************************0x50~0x5F***********************************/
            case hmiPRECHARGEPRSBIT1:                                        //预加压控制流程 0x50
                //获取预加压的目标压力
                CylPreChg.usTarPress= (uint16_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] );//两个字节数据组装成双字节数据
                CylPreChg.ubFlag=TRUE;
                CylPreChg.ubPreChargePrsTreat=TRUE;                                 //预加压流程指令 需要处理
                CylPreChg.ubSpFun=TRUE;                                             //启动预加压特殊功能（预加压之前打开泄压一小段时间后在关闭）
            break;
            
            case hmiDISCHARGEPRSBIT1:                                        //流程泄压控制流程  0x51
//                CylDrain.ucFlag=3;
                CylDrain.ubDisChargePrsTreat=TRUE;                                   //流程泄压指令需要处理
                Magnetron.ucMRun=6;                                                  //非加热（停止检查冷却速率）
            break;

            
            
            case hmiPRECHARGEPRSTIMEOUTBIT1:                                 //0x53 预加压超时时间设定
                //获取预加压超时时间设定参数
                CylPreChg.usTimeOut= (uint16_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] );//两个字节数据组装成双字节数据
                CylPreChg.ubPreChargePrsTimeOutTreat=TRUE;                    ////预加压流程超时时间设定指令 需要处理
            break;
            
            
            case hmiPRECHARGEPRSTIMECLEARBIT1:                                  //预加压流程清洗时间参数设定 0x54
                 CylPreChg.ucTimeClear=(uint8_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] );//两个字节数据组装成双字节数据
                 CylPreChg.ubPreChargePrsTimeClearTreat=TRUE;
            break;
                        
            case hmiCOOLINGHLBIT1:                                          //冷却流量上限设定 0x55
                 FlowSensor.ucCoolingHL=(uint8_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] );//两个字节数据组装成双字节数据
                 FlowSensor.ubCoolingHLTreat=TRUE;
            break;
            
            case hmiCOOLINGLLBIT1:                                          //冷却流量下限设定 0x56
                 FlowSensor.ucCoolingLL=(uint8_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] );//两个字节数据组装成双字节数据
                 FlowSensor.ubCoolingLLTreat=TRUE;
            break;
            
            case hmiDISCHARGEPRSTIMEOUTBIT1:                                 //0x57 泄压流程超时时间设定
                //获取泄压流程超时时间设定参数
                CylDrain.usTimeOut= (uint16_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] );//两个字节数据组装成双字节数据
                CylDrain.ubDisChargePrsTimeOutTreat=TRUE;                    //泄压流程超时时间设定指令 需要处理
            break;
            
            case hmiDISCHARGEPRSDELAYBIT1:                               //泄压流程延时时间设定 0x58
                  CylDrain.usTimeDelay=(uint16_t)((uint16_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] )-6);  //两个字节数据组装成双字节数据,下位机延时比上位机设定值少6
                  CylDrain.ubDisChargePrsDelayTreat=TRUE;
            break;
            
/***********************************0x60~0x6F***********************************/
            case hmiORIGINPOSCHKBIT1:                                 //查询仪器是否在初始位置 0x60
                TMPry.ubOriginPosTreat=TRUE;
            break;
            
            case hmiENERGYPLATCHKBIT1:                                 //查询仪器能源平台状态 0x61
                TMPry.ubEnergyPlatTreat=TRUE;
            break;
            
            case hmiSVCHKBIT1:                                 //查询传感器-电磁阀状态 0x62
                TMPry.ubSVTreat=TRUE;
            break;
            
            case hmiREADSERIALBIT1:                                 //查询仪器序列号 0x63
                TMPry.ubSNTreat=TRUE;
            break;
            
            case hmiREADVERBIT1:                                 //查询仪器固件版本 0x64
                TMPry.ubVerTreat=TRUE;
            break;
            
            case hmiPOSTPARASBIT1:                                 //主动上报仪器参数 0x65
            //主动上报，啥也不用干
               
            break;
            
            case hmiCLOSEPOSCHKBIT1:                                 //查询机器是否在闭合位置 0x66
                TMPry.ubClosePosChkTreat=TRUE;
            break;
                
                
            case hmiEMBTNCHKBIT1:                                 //查询急停按钮状态 0x67
                TMPry.ubEmBtnChkTreat=TRUE;
            break;
            
            
/***********************************0x70~0x7F***********************************/
            case hmiCROSSCHKONBIT1:                                     //0x70 打开位置互锁
                 TMPry.ubCrossChkOnTreat=TRUE;
            break;
            
            case hmiCROSSCHKOFFBIT1:                                    //0x71 关位置互锁
                 TMPry.ubCrossChkOffTreat=TRUE; 
            break;

            case hmiPRESSSENSORZEROBIT1:                                //0x72 传感器调零
                 TPSensor.ubPressSensorZeroTreat=TRUE;
            break;

             


            case hmiDATESETBIT1:                                        //0x75 仪器日期属性设定
                TMPry.usYears=(uint16_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] );//两个字节数据组装成双字节数据
                TMPry.ucMouths=HMI.ucRec_Buff[ucI][8];
                TMPry.ucDays=HMI.ucRec_Buff[ucI][9];
                TMPry.ubDateSetTreat=TRUE;
            break;
            
            
            case hmiPRTEEPROMBIT1:                                      //0x76 打印EPPROM内部信息
                TMPry.ubPrintEEPRomTreat=TRUE;
            break;

            case hmiMAGWORKTIMEBIT1:                                    //磁控管本次工作时间 0x77
                Magnetron.ulMagWorkCurTime=(uint32_t)( (  (uint32_t)HMI.ucRec_Buff[ucI][6] <<24  )  |  ( (uint32_t)HMI.ucRec_Buff[ucI][7]<<16  ) |  ( (uint32_t)HMI.ucRec_Buff[ucI][8]<<8  )  |  (uint32_t)HMI.ucRec_Buff[ucI][9] );
                Magnetron.ubMagWorkCurTimeTreat=TRUE;
            break;
            
            case hmiMAGWORKTOTALTIMEBIT1:                               //磁控管总工作时间 0x78
                Magnetron.ubMagWorkTotalTimeTreat=TRUE;
            break;
             
            case hmiTEMPMAXLIMITBIT1:                                   //最高加热温度限制 0x79
                 Magnetron.usTempMaxLimitPara=(uint16_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] );//两个字节数据组装成双字节数据
                 Magnetron.ubTempMaxLimitTreat=TRUE;
            break;

            case hmiDEFTEMPOFRESETBIT1:                                  //默认复位开罐温度 0x7A
                  TMPry.fDefTempOfResetPara=(float)((uint16_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] ));//两个字节数据组装成双字节数据
                  TMPry.ubDefTempOfResetTreat=TRUE;
            break;
            
            case hmiHEATTIMELIMITBIT1:                                  //单次加热时间限制设定 0x7B
                  Magnetron.usHeatTimeLimitPara=(uint16_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] );  //两个字节数据组装成双字节数据
                  Magnetron.ubHeatTimeLimitTreat=TRUE;
            break;
            
            case hmiPRESSSENSORZEROPARABIT1:                                    //压力传感器零点参数设定 0x7C
                 TPSensor.fPressSensorZeroPara=(float)(  (uint16_t)( (  (uint16_t)HMI.ucRec_Buff[ucI][6] <<8  )  | HMI.ucRec_Buff[ucI][7] )*0.01f    );  //两个字节数据组装成双字节数据
                 TPSensor.ubPressSensorZeroParaTreat=TRUE;
            break;
                 
            case hmiLOGFUNBIT1:                                                 //打印日志功能设置 0x7F
                 TMPry.ubLogFun=(ubool_t)((uint8_t)HMI.ucRec_Buff[ucI][6]);
                 TMPry.ubLogFunTreat=TRUE;
            break;
                 
    /***********************************0x80~0x8F***********************************/
            case hmiLEDREDBIT1:
                    LightLed.ucColor=0;
                    LightLed.ubRedTreat=TRUE;
            break;
            
            case hmiLEDGREENBIT1:
                    LightLed.ucColor=1;
                    LightLed.ubGreenTreat=TRUE;
            break;
            
            case hmiLEDBLUEBIT1:
                    LightLed.ucColor=2;
                    LightLed.ubBlueTreat=TRUE;
            break;
        
        
        
/***********************************default*************************************/
            default:
                    //do nothing
            break;
        
        
        }
      }
     //第i行已经被处理把包头更改
     HMI.ucRec_Buff[ucI][0]=0;
    }

}
/********************************************************
  End Of File
********************************************************/
