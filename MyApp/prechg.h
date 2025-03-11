/* Header */
/**
  ******************************************************************************
  * @file           : prechg.h
  * @brief          : prechg
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制预加压电磁阀
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(v2电路相反)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反）
  ******************************************************************************
  */
/* Header */
#ifndef __PRECHG_H__
#define __PRECHG_H__

#include "myapp.h"

//宏定义
#define COM_PRECHARGE_ON()       (HAL_GPIO_WritePin(Precharge_Valve_GPIO_Port,Precharge_Valve_Pin,GPIO_PIN_SET))        //打开指令：打开预加压
#define COM_PRECHARGE_OFF()      (HAL_GPIO_WritePin(Precharge_Valve_GPIO_Port,Precharge_Valve_Pin,GPIO_PIN_RESET))      //关闭指令：打开预加压

#define prePRESSCON              ((uint8_t)1)           //Pressure Compensation 过充量0.1MPa 20240508由2即0.2MPa修改成1即0.1MPa

//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubFlag;                         //FALSE-关闭预加压阀；TRUE-预加压控制流程
    ubool_t ubDone;                         //预加压流程完成标记FALSE-未完成；TRUE-完成
    ubool_t ubEnChg;                        //FALSE-不满足；TRUE-满足
    ubool_t ubValve;                        //预加压电磁阀FALSE-未激活；TRUE-激活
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
    ubool_t (*PreChargeOn)(void);           //打开预加压阀
    void (*PreChargeOff)(void);             //关闭预加压阀
    ubool_t (*PreChargePrs)(void);          //预加压流程
  
} PreChg_t;

/* extern variables-----------------------------------------------------------*/
extern PreChg_t  PreChg;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
