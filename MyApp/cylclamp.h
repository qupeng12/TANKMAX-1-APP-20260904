/* Header */
/**
  ******************************************************************************
  * @file           : cylclamp.h
  * @brief          : cylclamp
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :卡箍夹紧气缸
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(v2电路相反)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反）
  ******************************************************************************
  */
  /* Header */
#ifndef __CYLCLAMP_H__
#define __CYLCLAMP_H__

#include "myapp.h"
//宏定义

#define RELEASE_ACT()      (HAL_GPIO_ReadPin(Release_Cyl_Pos_GPIO_Port,Release_Cyl_Pos_Pin)==GPIO_PIN_RESET)   //松开卡箍位置传感器Active
#define RELEASE_ACT_N()    (HAL_GPIO_ReadPin(Release_Cyl_Pos_GPIO_Port,Release_Cyl_Pos_Pin)==GPIO_PIN_SET)     //松开卡箍位置传感器Not Active

#define CLAMP_ACT()        (HAL_GPIO_ReadPin(Clamp_Cyl_Pos_GPIO_Port,Clamp_Cyl_Pos_Pin)==GPIO_PIN_RESET)       //夹紧卡箍位置传感器Active
#define CLAMP_ACT_N()      (HAL_GPIO_ReadPin(Clamp_Cyl_Pos_GPIO_Port,Clamp_Cyl_Pos_Pin)==GPIO_PIN_SET)         //夹紧卡箍位置传感器Not Active

#define COM_RELEASE_ON()   (HAL_GPIO_WritePin(Release_Valve_GPIO_Port,Release_Valve_Pin,GPIO_PIN_SET))         //打开指令：松开卡箍
#define COM_RELEASE_OFF()  (HAL_GPIO_WritePin(Release_Valve_GPIO_Port,Release_Valve_Pin,GPIO_PIN_RESET))       //关闭指令：松开卡箍

#define COM_CLAMP_ON()     (HAL_GPIO_WritePin(Clamp_Valve_GPIO_Port,Clamp_Valve_Pin,GPIO_PIN_SET))             //打开指令：夹紧卡箍
#define COM_CLAMP_OFF()    (HAL_GPIO_WritePin(Clamp_Valve_GPIO_Port,Clamp_Valve_Pin,GPIO_PIN_RESET))           //关闭指令：夹紧卡箍

//定义结构体类型
typedef struct
{
    ubool_t ubComIn;                          //气缸可缩回条件(打开卡箍指令)具备条件变换
    ubool_t ubComOut;                         //气缸可伸出条件（夹紧卡箍指令）
    ubool_t ubInOk;                           //气缸缩回达到（打开卡箍位置到达）检测到变化，传感器状态
    ubool_t ubOutOk;                          //气缸可伸出达到（夹紧卡箍位置到达），传感器状态
    uint8_t ucErr;                            //气缸故障0-无故障 1-In故障 2-Out故障
    ubool_t ubValveClamp;                     //夹紧阀的状态，可改成ubInOk，电磁阀状态
    ubool_t ubValveRelease;                   //松开阀的状态，电磁阀状态
    ubool_t ubClampTreat;                     //夹紧指令 需要处理串口
    ubool_t ubReleaseTreat;                   //松开指令 需要处理串口
    ubool_t(*ChkInOk)(void);                 //检测气缸缩回是否达到
    ubool_t(*ChkOutOk)(void);                //检测气缸伸出是否达到
    ubool_t(*Clamp)(void);                   //夹紧卡箍
    ubool_t(*Release)(void);                 //松开卡箍
} CylClamp_t;

/* extern variables-----------------------------------------------------------*/
extern CylClamp_t  CylClamp;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
