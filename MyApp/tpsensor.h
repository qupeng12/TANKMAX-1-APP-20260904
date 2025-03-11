/* Header */
/**
  ******************************************************************************
  * @file           : tpsensor.h
  * @brief          : tpsensor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           ：温压测量
  *STM32F1 ADC 属于逐次逼近型-结构简单、低功耗但转换速度比较慢，特点是分辨率和采样速度相互矛盾，分辨率越高，采样速度越低（非并联比较型-转换速度快但成本高、功耗高、分辨率低）
  *分辨率：12位，即2^12=4096;ADC时钟频率14MHz(max);采样时间越长，转换结果相对越准确，但是转换速度就越慢；转换时间与ADC时钟频率、分辨率和采样时间相关；
  *供电电压：Vssa:0v,Vdda:2.4v~3.6v(全速运行),TANK MAX实际接3.3V
  *参考电压：Vreff-:0v,Vreff+一般为3.3v,TANK MAX实际接3.3V
  *输入电压：Vreff-<=Vin<=Vreff+
  *ADC总共需要四个通道：Rank1-Channel-13-55.5Cycle-温度；Rank2-Channel-11-55.5Cycle-压力;Rank3-Channel Temperature Sensor(Channel 16)-55.5Cycle-MCU温度;Rank4-Channel-12--55.5Cycle-NTC磁控管温度
  *ADC1_IN11/PC1:压力
  *ADC1_IN12/PC2:NTC磁控管温度
  *ADC1_IN13/PC3:温度
  *ADC1:Channel 16(Channel Temperature Sensor):MCU温度
  *A/D转换使用规则组(最多可以转换16个)；（注释：注入组最多可以转换4个，可以打断规则组的转换）
  *转换时钟：APB2总线上的时钟PCLK2,ADC Prescaler设置为6，12MHz(最大是14MHz)
  *ADC转换时间：Tconv=采样时间+12.5个周期(12MHz固定值)
  *ADC时钟频率已经设置为12MHz,如果采样时间设置为55.5个ADC时钟周期，那么采样时间Tconv=55.5+12.5=68Cycles=68/12000000s=5.67us
  *如果每次测量设置采集100次，需要的时间T采100次=100*5.67us=567us=0.567ms
  *规则通道转换结束的事件标志EOC，规则组每个通道转换结束后，除了可以产生中断外，还可以产生DMA请求（根据是否启动DMA来确定），可以利用DMA及时把转换好的数据传输到指定内存内，防止数据被覆盖
  *CubeMX设置：
  *1、ADC1配置，勾选IN11,IN12,IN13,Temperature Sensor Channel
  *2、ADC1参数，ADCs_Common_Setting-Mode:Independent mode
  *3、ADC1参数，ADC_Setting-Data Alignment:Right alignment(因为ADC12位的而独立模式时只用规则组数据寄存器32位里面的低16位，所以涉及到数据对齐，一般选右对齐)
  *4、ADC1参数，ADC_Setting-Scan Conversion Mode:Enabled（多通道，启用扫描模式）
  *5、ADC1参数，ADC_Setting-Continuous Coversion Mode:Enabled（只有规则组才能触发连续转换模式-自动触发下一次转换）
  *6、ADC1参数，ADC_Setting-Discontinuous Conversion Mode:Disable（单次转换-只转换一次，这里不选择）
  *7、ADC1参数，ADC_Regular_ConversionMode-Enable Regular Conversions:Enabled
  *8、ADC1参数，ADC_Regular_ConversionMode-Number of Conversion:4
  *9、ADC1参数，ADC_Regular_ConversionMode-External Trigger Conversion Source:Regular Conversion launched by software
  *10、ADC1参数，ADC_Regular_ConversionMode-Rank 1-Channel 13-55.5Cycles
  *11、ADC1参数，ADC_Regular_ConversionMode-Rank 2-Channel 11-55.5Cycles
  *12、ADC1参数，ADC_Regular_ConversionMode-Rank 3-Channel Temperature Sensor-55.5Cycles
  *13、ADC1参数，ADC_Regular_ConversionMode-Rank 4-Channel 12-55.5Cycles
  *14、ADC1参数，ADC_Injected_ConversionMode-Enabled Injected Conversions:Disable
  *15、ADC1参数，WatchDog-Enable Analog WatchDog Mode:no selected
  *16、DMA设置，ADC1-DMA1 Channel 1-Peripheral To Memory-Medium
  *17、DMA设置，Mode:Circular-Increment Address:Memory-Data width:Half Word
  *18、NVIC设置，DMA1 channel1 global interrupt:Enabled selected;Preemption Priority:5 ;Sub Priority:0
  ******************************************************************************
  **/
/* Header */
#ifndef __TPSENSOR_H__
#define __TPSENSOR_H__

#include "myapp.h"

//宏定义
#define tpsNUM             ((uint8_t)3)                      //用于统计达成次数
#define tpsT_MCU_MAX       (80.0f)                           //MCU最高工作温度 80.0f
#define tpsT_MCU_MIN       (-30.0f)                          //MCU最低工作温度 -30.0f
#define tpsT_MAG_MAX       (70.0f)                           //MAG最高工作温度 70
#define tpsT_MAG_MIN       (0.0f)                            //MAG最低工作温度 0.0
#define tpsP_PS_MAX        (40.0f)                           //压力传感器最大测量范围
#define tpsP_PS_MIN        (-1.0f)                           //压力传感器最小测量范围
#define tpsT_TS_MAX        (350.0f)                          //温度传感器最大测量访问(只用于温度传感器异常检测)
#define tpsT_TS_MIN        (-2.0f)                           //温度传感器最小测量范围
#define tpsPZ_PS_MAX       (1.0f)                            //压力传感器相对零点最大值
#define tpsPZ_PS_MIN       (-1.0f)                           //压力传感器相对零点最小值
#define tpsDZVOPS          (-0.01f)                          //Default Zero Value of Pressure Sensor 压力传感器默认绝对压力最小值
#define tpsPSSPARA         (0.05f)                           //Pressure Sensor Safety Parameter  压力传感器零点安全系数
#define tpsADC_NCH         ((uint8_t)4)                      //0->载荷液温度1->罐内压力2->MCU内部压力，3->磁控管温度，共计4
#define tpsADC_NM          ((uint8_t)100)                    //测量100次取平均值
#define tpsV25             (1.43f)                           //F103ZET6 25摄氏度时候Vsense值为1.43
#define tpsAVG_SLOPE       (4.3f)                            //F103ZET6 典型值4.3mv/c
#define tpsV103            (3.3f)                            //芯片的基准电压3.3v
#define tpsADCBIT          (4096.0f)                         //2^12=4096
#define tpsRTM             (160.0f)                          //Resister of temperature measurement 测量电阻160欧
#define tpsTMAX            (500.0f)                          //Temperature Max 最大测量温度（20240507：注意有500量程的温度传感器，此处需要调整适配）
#define tpsPMAX            (40.0f)                           //Pressure Max最大测量压力40MPa 
#define tpsCMIN            (0.004f)                          //Current min 测量温度和压力的最小电流范围4mA
#define tpsCMAX            (0.02f)                           //Current max 测量温度和压力的最大电流范围20mA
#define tpsVTC             (0.0f)                            //Voltage of temperature  compensation 温度电压补偿
#define tpsVPC             (0.0f)                            //Voltage of pressure compensation 压力电压补偿
#define tpsTC              (1.0f)                            //Temperature compensation 温度补偿
#define tpsPC              (0.0f)                            //Pressure compensation压力补偿
#define tpsTALPHA          (0.7f)                            //LowPass Filter 系数-温度
#define tpsPALPHA          (0.7f)                            //LowPass Filter 系数-压力
//定义个缓冲区用于存储DMA写过来的数据

//定义枚举类型


//定义结构体类型
typedef struct
{
    uint16_t usRec_Buff[tpsADC_NCH*tpsADC_NM];          //接收DMA数据的缓冲区
    float fTempLiq;                                     //载荷液温度
    float fTempVolLiq;                                  //测量到的载荷液温度电压
    float fTempMcu;                                     //MCU温度
    float fTempVolMcu;                                  //测量到的MCU温度电压
    float fPress;                                       //实测压力值
    float fPressVol;                                    //测量到的压力电压
    float fTempMag;                                     //Magnetron温度
    float fTempVolMag;                                  //测量到的Magnetron温度电压
    float fPressSensorMin;                              //压力传感器绝对压力最小值数值
    float fPressSensorZeroPara;                         //压力传感器零点参数
    float fPress2SensorZero;                            //压力传感器相对压力零点
    ubool_t ubPSSuper;                                  //压力传感器超级权限(用于跳过所有压力条件检测)
    float fLastTempLiq;                                 //载荷液温度上个周期数值
    float fTempLiq2;                                    //载荷液温度滤波后的数值
    float fLastPress;                                   //罐内压力上个周期数值（绝对）
    float fPress2;                                      //罐内相对压力值
    float fPress3;                                      //罐内相对压力值 用于显示
    uint8_t ucTemp_H;                                   //温度*100后的高字节数据
    uint8_t ucTemp_L;                                   //温度*100后的低字节数据
    uint8_t ucPress_H;                                  //压力*100后的高字节数据
    uint8_t ucPress_L;                                  //压力*100后的低字节数据
    uint8_t ucTempMag_H;                                //磁控管温度*100后的高字节数据
    uint8_t ucTempMag_L;                                //磁控管温度*100后的低字节数据 
    uint8_t ucNumTempSensorErr;                         //温度传感器故障达到次数
    uint8_t ucNumPressSensorErr;                        //压力传感器故障达到次数
    uint8_t ucNumTempMagErr;                            //磁控管温度故障达到次数
    uint8_t ucNumTempMcuErr;                            //MCU温度故障达到次数
    uint16_t usPressMaxLimitPara;                       //最大压力极限
    uint16_t usTempStartDetect;                         //极限压力预警起点检测温度
    uint16_t usTempStartCalculate;                      //极限压力预警开始计算温度
    float fPressLimCalculate;                           //极限压力预警计算值
    uint8_t ucPressLimCal_H;                            //极限压力预警值*100后高字节数据
    uint8_t ucPressLimCal_L;                            //极限压力预警值*100后低字节数据
    ubool_t ubPressSensorZeroTreat;                     //压力传感器调零指令 需要处理
    ubool_t ubPressMaxLimitErrTreat;                    //最高压力超限故障  需要处理
    ubool_t ubTempSensorErr;                            //Temperature Sensor Err 温度传感器错误
    ubool_t ubPressSensorErr;                           //Pressure Sensor Err 压力传感器错误
    ubool_t ubTempMagErr;                               //Temperature Magnetron Err 磁控管温度传感器错误
    ubool_t ubTempMcuErr;                               //Temperature Mcu       Err MCU温度错误
    ubool_t ubPressSensorZeroErr;                       //Presure Sensor Zero Err  压力传感器相对零点异常
    ubool_t ubPressSensorZeroParaTreat;                 //压力传感器零点参数设定 需要处理
    void (*Init)(void);                                 //初始化
    void (*Measure)(void);                              //测量温压
    float (*GetTempMag)(uint16_t);                      //获取磁控管温度
    ubool_t (*PressSensorZero)(void);                   //压力传感器调零
} TPSensor_t;

/* extern variables-----------------------------------------------------------*/
extern TPSensor_t  TPSensor;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
