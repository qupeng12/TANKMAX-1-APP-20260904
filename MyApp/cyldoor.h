/* Header */
/**
  ******************************************************************************
  * @file           : cyldoor.h
  * @brief          : cyldoor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :门驱动气缸
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(v2电路相反)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反）
  ******************************************************************************
  */
  /* Header */
#ifndef __CYLDOOR_H__
#define __CYLDOOR_H__

#include "myapp.h"
//宏定义

#define OPEN_ACT            (HAL_GPIO_ReadPin(Open_Cyl_Pos_GPIO_Port,Open_Cyl_Pos_Pin)==GPIO_PIN_SET)         //打开舱门位置传感器Active
#define OPEN_ACT_N()        (HAL_GPIO_ReadPin(Open_Cyl_Pos_GPIO_Port,Open_Cyl_Pos_Pin)==GPIO_PIN_RESET)           //打开舱门位置传感器Not Active
#define CLOSE_ACT           (HAL_GPIO_ReadPin(Close_Cyl_Pos_GPIO_Port,Close_Cyl_Pos_Pin)==GPIO_PIN_SET)       //关闭舱门位置传感器Active
#define CLOSE_ACT_N()       (HAL_GPIO_ReadPin(Close_Cyl_Pos_GPIO_Port,Close_Cyl_Pos_Pin)==GPIO_PIN_RESET)         //关闭舱门位置传感器Not Active

#define COM_OPEN_ON()       (HAL_GPIO_WritePin(Open_Valve_GPIO_Port,Open_Valve_Pin,GPIO_PIN_SET))        //打开指令：打开门
#define COM_OPEN_OFF()      (HAL_GPIO_WritePin(Open_Valve_GPIO_Port,Open_Valve_Pin,GPIO_PIN_RESET))      //关闭指令：打开门

#define COM_CLOSE_ON()      (HAL_GPIO_WritePin(Close_Valve_GPIO_Port,Close_Valve_Pin,GPIO_PIN_SET))      //打开指令：关闭门
#define COM_CLOSE_OFF()     (HAL_GPIO_WritePin(Close_Valve_GPIO_Port,Close_Valve_Pin,GPIO_PIN_RESET))    //关闭指令：关闭门

//定义结构体类型
typedef struct
{
    ubool_t ubComIn;                          //气缸可缩回条件(关门指令)
    ubool_t ubComOut;                         //气缸可伸出条件（开门指令）
    ubool_t ubInOk;                           //气缸缩回达到（关门位置到达），传感器状态
    ubool_t ubOutOk;                          //气缸可伸出达到（开门位置到达），传感器状态
    uint8_t ucErr;                            //气缸故障0-无故障 1-In故障 2-Out故障
    ubool_t ubValveOpen;                      //FALSE-未激活；TRUE-激活，电磁阀状态
    ubool_t ubValveClose;                     //FALSE-未激活；TRUE-激活，电磁阀状态
    ubool_t ubOpenTreat;                      //开门指令 需要处理
    ubool_t ubCloseTreat;                     //关门指令 需要处理
    ubool_t(*ChkInOk)(void);                 //检测气缸缩回是否达到
    ubool_t(*ChkOutOk)(void);                //检测气缸伸出是否达到
    ubool_t(*Open)(void);                    //开门
    ubool_t(*Close)(void);                   //关门

} CylDoor_t;

/* extern variables-----------------------------------------------------------*/
extern CylDoor_t  CylDoor;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
