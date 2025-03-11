/* Header */
/**
  ******************************************************************************
  * @file           : cylrotate.h
  * @brief          : cylrotate
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :罐盖旋转气缸
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(v2电路相反)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反）
  ******************************************************************************
  */
/* Header */
#ifndef __CYLROTATE_H__
#define __CYLROTATE_H__

#include "myapp.h"

//宏定义

#define DIVERSION_ACT()      (HAL_GPIO_ReadPin(Diversion_Cyl_Pos_GPIO_Port,Diversion_Cyl_Pos_Pin)==GPIO_PIN_RESET)   //转开罐盖位置传感器Active
#define DIVERSION_ACT_N()    (HAL_GPIO_ReadPin(Diversion_Cyl_Pos_GPIO_Port,Diversion_Cyl_Pos_Pin)==GPIO_PIN_SET)     //转开罐盖位置传感器Not Active
#define REGRESS_ACT()        (HAL_GPIO_ReadPin(Regress_Cyl_Pos_GPIO_Port,Regress_Cyl_Pos_Pin)==GPIO_PIN_RESET)       //归中罐盖位置传感器Active
#define REGRESS_ACT_N()      (HAL_GPIO_ReadPin(Regress_Cyl_Pos_GPIO_Port,Regress_Cyl_Pos_Pin)==GPIO_PIN_SET)         //归中罐盖位置传感器Not Active

#define COM_DIVERSION_ON()   (HAL_GPIO_WritePin(Diversion_Valve_GPIO_Port,Diversion_Valve_Pin,GPIO_PIN_SET))         //打开指令：转开罐盖
#define COM_DIVERSION_OFF()  (HAL_GPIO_WritePin(Diversion_Valve_GPIO_Port,Diversion_Valve_Pin,GPIO_PIN_RESET))       //关闭指令：转开罐盖

#define COM_REGRESS_ON()     (HAL_GPIO_WritePin(Regress_Valve_GPIO_Port,Regress_Valve_Pin,GPIO_PIN_SET))             //打开指令：归中罐盖
#define COM_REGRESS_OFF()    (HAL_GPIO_WritePin(Regress_Valve_GPIO_Port,Regress_Valve_Pin,GPIO_PIN_RESET))           //关闭指令：归中罐盖

//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubComIn;                          //气缸可缩回条件(归中罐盖指令)
    ubool_t ubComOut;                         //气缸可伸出条件（转开罐盖指令）
    ubool_t ubInOk;                           //气缸缩回达到（归中罐盖位置到达）
    ubool_t ubOutOk;                          //气缸可伸出达到（转开罐盖位置到达）
    uint8_t ucErr;                            //气缸故障0-无故障 1-In故障 2-Out故障
    ubool_t ubValveReg;                       //FALSE-未激活；TRUE-激活
    ubool_t ubValveDiv;                       //FALSE-未激活；TRUE-激活
    ubool_t ubDivTreat;                       //转开指令 需要处理
    ubool_t ubRegTreat;                       //归中指令 需要处理
    ubool_t (*ChkInOk)(void);                 //检测气缸缩回是否达到
    ubool_t (*ChkOutOk)(void);                //检测气缸伸出是否达到
    ubool_t (*Diversion)(void);               //罐盖转开
    ubool_t (*Regress)(void);                 //罐盖归中
  
} CylRotate_t;

/* extern variables-----------------------------------------------------------*/
extern CylRotate_t  CylRotate;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
