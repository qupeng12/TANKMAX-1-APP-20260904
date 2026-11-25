#include "myapp.h"

/* Private variables----------------------------------------------------------*/
static void Init(void);                                                 //AT24C04芯片初始化  
static void Write_Byte(uint16_t, uint8_t);                               //向AT24C04芯片的固定地址写入一个字节的数据
static uint8_t Read_Byte(uint16_t);                                     //从AT24C04芯片的固定地址读取一个字节的数据
static void Write_Multi_Bytes(uint16_t, uint32_t, uint8_t);               //向AT24C04芯片的特定地址写入一定长度的数据
static uint32_t Read_Multi_Bytes(uint16_t, uint8_t);                     //从AT24C04芯片的特定地址读取一定长度的数据
static void PWrite_Multi_Bytes(uint16_t, uint8_t*, uint16_t);             //从特定地址中提取数据后向AT24C04芯片的特定地址写入一定长度的数据
static void PRead_Multi_Bytes(uint16_t, uint8_t*, uint16_t);              //从AT24C04芯片的特定地址读取一定长度的数据,并存放到相应的数据地址中
static void AT24_Reset(uint8_t data_init_data);
/* Public variables-----------------------------------------------------------*/

AT24_t AT24 =
{
    Init,               //void    (*Init)(void);                                     //初始化
    Write_Byte,         //void    (*Write_Byte)(uint16_t,uint8_t);                   //写一个字节，形参1地址，形参2为一个字节的数据
    Read_Byte,          //uint8_t  (*Read_Byte)(uint16_t);                            //读取一个字节数据，形参为地址，返回值为一个字节的数据
    Write_Multi_Bytes,  //void    (*Write_Multi_Bytes)(uint16_t,uint32_t,uint8_t);   //向特定地址写入一定长度数据，形参1起始地址，形参2数据，形参3数据长度
    Read_Multi_Bytes,   //uint32_t (*Read_Multi_Bytes)(uint16_t,uint8_t);             //从特定地址读取一定长度数据，形参1起始地址，形参2数据长度
    PWrite_Multi_Bytes, //void    (*PWrite_Multi_Bytes)(uint16_t,uint8_t*,uint16_t);  //向特定地址写入特定地址的数据，形参1起始地址，形参2数据的起始地址，形参3数据长度
    PRead_Multi_Bytes,   //void    (*PRead_Multi_Bytes)(uint16_t,uint8_t*,uint16_t);   //从特定地址读取一定长度数据并存入特定地址中，形参1起始地址，形参2存放数据的起始地址，形参3数据长度
    AT24_Reset,         //void    (*AT24_Reset)(uint8_t data_init_data);                          //AT24C04芯片复位
};

void AT24_Reset(uint8_t data_init_data)
{
    /*****************仪器参数***********************/
    AT24.Write_Multi_Bytes(pubSN_ADDR, 0x00, 12);                                                           //写入12字节为0的SN序列号
    AT24.Write_Multi_Bytes(pubPRESSZERO_ADDR, (uint32_t)pubPRESSZERO_DEFVALUE, 4);                          //写入相对压力零点数据默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubPRECHARGETIMEOUT_ADDR, (uint32_t)pubPRECHARGETIMEOUT_DEFVALUE, 4);            //写入预加压超时时间默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubDISCHARGETIMEOUT_ADDR, (uint32_t)pubDISCHARGETIMEOUT_DEFVALUE, 4);            //写入泄压超时时间默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubTEMPMAXLIMIT_ADDR, (uint32_t)pubTEMPMAXLIMIT_DEFVALUE, 4);                    //写入仪器最高温度限制默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubPRESSMAXLIMIT_ADDR, (uint32_t)pubPRESSMAXLIMIT_DEFVALUE, 4);                  //写入仪器最高压力限制默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubDEFAULTTEMPOFRESET_ADDR, (uint32_t)pubDEFAULTTEMPOFRESET_DEFVALUE, 4);        //写入默认开罐温度默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubTEMPZERO_ADDR, (uint32_t)pubTEMPZERO_DEFVALUE, 4);                            //写入相对温度零点数据默认值，存储长度4字节
    if(data_init_data != 0xAA)
        AT24.Write_Multi_Bytes(pubTOTALTIMEOFMAG_ADDR, (uint32_t)pubTOTALTIMEOFMAG_DEFVALUE, 4);                //写入仪器磁控管工作时间默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubHEATTIMELIMIT_ADDR, (uint32_t)pubHEATTIMELIMIT_DEFVALUE, 4);                  //写入仪器加热时间限制默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubDISCHARGEPRSDELAY_ADDR, (uint32_t)pubDISCHARGEPRSDELAY_DEFVALUE, 4);          //写入仪器泄压流程延时时间默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubCOOLINGHL_ADDR, (uint32_t)pubCOOLINGHL_DEFVALUE, 4);                          //写入冷却流量上限默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubCOOLINGLL_ADDR, (uint32_t)pubCOOLINGLL_DEFVALUE, 4);                          //写入冷却流量下限默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubPRECHARGEPRSTIMECLEAR_ADDR, (uint32_t)pubPRECHARGEPRSTIMECLEAR_DEFVALUE, 4);  //写入预加压流程清洗时间设定默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubHEATUPCHKFUN_ADDR, (uint32_t)pubHEATUPCHKFUN_DEFVALUE, 4);                    //写入升温检测功能设置默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubHEATUPCHKPARA_ADDR, (uint32_t)pubHEATUPCHKPARA_DEFVALUE, 4);                  //写入升温检测参数设置默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubPRESSCHKFUN_ADDR, (uint32_t)pubPRESSCHKFUN_DEFVALUE, 4);                      //写入压力检测功能设置默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubPRESSCHKHEATUPPARA_ADDR, (uint32_t)pubPRESSCHKHEATUPPARA_DEFVALUE, 4);        //写入压力检测升温参数设定默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubPRESSCHKHEATKEEPPARA_ADDR, (uint32_t)pubPRESSCHKHEATKEEPPARA_DEFVALUE, 4);    //写入压力检测保温参数设定默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubCOOLDOWNCHKFUN_ADDR, (uint32_t)pubCOOLDOWNCHKFUN_DEFVALUE, 4);                //写入冷却检测功能设置默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubCOOLDOWNCHKPARA_ADDR, (uint32_t)pubCOOLDOWNCHKPARA_DEFVALUE, 4);              //写入冷却检测参数设定默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubPRESSSENSORZEROPARA_ADDR, (uint32_t)pubPRESSSENSORZEROPARA_DEFVALUE, 4);      //写入压力传感器零点参数设定默认值，存储长度4字节
    AT24.Write_Multi_Bytes(pubLOGFUN_ADDR, (uint32_t)pubLOGFUN_DEFVALUE, 4);                                //写入打印日志功能设置默认值，存储长度4字节
    if(data_init_data != 0xAA)
    {
        /*****************仪器黑匣子***********************/
        AT24.Write_Multi_Bytes(pubTOTALNUMOFFAULT_ADDR, 0x00000009, 4);           //写入总报警数9，长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR, 0x07E70C10, 4);                //写入测试用的第1条报警的日期部分，存储长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 4, 0x5103, 2);                  //写入测试用的第1条报警的报警部分，存储长度2字节

        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 6, 0x07E70C10, 4);              //写入测试用的第2条报警的日期部分，存储长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 10, 0x6901, 2);                 //写入测试用的第2条报警的报警部分，存储长度2字节

        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 12, 0x07E70C10, 4);             //写入测试用的第3条报警的日期部分，存储长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 16, 0x6A01, 2);                 //写入测试用的第3条报警的报警部分，存储长度2字节

        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 18, 0x07E70C10, 4);             //写入测试用的第4条报警的日期部分，存储长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 22, 0x1A01, 2);                 //写入测试用的第4条报警的报警部分，存储长度2字节

        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 24, 0x07E70C10, 4);             //写入测试用的第5条报警的日期部分，存储长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 28, 0x5D00, 2);                 //写入测试用的第5条报警的报警部分，存储长度2字节

        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 30, 0x07E70C10, 4);             //写入测试用的第6条报警的日期部分，存储长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 34, 0x6701, 2);                 //写入测试用的第6条报警的报警部分，存储长度2字节

        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 36, 0x07E70C10, 4);             //写入测试用的第7条报警的日期部分，存储长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 40, 0x6801, 2);                 //写入测试用的第7条报警的报警部分，存储长度2字节

        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 42, 0x07E70C10, 4);             //写入测试用的第8条报警的日期部分，存储长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 46, 0x6C01, 2);                 //写入测试用的第8条报警的报警部分，存储长度2字节

        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 48, 0x07E70C10, 4);             //写入测试用的第9条报警的日期部分，存储长度4字节
        AT24.Write_Multi_Bytes(pubFIRSTFAULT_ADDR + 52, 0x6D01, 2);                 //写入测试用的第9条报警的报警部分，存储长度2字节
    }
    AT24.Write_Byte(pubAT24MAX_ADDR, 0x55);                                         //写入初始化数据，55，表示已经初始化过了
}
/* Private function prototypes------------------------------------------------*/
    /*
        * @name   Init
        * @brief  AT24初始化函数
        * @param  None
        * @retval None
    */
static void Init(void)
{
    uint8_t ucTmp1 = 2, ucTmp2 = 0, ucTmp3 = 0, data_init_data = 0;
    data_init_data = AT24.Read_Byte(pubAT24MAX_ADDR);
    if(data_init_data == 0x55)                          //如果已经被初始化
    {
        //0-打印日志功能设置，pubLOGFUN_ADDR
        TMPry.ubLogFun = (ubool_t)AT24.Read_Multi_Bytes(pubLOGFUN_ADDR, 4);
        if(TMPry.ubLogFun != FALSE && TMPry.ubLogFun != TRUE)                   //冷却检测功能设置设定范围0或1
        {
            TMPry.ubLogFun = (ubool_t)pubLOGFUN_DEFVALUE;
        }
        AT24.Write_Multi_Bytes(pubPRESSZERO_ADDR, (uint32_t)pubPRESSZERO_DEFVALUE, 4);
        //1-读取相对压力零点数据
        ucTmp1 = AT24.Read_Byte(pubPRESSZERO_ADDR);                 //读取压力零点数据的第一字节，即符号位，默认1
        ucTmp2 = AT24.Read_Byte(pubPRESSZERO_ADDR + 1);             //读取相对压力零点数据的第二字节，即整数部分，默认0
        ucTmp3 = AT24.Read_Byte(pubPRESSZERO_ADDR + 2);             //读取相对压力零点数据的第三字节，即两位小数部分，默认1
        if(ucTmp1 == 0)
            TPSensor.fPress2SensorZero = (float)(((uint16_t)ucTmp2 << 8 | ucTmp3) / 100.0f + 0.000001);
        else if(ucTmp1 == 1)
            TPSensor.fPress2SensorZero = 0.0f - (float)(((uint16_t)ucTmp2 << 8 | ucTmp3) / 100.0f + 0.000001);
        if(TPSensor.fPress2SensorZero < -1 || TPSensor.fPress2SensorZero>1)     //相对压力零点设定范围-1<=  <=1
            TPSensor.fPress2SensorZero = -0.01f;                                //默认压力零点-0.01
        //2-读取预加压超时时间设定参数
        CylPreChg.usTimeOut = (uint16_t)AT24.Read_Multi_Bytes(pubPRECHARGETIMEOUT_ADDR, 4);
        if(CylPreChg.usTimeOut < 60 || CylPreChg.usTimeOut>300)                 //预加压超时时间设定范围60<=  <=300
            CylPreChg.usTimeOut = pubPRECHARGETIMEOUT_DEFVALUE;
        //3-读取泄压超时时间设定参数
        CylDrain.usTimeOut = (uint16_t)AT24.Read_Multi_Bytes(pubDISCHARGETIMEOUT_ADDR, 4);
        if(CylDrain.usTimeOut < 100 || CylDrain.usTimeOut>500)                           //泄压超时时间设定范围100<=  <=500
            CylDrain.usTimeOut = pubDISCHARGETIMEOUT_DEFVALUE;
        //4-读取最高温度限制 pubTEMPMAXLIMIT_ADDR
        Magnetron.usTempMaxLimitPara = (uint16_t)AT24.Read_Multi_Bytes(pubTEMPMAXLIMIT_ADDR, 4);
        if(Magnetron.usTempMaxLimitPara > 305)               //最高温度限制设定范围 0<=  <=305
            Magnetron.usTempMaxLimitPara = pubTEMPMAXLIMIT_DEFVALUE;
        //5-读取默认开罐温度 pubDEFAULTTEMPOFRESET_ADDR
        TMPry.fDefTempOfResetPara = (float)AT24.Read_Multi_Bytes(pubDEFAULTTEMPOFRESET_ADDR, 4);
        if((uint16_t)TMPry.fDefTempOfResetPara < 60 || (uint16_t)TMPry.fDefTempOfResetPara>90)  //默认开罐温度设定范围60<=  <=90
            TMPry.fDefTempOfResetPara = (float)pubDEFAULTTEMPOFRESET_DEFVALUE;
        //6-读取磁控管工作时间 pubTOTALTIMEOFMAG_ADDR        
        Magnetron.ulMagWorkTotalTime = (uint32_t)AT24.Read_Multi_Bytes(pubTOTALTIMEOFMAG_ADDR, 4);
        //7-读取加热时间限制 pubHEATTIMELIMIT_ADDR
        Magnetron.usHeatTimeLimitPara = (uint16_t)AT24.Read_Multi_Bytes(pubHEATTIMELIMIT_ADDR, 4);
        if(Magnetron.usHeatTimeLimitPara < 120 || Magnetron.usHeatTimeLimitPara>500)               //加热时间限制设定范围120<=  <=500
            Magnetron.usHeatTimeLimitPara = pubHEATTIMELIMIT_DEFVALUE;
        //8-读取泄压流程延时时间 pubDRAINPRSDELAY_ADDR
        CylDrain.usTimeDelay = (uint16_t)AT24.Read_Multi_Bytes(pubDISCHARGEPRSDELAY_ADDR, 4);
        if(CylDrain.usTimeDelay < 30 || CylDrain.usTimeDelay>80)               //最高温度限制设定范围30<=  <=80(上位机设定范围30~80)
            CylDrain.usTimeDelay = pubDISCHARGEPRSDELAY_DEFVALUE;
        //9-读取冷却流量上限设定，pubCOOLINGHL_ADDR
        FlowSensor.ucCoolingHL = (uint8_t)AT24.Read_Multi_Bytes(pubCOOLINGHL_ADDR, 4);
        if(FlowSensor.ucCoolingHL < 7 || FlowSensor.ucCoolingHL>20)               //冷却流量上限设定范围7<=  <=20
            FlowSensor.ucCoolingHL = pubCOOLINGHL_DEFVALUE;
        //10-读取冷却流量下限设定，pubCOOLINGLL_ADDR
        FlowSensor.ucCoolingLL = (uint8_t)AT24.Read_Multi_Bytes(pubCOOLINGLL_ADDR, 4);
        if(FlowSensor.ucCoolingLL < 2 || FlowSensor.ucCoolingLL>5)               //冷却流量上限设定范围2<=  <=5
            FlowSensor.ucCoolingLL = pubCOOLINGLL_DEFVALUE;
        //11-读取预加压流程清洗时间设定，pubPRECHARGEPRSTIMECLEAR_ADDR
        CylPreChg.ucTimeClear = (uint8_t)AT24.Read_Multi_Bytes(pubPRECHARGEPRSTIMECLEAR_ADDR, 4);
        if(CylPreChg.ucTimeClear > 5)               //预加压流程清洗时间设定范围0<=  <=5
            CylPreChg.ucTimeClear = pubPRECHARGEPRSTIMECLEAR_DEFVALUE;
        //12-读取升温检测功能设置，pubHEATUPCHKFUN_ADDR
        Magnetron.ubHeatTempChkFun = (ubool_t)AT24.Read_Multi_Bytes(pubHEATUPCHKFUN_ADDR, 4);
        if(Magnetron.ubHeatTempChkFun != FALSE && Magnetron.ubHeatTempChkFun != TRUE)  //升温检测功能设置设定范围0或1
            Magnetron.ubHeatTempChkFun = (ubool_t)pubHEATUPCHKFUN_DEFVALUE;
        //13-读取升温检测参数设定，pubHEATUPCHKPARA_ADDR
        Magnetron.ucHeatUpRate = (uint8_t)AT24.Read_Multi_Bytes(pubHEATUPCHKPARA_ADDR, 4);
        if(Magnetron.ucHeatUpRate == 0 || Magnetron.ucHeatUpRate >= 100)               //升温检测参数设定范围 0 <  <100
            Magnetron.ucHeatUpRate = pubHEATUPCHKPARA_DEFVALUE;
        //14-读取压力检测功能设置，pubPRESSCHKFUN_ADDR
        Magnetron.ubPressChkFun = (ubool_t)AT24.Read_Multi_Bytes(pubPRESSCHKFUN_ADDR, 4);
        if(Magnetron.ubPressChkFun != FALSE && Magnetron.ubPressChkFun != TRUE)               //压力检测功能设置设定范围0或1
            Magnetron.ubPressChkFun = (ubool_t)pubPRESSCHKFUN_DEFVALUE;
        //15-读取压力检测升温阶段参数设定，pubPRESSCHKHEATUPPARA_ADDR
        Magnetron.ucPressChkHeatUpPara = (uint8_t)AT24.Read_Multi_Bytes(pubPRESSCHKHEATUPPARA_ADDR, 4);
        if(Magnetron.ucPressChkHeatUpPara == 0 || Magnetron.ucPressChkHeatUpPara >= 100)               //压力检测升温阶段参数设定范围 0 <  <100
            Magnetron.ucPressChkHeatUpPara = pubPRESSCHKHEATUPPARA_DEFVALUE;
        //16-读取压力检测保温阶段参数设定，pubPRESSCHKHEATKEEPPARA_ADDR
        Magnetron.ucPressChkHeatKeepPara = (uint8_t)AT24.Read_Multi_Bytes(pubPRESSCHKHEATKEEPPARA_ADDR, 4);
        if(Magnetron.ucPressChkHeatKeepPara == 0 || Magnetron.ucPressChkHeatKeepPara >= 100)               //压力检测升温阶段参数设定范围 0 <  <100
            Magnetron.ucPressChkHeatKeepPara = pubPRESSCHKHEATKEEPPARA_DEFVALUE;
        //17-读取冷却检测功能设置，pubCOOLDOWNCHKFUN_ADDR
        Magnetron.ubCoolTempChkFun = (ubool_t)AT24.Read_Multi_Bytes(pubCOOLDOWNCHKFUN_ADDR, 4);
        if(Magnetron.ubCoolTempChkFun != FALSE && Magnetron.ubCoolTempChkFun != TRUE)               //冷却检测功能设置设定范围0或1
            Magnetron.ubCoolTempChkFun = (ubool_t)pubCOOLDOWNCHKFUN_DEFVALUE;
        //18-读取冷却检测参数设定，pubCOOLDOWNCHKPARA_ADDR
        Magnetron.ucCoolDownRate = (uint8_t)AT24.Read_Multi_Bytes(pubCOOLDOWNCHKPARA_ADDR, 4);
        if(Magnetron.ucCoolDownRate == 0 || Magnetron.ucCoolDownRate >= 100)               //冷却检测参数设定范围 0 <  <100
            Magnetron.ucCoolDownRate = pubCOOLDOWNCHKPARA_DEFVALUE;
        //19-读取压力传感器零点参数设定，pubPRESSSENSORZEROPARA_ADDR
        TPSensor.fPressSensorZeroPara = (float)(((uint8_t)AT24.Read_Multi_Bytes(pubPRESSSENSORZEROPARA_ADDR, 4)) * 0.01f);
        if(TPSensor.fPressSensorZeroPara <= 0.0f || TPSensor.fPressSensorZeroPara >= 1.0f)               //冷却检测参数设定范围 0 <  <1
            TPSensor.fPressSensorZeroPara = (float)(pubPRESSSENSORZEROPARA_DEFVALUE * 0.01f);
        //21-读取仪器黑匣子记录严重故障的条数
        TMPry.ulTotalNumOfFaultPara = AT24.Read_Multi_Bytes(pubTOTALNUMOFFAULT_ADDR, 4);
    }
    else                                                            //第一次初始化
    {
        AT24.AT24_Reset(data_init_data);                            //AT24C256复位
    }
}

/*
    * @name   Write_Byte
    * @brief  AT24向固定地址写入一个字节数据
    * @param  ausAddr->某个固定地址，ucData->要写入的一个字节的数据
    * @retval None
*/
static void Write_Byte(uint16_t usAddr, uint8_t ucData)
{
    I2C_At.Start();                                 //启动
    I2C_At.Write_Byte(at24ADDR & at24WRITE_CMD);    //写入设备地址
    I2C_At.Write_Byte((uint8_t)(usAddr >> 8));        //写入高位地址MSB
    I2C_At.Write_Byte(usAddr % 256);                  //写入低位地址LSB
    I2C_At.Write_Byte(ucData);                      //向MSBLSB地址写入一个字节数据
    I2C_At.Stop();                                  //停止
    HAL_Delay(10);                                  //延时10ms，让数据写入完成
}
/*
    * @name   Read_Byte
    * @brief  AT24从固定地址读取一个字节数据
    * @param  usAddr->某个固定地址，返回值->读取到的一个字节的数据
    * @retval None
*/
static uint8_t Read_Byte(uint16_t usAddr)
{
    uint8_t result;
    I2C_At.Start();                                 //启动
    I2C_At.Write_Byte(at24ADDR & at24WRITE_CMD);    //写入设备地址
    I2C_At.Write_Byte((uint8_t)(usAddr >> 8));        //写入高位地址MSB
    I2C_At.Write_Byte(usAddr % 256);                  //写入低位地址LSB
    I2C_At.Start();                                 //换向再次启动
    I2C_At.Write_Byte(at24ADDR | at24READ_CMD);     //进去读取模式
    result = I2C_At.Read_Byte(NACK);                  //读取并保存数据    
    I2C_At.Stop();                                  //停止
    return result;
}
/*
    * @name   Write_Multi_Bytes
    * @brief  从特定地址写入一定长度数据，形参1起始地址，形参2要写入的数据，形参3数据长度
    * @param  usAddr->某个固定地址，uiData->要写入的数据   ucLen->要写入的数据长度
    * @retval 返回值->读取到的数据
*/
static void Write_Multi_Bytes(uint16_t usAddr, uint32_t ulData, uint8_t ucLen)
{
    uint8_t ucI;
    for(ucI = 0; ucI < ucLen; ucI++)
    {
        AT24.Write_Byte(usAddr + ucI, (ulData >> (8 * (ucLen - ucI - 1))) & 0xFF);
    }
}
/*
    * @name   Read_Multi_Bytes
    * @brief  从特定地址读取一定长度数据，形参1起始地址，形参2数据长度
    * @param  usAddr->某个固定地址，ucLen->要读取的数据长度
    * @retval 返回值->读取到的数据
*/
static uint32_t Read_Multi_Bytes(uint16_t usAddr, uint8_t ucLen)
{
    uint8_t ucI;
    uint32_t ulData = 0;
    for(ucI = 0; ucI < ucLen; ucI++)
    {
        ulData <<= 8;
        ulData += AT24.Read_Byte(usAddr + ucI);
    }
    return ulData;
}
/*
    * @name   PWrite_Multi_Bytes
    * @brief  向特定地址写入特定地址的数据，形参1起始地址，形参2数据的起始地址，形参3数据长度
    * @param  usAddr->目标特定地址，pucAddr->要写入的数据首地址，usLen->数据长度(多少个字节)
    * @retval None
*/
static void PWrite_Multi_Bytes(uint16_t usAddr, uint8_t* pucAddr, uint16_t usLen)
{
    while(usLen--)
    {
        AT24.Write_Byte(usAddr, *pucAddr);
        usAddr++;
        pucAddr++;
    }
}
/*
    * @name   PRead_Multi_Bytes
    * @brief  从特定地址读取一定长度数据并存入特定地址中，形参1起始地址，形参2存放数据的起始地址，形参3数据长度
    * @param  usAddr->要读取数据的特定地址，pucAddr->要写入的数据首地址，usLen->数据长度(多少个字节)
    * @retval None
*/
static void PRead_Multi_Bytes(uint16_t usAddr, uint8_t* pucAddr, uint16_t usLen)
{
    while(usLen)
    {
        *pucAddr++ = AT24.Read_Byte(usAddr++);
        usLen--;
    }
}

/********************************************************
  End Of File
********************************************************/
