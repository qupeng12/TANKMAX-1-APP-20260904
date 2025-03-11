/* Header */
/**
  ******************************************************************************
  * @file           : cyllock.h
  * @brief          : cyllock
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :安全上锁气缸
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(v2电路相反)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反）
  ******************************************************************************
  */
/* Header */
#ifndef __CYLLOCK_H__
#define __CYLLOCK_H__

#include "myapp.h"

//宏定义

#define LOCK_ACT()           (HAL_GPIO_ReadPin(Lock_Cyl_Pos_GPIO_Port,Lock_Cyl_Pos_Pin)==GPIO_PIN_RESET)                //上锁位置传感器Active
#define LOCK_ACT_N()         (HAL_GPIO_ReadPin(Lock_Cyl_Pos_GPIO_Port,Lock_Cyl_Pos_Pin)==GPIO_PIN_SET)                  //上锁位置传感器Not Active
#define UNLOCK_ACT()         (HAL_GPIO_ReadPin(Unlock_Cyl_Pos_GPIO_Port,Unlock_Cyl_Pos_Pin)==GPIO_PIN_RESET)            //解锁位置传感器Active
#define UNLOCK_ACT_N()       (HAL_GPIO_ReadPin(Unlock_Cyl_Pos_GPIO_Port,Unlock_Cyl_Pos_Pin)==GPIO_PIN_SET)              //解锁位置传感器Not Active

#define COM_LOCK_ON()        (HAL_GPIO_WritePin(Lock_Valve_GPIO_Port,Lock_Valve_Pin,GPIO_PIN_SET))                  //打开指令：上锁
#define COM_LOCK_OFF()       (HAL_GPIO_WritePin(Lock_Valve_GPIO_Port,Lock_Valve_Pin,GPIO_PIN_RESET))                //关闭指令：上锁

#define COM_UNLOCK_ON()      (HAL_GPIO_WritePin(Unlock_Valve_GPIO_Port,Unlock_Valve_Pin,GPIO_PIN_SET))              //打开指令：解锁
#define COM_UNLOCK_OFF()     (HAL_GPIO_WritePin(Unlock_Valve_GPIO_Port,Unlock_Valve_Pin,GPIO_PIN_RESET))            //关闭指令：解锁

//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubComIn;                          //气缸可缩回条件(上锁指令)
    ubool_t ubComOut;                         //气缸可伸出条件（解锁指令）
    ubool_t ubInOk;                           //气缸缩回达到（上锁位置到达）
    ubool_t ubOutOk;                          //气缸可伸出达到（解锁位置到达）
    uint8_t ucErr;                            //气缸故障0-无故障 1-In故障 2-Out故障
    ubool_t ubValveUnlock;                    //FALSE-未激活；TRUE-激活
    ubool_t ubValveLock;                      //FALSE-未激活；TRUE-激活 
    ubool_t ubLockTreat;                      //上锁指令 需要处理
    ubool_t ubUnlockTreat;                    //解锁指令 需要处理
    ubool_t (*ChkInOk)(void);                 //检测气缸缩回是否达到
    ubool_t (*ChkOutOk)(void);                //检测气缸伸出是否达到
    ubool_t (*Lock)(void);                    //上锁
    ubool_t (*Unlock)(void);                  //解锁
} CylLock_t;

/* extern variables-----------------------------------------------------------*/
extern CylLock_t  CylLock;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
