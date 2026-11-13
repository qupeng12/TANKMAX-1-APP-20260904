/* Header */
/**
  ******************************************************************************
  * @file           : flowsensor.h
  * @brief          : flowsensor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :监控冷却液流量传感器
  ******************************************************************************
  */
  /* Header */
#ifndef __FLOWSENSOR_H__
#define __FLOWSENSOR_H__

#include "myapp.h"

//宏定义
//以下两个宏定义已经被FlowSensor.ucCoolingHL及FlowSensor.ucCoolingLL取代 20240710
//#define floFSHL          ((uint8_t)60)           //High Limit0.93 0.9(54) 1.0(60) 2.0(120)
//#define floFSLL          ((uint8_t)18)           //Low Limit  0.3(18) 0.5(30) 0.6(36)
#define floFRC           (60.0f)                   //计数器统计2s钟的脉冲(上+1下再+1)数量令x，那么流量L/Min=(x/2*30)/900=x/60故转换参数设置为60{流量计900个脉冲等于1L}
#define floNUM           ((uint8_t)10)             //连续达成次数设定

//定义结构体类型
typedef struct
{
    ubool_t ubDone;             //获取计数值成功的标志
    uint8_t ucFlowRateValue;    //流量中间数值
    float fFlowRate;            //流量真实值
    uint8_t ucFlowRate;         //流量真实值*10后取整数部分
    uint8_t ucCoolingHL;        //冷却流量上限，单位除以10L/Min(初始值9，0.9L/Min)
    uint8_t ucCoolingLL;        //冷却流量下限，单位除以10L/Min(初始值3，0.3L/Min)
    ubool_t ubErr;              //FALSE-无故障 TRUE-故障
    ubool_t ubOverTreat;        //流量过大故障 需要处理
    ubool_t ubLowTreat;         //流量不足故障 需要处理
    ubool_t ubCoolingHLTreat;   //冷却流量上限设定指令 需要处理
    ubool_t ubCoolingLLTreat;   //冷却流量下限设定指令 需要处理
    uint8_t ucNumLow;           //流量不足计数器,用于屏蔽信号干扰
    uint8_t ucNumOver;          //流量过大计数器,用于屏蔽信号干扰
    uint8_t ucNum2Low;          //流量不足计数器2，用于屏蔽连续多次报警
    uint8_t ucNum2Over;         //流量过大计数器2，用于屏蔽连续多次报警
    void (*Init)(void);         //初始化
    void (*FlowChk)(void);      //检测流量状态

} FlowSensor_t;

/* extern variables-----------------------------------------------------------*/
extern FlowSensor_t  FlowSensor;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
