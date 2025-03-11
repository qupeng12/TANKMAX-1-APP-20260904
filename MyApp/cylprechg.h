/* Header */
/**
  ******************************************************************************
  * @file           : cylprechg.h
  * @brief          : cylprechg
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2024.08
  * @note           :控制预加压气缸,电路板及程序均按双电控设计（实际电磁阀安装的是2位五通单电控电磁阀：断电默认关闭）
  *                 
  *                 
  ******************************************************************************
  */
/* Header */
#ifndef __CYLPRECHG_H__
#define __CYLPRECHG_H__

#include "myapp.h"

//宏定义
#define PRECHGOPEN_ACT()                   (HAL_GPIO_ReadPin(PrechgOpen_Cyl_Pos_GPIO_Port,PrechgOpen_Cyl_Pos_Pin)==GPIO_PIN_RESET)           //打开预加压阀位置传感器Active
#define PRECHGOPEN_ACT_N()                 (HAL_GPIO_ReadPin(PrechgOpen_Cyl_Pos_GPIO_Port,PrechgOpen_Cyl_Pos_Pin)==GPIO_PIN_SET)             //打开预加压阀位置传感器Not Active
#define PRECHGCLOSE_ACT()                  (HAL_GPIO_ReadPin(PrechgClose_Cyl_Pos_GPIO_Port,PrechgClose_Cyl_Pos_Pin)==GPIO_PIN_RESET)       //关闭预加压阀位置传感器Active
#define PRECHGCLOSE_ACT_N()                (HAL_GPIO_ReadPin(PrechgClose_Cyl_Pos_GPIO_Port,PrechgClose_Cyl_Pos_Pin)==GPIO_PIN_SET)         //关闭预加压阀位置传感器Not Active


#define COM_PRECHARGEON_ON()       (HAL_GPIO_WritePin(PrechargeOn_Valve_GPIO_Port,PrechargeOn_Valve_Pin,GPIO_PIN_SET))        //打开指令：打开预加压
#define COM_PRECHARGEON_OFF()      (HAL_GPIO_WritePin(PrechargeOn_Valve_GPIO_Port,PrechargeOn_Valve_Pin,GPIO_PIN_RESET))      //关闭指令：打开预加压

#define COM_PRECHARGEOFF_ON()      (HAL_GPIO_WritePin(PrechargeOff_Valve_GPIO_Port,PrechargeOff_Valve_Pin,GPIO_PIN_SET))      //打开指令：关闭预加压
#define COM_PRECHARGEOFF_OFF()     (HAL_GPIO_WritePin(PrechargeOff_Valve_GPIO_Port,PrechargeOff_Valve_Pin,GPIO_PIN_RESET))    //关闭指令：关闭预加压


#define prePRESSCON              ((uint8_t)0)           //Pressure Compensation 过充量0.1MPa 20240508由2即0.2MPa修改成1即0.1MPa

//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubFlag;                         //FALSE-关闭预加压阀；TRUE-预加压控制流程
    ubool_t ubDone;                         //预加压流程完成标记FALSE-未完成；TRUE-完成
    ubool_t ubEnChg;                        //FALSE-不满足；TRUE-满足
    ubool_t ubValvePreOn;                   //打开预加压阀FALSE-未激活；TRUE-激活
    ubool_t ubValvePreOff;                  //关闭预加压阀FALSE-未激活；TRUE-激活
    ubool_t ubOpenOk;                       //打开预加压阀位置达到
    ubool_t ubCloseOk;                      //关闭预加压阀位置达到
    uint8_t ucErr;                          //打开预加压阀故障标志：0-无故障 1-In故障 2-Out故障
    ubool_t ubErrPrs;                       //FALSE-预加压流程无故障；TRUE-预备加压流程有故障
    uint16_t usTimeOut;                     //预加压流程超时时间设定，秒
    uint8_t ucTimeClear;                    //预加压流程清洗时间设定，秒
    uint16_t usTarPress;                    //目标压力
    float fCurPress;                        //当前压力
    ubool_t ubSpFun;                        //特殊功能：FALSE-正常预加压,TRUE-先打开泄压阀（延迟一小段时间再关闭），再正常预加压
    ubool_t ubPreChargeOnTreat;             //PreCharge On Treat  打开预加压阀指令 是否需要处理
    ubool_t ubPreChargeOffTreat;            //PreCharge Off Treat  关预加压阀指令 是否需要处理
    ubool_t ubPreChargePrsTreat;            //PreCharge Process Treat打开预加压流程指令 是否需要处理
    ubool_t ubPreChargePrsTimeOutTreat;     //PreCharge Process TimeOut Treat 预加压流程超时时间设定指令 是否需要处理
    ubool_t ubPreChargePrsTimeClearTreat;   //PreCharge Process Time Clear Treat 预加压流程清洗参数设定指令 是否需要处理
    ubool_t (*ChkOpenOk)(void);             //检测气缸打开是否达到
    ubool_t (*ChkCloseOk)(void);            //检测气缸关闭是否达到
    ubool_t (*PreChargeOn)(void);           //打开预加压阀
    ubool_t (*PreChargeOff)(void);          //关闭预加压阀
    ubool_t (*PreChargePrs)(void);          //预加压流程
  
} CylPreChg_t;

/* extern variables-----------------------------------------------------------*/
extern CylPreChg_t  CylPreChg;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
