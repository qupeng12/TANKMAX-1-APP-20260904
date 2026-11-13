/* Header */
/**
  ******************************************************************************
  * @file           : tpsensor.c
  * @brief          : tpsensor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           ：温压测量

  ******************************************************************************
  **/
  /* Header */

  /* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static void Init(void);                     //初始化
static void Measure(void);                  //测量温度
static float GetTempMag(uint16_t);          //获取磁控管温度
static ubool_t PressSensorZero(void);       //压力传感器调零功能
/* Public variables-----------------------------------------------------------*/

//磁控管温度传感器电压数值//下标为温度值，数组内容为对应温度的ADC值
//例如温度传感器NTC10K，25度时为10K，相应电压为5/(10000+430)*430=0.205V，STM32检测到的值为0.205/3.3*4096=254，对应下标65-40=25℃
const uint16_t usTom[181] = {
                        7   ,8   ,9   ,10  ,11  ,12  ,13  ,14  ,15  ,16  ,
                        17  ,18  ,19  ,20  ,21  ,23  ,24  ,25  ,27  ,28  ,
                        30  ,32  ,34  ,35  ,37  ,40  ,41  ,44  ,46  ,48  ,
                        51  ,53  ,56  ,59  ,62  ,65  ,68  ,71  ,75  ,79  ,
                        83  ,87  ,91  ,95  ,100 ,105 ,110 ,115 ,120 ,126 ,//50-1
                        133 ,138 ,144 ,151 ,158 ,166 ,173 ,180 ,188 ,197 ,
                        207 ,215 ,224 ,234 ,244 ,256 ,266 ,276 ,288 ,300 ,
                        314 ,326 ,338 ,352 ,367 ,383 ,397 ,412 ,428 ,445 ,
                        464 ,480 ,497 ,515 ,535 ,557 ,575 ,595 ,616 ,639 ,
                        664 ,685 ,707 ,731 ,757 ,784 ,808 ,833 ,860 ,889 ,//100-1
                        920 ,946 ,974 ,1004,1036,1069,1098,1129,1162,1196,
                        1232,1264,1297,1332,1369,1408,1442,1478,1515,1554,
                        1596,1631,1669,1708,1749,1792,1829,1868,1908,1950,
                        1994,2033,2073,2114,2157,2203,2242,2283,2326,2370,
                        2416,2456,2496,2539,2582,2627,2668,2710,2753,2798,//150-1
                        2844,2885,2928,2972,3017,3063,3104,3146,3190,3235,
                        3280,3321,3362,3404,3448,3492,3531,3570,3611,3652,
                        3694,3731,3769,3808,3847,3887,3922,3958,3994,4031,
                        4069
};

TPSensor_t  TPSensor =
{
    { 0x00 },             //uint16_t usRec_Buff[tpsADC_NCH*tpsADC_NM];          //接收DMA数据的缓冲区
    0.0f,               //float fTempLiq;                                     //载荷液温度
    0.0f,               //float fTempVolLiq;                                  //测量到的载荷液温度电压
    0.0f,               //float fTempMcu;                                     //MCU温度
    0.0f,               //float fTempVolMcu;                                  //测量到的MCU温度电压
    0.0f,               //float fPress;                                       //实测压力值
    0.0f,               //float fPressVol;                                    //测量到的压力电压
    0.0f,               //float fTempMag;                                     //Magnetron温度
    0.0f,               //float fTempVolMag;                                  //测量到的Magnetron温度电压
    tpsDZVOPS,          //float fPressSensorMin;                              //压力传感器绝对压力最小值数值
    0.05f,              //float fPressSensorZeroPara;                         //压力传感器零点参数
    -0.01f,             //float fPress2SensorZero;                            //压力传感器相对压力零点(初始值-0.01)
    FALSE,              //ubool_t ubPSSuper;                                  //压力传感器超级权限(用于跳过所有压力条件检测)初始值FALSE
    0.0f,               //float fLastTempLiq;                                 //载荷液温度上个周期数值
    0.0f,               //float fTempLiq2;                                    //载荷液温度滤波后的数值
    0.0f,               //float fLastPress;                                   //罐内压力上个周期数值（绝对）
    0.0f,               //float fPress2;                                      //罐内相对压力值
    0.0f,               //float fPress3;                                      //罐内相对压力值 用于显示
    0,                  //uint8_t ucTemp_H;                                   //温度*100后的高字节数据
    0,                  //uint8_t ucTemp_L;                                   //温度*100后的低字节数据
    0,                  //uint8_t ucPress_H;                                  //压力*100后的高字节数据
    0,                  //uint8_t ucPress_L;                                  //压力*100后的低字节数据
    0,                  //uint8_t ucTempMag_H;                                //磁控管温度*100后的高字节数据
    0,                  //uint8_t ucTempMag_L;                                //磁控管温度*100后的低字节数据
    0,                  //uint8_t ucNumTempSensorErr;                         //温度传感器故障达到次数
    0,                  //uint8_t ucNumPressSensorErr;                        //压力传感器故障达到次数
    0,                  //uint8_t ucNumTempMagErr;                            //磁控管温度故障达到次数
    0,                  //uint8_t ucNumTempMcuErr;                            //MCU温度故障达到次数
    20,                 //uint16_t usPressMaxLimitPara;                        //最大压力极限 default 20MPa
    0,                  //uint16_t usTempStartDectect;                        //极限压力预警起点检测温度 default 0
    0,                  //uint16_t usTempStartCalculate;                      //极限压力预警开始计算温度 default 0
    0.0f,               //float fPressLimCalculate;                           //极限压力预警计算值
    0,                  //uint8_t ucPressLimCal_H;                            //极限压力预警值*100后高字节数据
    0,                  //uint8_t ucPressLimCal_L;                            //极限压力预警值*100后低字节数据
    FALSE,              //ubool_t ubPressSensorZeroTreat;                     //压力传感器调零指令 需要处理
    FALSE,              //ubool_t ubPressMaxLimitErrTreat;                    //最高压力超限故障  需要处理
    FALSE,              //ubool_t ubTempSensorErr;                            //Temperature Sensor Err 温度传感器错误
    FALSE,              //ubool_t ubPressSensorErr;                           //Pressure Sensor Err 压力传感器错误
    FALSE,              //ubool_t ubTempMagErr;                               //Temperature Magnetron Err 磁控管温度传感器错误
    FALSE,              //ubool_t ubTempMcuErr;                               //Temperature Mcu       Err MCU温度错误
    FALSE,              //ubool_t ubPressSensorZeroErr;                       //Presure Sensor Zero Err  压力传感器相对零点异常
    FALSE,              //ubool_t ubPressSensorZeroParaTreat;                 //压力传感器零点参数设定 需要处理
    Init,               //void (*Init)(void);                                 //初始化
    Measure,            //void (*Measure)(void);                              //测量温压
    GetTempMag,         //float (*GetTempMag)(uint16_t);                      //获取磁控管温度
    PressSensorZero     //ubool_t (*PressSensorZero)(void);                   //压力传感器调零
};

/* Private function prototypes------------------------------------------------*/
/*
    * @name   Init
    * @brief  初始化
    * @param  None
    * @retval None
*/
static void Init(void)
{

    //启动AD转换，DMA模式
    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)&TPSensor.usRec_Buff, (uint32_t)tpsADC_NCH * tpsADC_NM);
}

/*
    * @name   Measure
    * @brief  测量温度
    * @param  None
    * @retval None
*/
static void Measure(void)
{
    uint8_t ucI, ucJ;
    uint32_t ulSum, ulTmp;
    //先停止DMA
    HAL_ADC_Stop_DMA(&hadc1);
    //把每个通道里面测量到的tpsADC_NCH个数值都加起来求平均值
    for(ucI = 0;ucI < tpsADC_NCH;ucI++)
    {
        ulSum = 0;
        ulTmp = 0;
        for(ucJ = 0;ucJ < tpsADC_NM;ucJ++)
        {
            ulSum += TPSensor.usRec_Buff[ucI + ucJ * tpsADC_NCH];
        }
        ulTmp = ulSum / tpsADC_NM;      //取平均值

        switch(ucI)
        {
        case 0://罐内温度传感器 PC3
            TPSensor.fTempVolLiq = (float)(ulTmp * (tpsV103 / tpsADCBIT));                         //测量到的电压
            //0℃时4mA对应TPSensor.fTempLiq=0；500℃时20mA对应TPSensor.fTempLiq=500；
            TPSensor.fTempLiq = (float)(((TPSensor.fTempVolLiq + tpsVTC) - tpsRTM * tpsCMIN) * tpsTMAX / (tpsRTM * tpsCMAX - tpsRTM * tpsCMIN) + tpsTC); //通过数字量*分辨率3.3/4096即可以计算测量到的电压，进而计算温度
            TPSensor.fTempLiq2 = (1.0f - tpsTALPHA) * TPSensor.fTempLiq + tpsTALPHA * TPSensor.fLastTempLiq;
            if(TPSensor.fTempLiq2 < 0.0f)
                TPSensor.fTempLiq2 = 0.0f;
            TPSensor.fLastTempLiq = TPSensor.fTempLiq2;
            break;

        case 1://罐内压力传感器 PC1
            TPSensor.fPressVol = (float)(ulTmp * (tpsV103 / tpsADCBIT));                           //测量到的电压
            //0MPa时4mA对应TPSensor.fPress=0；20MPa时20mA对应TPSensor.fPress=20；
            TPSensor.fPress = (float)(((TPSensor.fPressVol + tpsVPC) - tpsRTM * tpsCMIN) * tpsPMAX / (tpsRTM * tpsCMAX - tpsRTM * tpsCMIN) + tpsPC);    //通过数字量*分辨率3.3/4096即可以计算测量到的电压，进而计算压力
            //相对压力=实测绝对压力-相对压力零点（绝对压力最小值+压力传感器零点参数即TPSensor.fPressSensorMin+TPSensor.fPressSensorZeroPara)
            TPSensor.fPress2 = (float)(TPSensor.fPress - TPSensor.fPress2SensorZero);
            if(TPSensor.fPress2 < 0.0f)
                TPSensor.fPress2 = 0.0f;
            //相对压力 显示
            TPSensor.fPress3 = TPSensor.fPress2;
            //对显示相对压力的负值进行处理
            if(TPSensor.fPress3 < 0.0f)
                TPSensor.fPress3 = 0.0f;
            break;

        case 2://MCU温度
            TPSensor.fTempVolMcu = (float)(ulTmp * (tpsV103 / tpsADCBIT));                       //测量到的MCU温度电压
            TPSensor.fTempMcu = (float)((tpsV25 - TPSensor.fTempVolMcu) / (tpsAVG_SLOPE * 0.001f) + 25.0f);//通过数字量*分辨率3.3/4096即可以计算测量到的电压，进而计算温度;
            //TPSensor.fTempMcu=(float)((V25-(sum*3.3/4096))/(tpsAVG_SLOPE/1000)+25);
            break;

        case 3://MAG磁控管温度  PC2
            TPSensor.fTempVolMag = (float)(ulTmp * (tpsV103 / tpsADCBIT));                     //测量到的电压
            TPSensor.fTempMag = GetTempMag((uint16_t)ulTmp); //通过数字量*分辨率3.3/4096即可以计算测量到的电压，进而计算温
            if(TPSensor.fTempMag < 0.0f)
                TPSensor.fTempMag = 0.0f;
            break;
        }
    }
    //重新启动AD转换，DMA模式
    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)&TPSensor.usRec_Buff, (uint32_t)tpsADC_NCH * tpsADC_NM);

    //提取数据,对当前数据进行*100后取整处理
    TPSensor.ucTemp_H = (uint8_t)((uint16_t)(TPSensor.fTempLiq2 * 100) >> 8);             //通过右移8位只取高8位数据
    TPSensor.ucTemp_L = (uint8_t)((uint16_t)(TPSensor.fTempLiq2 * 100) & 0x00FF);        //通过与0x00ff清空高八位数据，然后强制类型转换获取低8位数据

    TPSensor.ucPress_H = (uint8_t)((uint16_t)(TPSensor.fPress3 * 100) >> 8);               //相对压力  用于显示
    TPSensor.ucPress_L = (uint8_t)((uint16_t)(TPSensor.fPress3 * 100) & 0x00FF);           //相对压力  用于显示

    TPSensor.ucTempMag_H = (uint8_t)((uint16_t)(TPSensor.fTempMag * 100) >> 8);
    TPSensor.ucTempMag_L = (uint8_t)((uint16_t)(TPSensor.fTempMag * 100) & 0x00FF);
    //对测量到的数据进行判断
    /************************************************1-温度传感器异常(超范围)************************************************/
    if(TPSensor.fTempLiq > tpsT_TS_MAX || TPSensor.fTempLiq < tpsT_TS_MIN)                           //不在测量范围 
    {
        Log_printf(TMPry.ubLogFun, "温度传感器驱动侧异常:%d\r\n", TPSensor.ucNumTempSensorErr);
        TPSensor.ucNumTempSensorErr++;
        if(TPSensor.ucNumTempSensorErr > tpsNUM)                                                         //连续异常超过tpsNUM次
        {
            Log_printf(TMPry.ubLogFun, "温度传感器异常00\r\n");
            TPSensor.ubTempSensorErr = TRUE;
            TPSensor.ucNumTempSensorErr = 0;
        }
    }
    else
    {
        TPSensor.ubTempSensorErr = FALSE;
        TPSensor.ucNumTempSensorErr = 0;
    }
    /************************************************2-压力传感器异常(超范围)************************************************/
    if(TPSensor.fPress > tpsP_PS_MAX || TPSensor.fPress < tpsP_PS_MIN)                                //不在测量范围  
    {
        Log_printf(TMPry.ubLogFun, "驱动压力测量值不在范围次数:%d \r\n", TPSensor.ucNumPressSensorErr);
        TPSensor.ucNumPressSensorErr++;
        if(TPSensor.ucNumPressSensorErr > tpsNUM)                                                         //连续异常超过tpsNUM次
        {
            TPSensor.ubPressSensorErr = TRUE;
            TPSensor.ucNumPressSensorErr = 0;
        }
    }
    else
    {
        TPSensor.ubPressSensorErr = FALSE;
        TPSensor.ucNumPressSensorErr = 0;
    }
    /************************************************3-磁控管温度异常************************************************/
    if(TPSensor.fTempMag > tpsT_MAG_MAX || TPSensor.fTempMag < tpsT_MAG_MIN)                           //磁控管温度异常
    {
        TPSensor.ucNumTempMagErr++;
        if(TPSensor.ucNumTempMagErr > tpsNUM)                                                         //连续异常超过tpsNUM次
        {
            TPSensor.ubTempMagErr = TRUE;
            TPSensor.ucNumTempMagErr = 0;
        }
    }
    else
    {
        TPSensor.ubTempMagErr = FALSE;
        TPSensor.ucNumTempMagErr = 0;
    }
    /************************************************4-MCU温度异常************************************************/
    if(TPSensor.fTempMcu > tpsT_MCU_MAX || TPSensor.fTempMcu < tpsT_MCU_MIN)                           //MCU温度异常
    {
        TPSensor.ucNumTempMcuErr++;
        if(TPSensor.ucNumTempMcuErr > tpsNUM)                                                         //连续异常超过tpsNUM次
        {
            TPSensor.ubTempMcuErr = TRUE;
            TPSensor.ucNumTempMcuErr = 0;
        }
    }
    else
    {
        TPSensor.ubTempMcuErr = FALSE;
        TPSensor.ucNumTempMcuErr = 0;
    }
    /************************************************5压力传感器相对零点异常************************************************/
    if(TPSensor.fPress2SensorZero > tpsPZ_PS_MAX || TPSensor.fPress2SensorZero < tpsPZ_PS_MIN)
    {
        TPSensor.ubPressSensorZeroErr = TRUE;
    }
    else
    {
        TPSensor.ubPressSensorZeroErr = FALSE;
    }
}
/*
    * @name   GetTempMag
    * @brief  获取磁控管温度
    * @param  data->ADC测量的电压数据
    * @retval ->返回计算获取的温度
*/
static float GetTempMag(uint16_t usData)
{
    uint8_t ucI, ucPos = 0;
    //对温度进行限幅
    if(usData < usTom[0])
        ucPos = 0;
    if(usData > usTom[180])
        ucPos = 180;
    //分段顺序查找 
    if(usData < usTom[90])    //0~89℃
    {
        for(ucI = 0;ucI < 90;ucI++)
        {
            if((usData >= usTom[ucI]) && (usData <= usTom[ucI + 1]))
            {   //找到离usData最近的温度点，比如570在557和575之间，则选575处的下标
                if(usData - usTom[ucI] <= usTom[ucI + 1] - usData)
                    ucPos = ucI;
                else
                    ucPos = ucI + 1;
                break;
            }
        }
    }
    else if(usData >= usTom[90])  //90~180℃
    {
        for(ucI = 90;ucI < 180;ucI++)
        {
            if((usData >= usTom[ucI]) && (usData <= usTom[ucI + 1]))
            {
                if(usData - usTom[ucI] <= usTom[ucI + 1] - usData)
                    ucPos = ucI;
                else
                    ucPos = ucI + 1;
                break;
            }
        }
    }
    return ((float)ucPos - 40.0f);
}

/*
    * @name   PressSensorZero
    * @brief  压力传感器调零功能
    * @param  None
    * @retval TRUE->调零成功；FALSE->调零失败
*/
static ubool_t PressSensorZero(void)
{
    //延时检查开始
    Timer6.usPSZero_Timer = 0;
    //把当前采集到的压力值赋值给压力传感器最小值
    TPSensor.fPressSensorMin = TPSensor.fPress;
    Log_printf(TMPry.ubLogFun, "PressSensorZero ing....1\r\n");
    do
    {
        //如果采集值小于压力传感器最小值，把采集到的小值赋值给压力传感器最小值
        if(TPSensor.fPress < TPSensor.fPressSensorMin)
        {
            TPSensor.fPressSensorMin = TPSensor.fPress;
            Log_printf(TMPry.ubLogFun, "New Temp-Value：%3.2f\r\n", TPSensor.fPressSensorMin);
        }
        osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU

    } while(Timer6.usPSZero_Timer < 12 * TIMER_1s);   //!ubTmp
    //找到绝对压力最小值后，计算相对压力零点 =绝对压力最小值+压力传感器零点参数
    TPSensor.fPress2SensorZero = TPSensor.fPressSensorMin + TPSensor.fPressSensorZeroPara;
    return TRUE;
}
/********************************************************
  End Of File
********************************************************/
