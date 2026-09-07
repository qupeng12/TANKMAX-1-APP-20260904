/* Header */
/**
  ******************************************************************************
  * @file           : airpress.h
  * @brief          : airpress
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :低压气源模块（控制低压阀及读取压力数值传感器）
  ******************************************************************************
  */
  /* Header */
#ifndef __AIRPRES_H__
#define __AIRPRES_H__

#include "myapp.h"

//宏定义
#define AIRPRESS_ACT()          (HAL_GPIO_ReadPin(AirPress_Err_GPIO_Port,AirPress_Err_Pin)==GPIO_PIN_RESET)            //低压气源压力正常
#define AIRPRESS_ACT_N()        (HAL_GPIO_ReadPin(AirPress_Err_GPIO_Port,AirPress_Err_Pin)==GPIO_PIN_SET)              //低压气源压力异常

#define COM_AIRPRESS_ON()       (HAL_GPIO_WritePin(AirPress_Valve_GPIO_Port,AirPress_Valve_Pin,GPIO_PIN_SET))        //打开指令：打开低压气源
#define COM_AIRPRESS_OFF()      (HAL_GPIO_WritePin(AirPress_Valve_GPIO_Port,AirPress_Valve_Pin,GPIO_PIN_RESET))      //关闭指令：关闭低压气源

#define airNUM                  ((uint8_t)5)      //定义低压气源传感器检测次数(满足该次数后再设定异常或正常) //20240429沈阳化工研究院发现第一次复位时报压力故障，怀疑次数偏小,由3改成5
//定义枚举类型

//定义结构体类型
typedef struct
{
    uint8_t ucNumOK;                                  //气源正常达到次数
    uint8_t ucNumNG;                                  //气源异常达到次数
    ubool_t ubNGTreat;                                //FALSE-不需要处理；TRUE-需要处理 低压气源异常
    ubool_t ubEnOn;                                   //FALSE-不满足；TRUE-满足，是否满足开低压气源条件
    ubool_t ubEnOff;                                  //FALSE-不满足；TRUE-满足，是否满足关低压气源条件
    ubool_t ubErr;                                    //FALSE-无故障；TRUE-故障
    ubool_t ubValve;                                  //FALSE-未激活；TRUE-激活
    ubool_t ubAirPressOnTreat;                        //打开低压气源指令 需要处理
    ubool_t ubAirPressOffTreat;                       //关闭低压气源指令 需要处理
    void (*AirPressChk)(void);                        //读取气源状态
    ubool_t(*AirPressOn)(void);                      //打开低压气源
    ubool_t(*AirPressOff)(void);                     //关闭低压气源

} AirPress_t;

/* extern variables-----------------------------------------------------------*/
extern AirPress_t  AirPress;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
