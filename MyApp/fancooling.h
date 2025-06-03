/* Header */
/**
  ******************************************************************************
  * @file           : fancooling.h
  * @brief          : fancooling
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2025.05
  * @note           :控制罐盖冷却电机
  ******************************************************************************
  */
/* Header */
#ifndef __FANCOOLING_H__
#define __FANCOOLING_H__

#include "myapp.h"

//宏定义 Fan_Stall_Alarm
       


#define COM_COOLING_ON()       (HAL_GPIO_WritePin(FanCooling_Valve_GPIO_Port,FanCooling_Valve_Pin,GPIO_PIN_SET))      //打开指令：打开罐盖冷却电机
#define COM_COOLING_OFF()      (HAL_GPIO_WritePin(FanCooling_Valve_GPIO_Port,FanCooling_Valve_Pin,GPIO_PIN_RESET))    //关闭指令：关闭罐盖冷却电机


//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubCoolingOnTreat;           //打开罐盖冷却电机指令 需要处理
    ubool_t ubCoolingOffTreat;          //关闭罐盖冷却电机指令 需要处理
    void (*CoolingOn)(void);            //打开罐盖冷却电机
    void (*CoolingOff)(void);           //关闭罐盖冷却电机
  
} FanCooling_t;

/* extern variables-----------------------------------------------------------*/
extern FanCooling_t  FanCooling;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
