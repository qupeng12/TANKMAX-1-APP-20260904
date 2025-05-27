/* Header */
/**
  ******************************************************************************
  * @file           : fanexhaust.h
  * @brief          : fanexhaust
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制风机
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(V2电路相反:引脚默认需要设置LOW)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反:SET为得电，RESET为不得电）
  ******************************************************************************
  */
/* Header */
#ifndef __FANEXHAUST_H__
#define __FANEXHAUST_H__

#include "myapp.h"

//宏定义 Fan_Stall_Alarm
#define EXHAUST_ACT()          (HAL_GPIO_ReadPin(Fan_Stall_Alarm_GPIO_Port,Fan_Stall_Alarm_Pin)==GPIO_PIN_RESET)   //风机正常
#define EXHAUST_ACT_N()        (HAL_GPIO_ReadPin(Fan_Stall_Alarm_GPIO_Port,Fan_Stall_Alarm_Pin)==GPIO_PIN_SET)     //风机异常
#define EXHAUST_STA()          (HAL_GPIO_ReadPin(Fan_R_Valve_GPIO_Port,Fan_R_Valve_Pin)==GPIO_PIN_SET)             //1开，0关             


#define COM_EXHAUST_ON()       HAL_GPIO_WritePin(Fan_R_Valve_GPIO_Port,Fan_R_Valve_Pin,GPIO_PIN_SET);HAL_GPIO_WritePin(Fan_L_Valve_GPIO_Port,Fan_L_Valve_Pin,GPIO_PIN_SET);HAL_GPIO_WritePin(FanCooling_Valve_GPIO_Port,FanCooling_Valve_Pin,GPIO_PIN_SET)        //打开指令：打开抽风机
#define COM_EXHAUST_OFF()      HAL_GPIO_WritePin(Fan_R_Valve_GPIO_Port,Fan_R_Valve_Pin,GPIO_PIN_RESET);HAL_GPIO_WritePin(Fan_L_Valve_GPIO_Port,Fan_L_Valve_Pin,GPIO_PIN_RESET);HAL_GPIO_WritePin(FanCooling_Valve_GPIO_Port,FanCooling_Valve_Pin,GPIO_PIN_RESET)    //关闭指令：关闭抽风机

#define fanNUM                 ((uint8_t)10)   //连续达成次数

//定义枚举类型


//定义结构体类型
typedef struct
{
    uint8_t ucNumOK;                    //正常计数器
    uint8_t ucNumNG;                    //异常计数器
    ubool_t ubErr;                      //FALSE-无故障；TRUE-故障
    ubool_t ubValve;                    //FALSE-未激活；TRUE-激活
    ubool_t ubExhaustOnTreat;           //打开风机指令 需要处理
    ubool_t ubExhaustOffTreat;          //关闭风机指令 需要处理
    ubool_t ubExhaustErrTreat;          //风机故障     需要处理
    void (*ExhaustChk)(void);           //检查风机状态
    void (*ExhaustOn)(void);            //打开风机
    void (*ExhaustOff)(void);           //关闭风机
  
} FanExhaust_t;

/* extern variables-----------------------------------------------------------*/
extern FanExhaust_t  FanExhaust;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
