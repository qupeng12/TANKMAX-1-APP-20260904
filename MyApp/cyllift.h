/* Header */
/**
  ******************************************************************************
  * @file           : cyllift.h
  * @brief          : cyllift
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :罐盖提升气缸
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(v2电路相反)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反）
  ******************************************************************************
  */
/* Header */
#ifndef __CYLLIFT_H__
#define __CYLLIFT_H__

#include "myapp.h"

//宏定义

#define UP_ACT()          (HAL_GPIO_ReadPin(Up_Cyl_Pos_GPIO_Port,Up_Cyl_Pos_Pin)==GPIO_PIN_RESET)           //提升罐盖位置传感器Active
#define UP_ACT_N()        (HAL_GPIO_ReadPin(Up_Cyl_Pos_GPIO_Port,Up_Cyl_Pos_Pin)==GPIO_PIN_SET)             //提升罐盖位置传感器Not Active
#define DOWN_ACT()        (HAL_GPIO_ReadPin(Down_Cyl_Pos_GPIO_Port,Down_Cyl_Pos_Pin)==GPIO_PIN_RESET)       //下降罐盖位置传感器Active
#define DOWN_ACT_N()      (HAL_GPIO_ReadPin(Down_Cyl_Pos_GPIO_Port,Down_Cyl_Pos_Pin)==GPIO_PIN_SET)         //下降罐盖位置传感器Not Active


#define COM_UP_ON()       (HAL_GPIO_WritePin(Up_Valve_GPIO_Port,Up_Valve_Pin,GPIO_PIN_SET))                 //打开指令：提升罐盖
#define COM_UP_OFF()      (HAL_GPIO_WritePin(Up_Valve_GPIO_Port,Up_Valve_Pin,GPIO_PIN_RESET))               //关闭指令：提升罐盖

#define COM_DOWN_ON()     (HAL_GPIO_WritePin(Down_Valve_GPIO_Port,Down_Valve_Pin,GPIO_PIN_SET))             //打开指令：下降罐盖
#define COM_DOWN_OFF()    (HAL_GPIO_WritePin(Down_Valve_GPIO_Port,Down_Valve_Pin,GPIO_PIN_RESET))           //关闭指令：下降罐盖
//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubComIn;                          //气缸可缩回条件
    ubool_t ubComOut;                         //气缸可伸出条件
    ubool_t ubInOk;                           //气缸缩回达到
    ubool_t ubOutOk;                          //气缸伸出达到
    uint8_t ucErr;                            //0-无故障 1-In故障 2-Out故障
    ubool_t ubValveUp;                        //FALSE-未激活；TRUE-激活
    ubool_t ubValveDown;                      //FALSE-未激活；TRUE-激活
    ubool_t ubUpTreat;                        //提升指令 需要处理
    ubool_t ubDownTreat;                      //下降指令 需要处理
    ubool_t (*ChkInOk)(void);               //检测气缸缩回是否达到
    ubool_t (*ChkOutOk)(void);              //检测气缸伸出是否达到
    ubool_t (*Up)(void);                    //提升罐盖
    ubool_t (*Down)(void);                  //下降罐盖
  
} CylLift_t;

/* extern variables-----------------------------------------------------------*/
extern CylLift_t  CylLift;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
