/* Header */
/**
  ******************************************************************************
  * @file           : cyldrain.h
  * @brief          : cyldrain
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :泄压（排放）气缸
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(v2电路相反)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反）
  ******************************************************************************
  */
/* Header */

#ifndef __CYLDRAIN_H__
#define __CYLDRAIN_H__

#include "myapp.h"

//宏定义
#define draPRESSCNT                     ((uint8_t)40)             //相对压力<=0后，连续达到多少次数可标志泄压流程完成 //20240703该宏定义不再使用，被TMPry.usDrainPrsDelayPara取代
#define draPRESSVALVECNT                ((uint8_t)3)              //相对压力<=0后，连续达到多少次数可标志异常开罐计时开始
#define DRNOPEN_ACT()                   (HAL_GPIO_ReadPin(DrnOpen_Cyl_Pos_GPIO_Port,DrnOpen_Cyl_Pos_Pin)==GPIO_PIN_RESET)         //打开泄压阀位置传感器Active 
#define DRNOPEN_ACT_N()                 (HAL_GPIO_ReadPin(DrnOpen_Cyl_Pos_GPIO_Port,DrnOpen_Cyl_Pos_Pin)==GPIO_PIN_SET)           //打开泄压阀位置传感器Not Active
#define DRNCLOSE_ACT()                  (HAL_GPIO_ReadPin(DrnClose_Cyl_Pos_GPIO_Port,DrnClose_Cyl_Pos_Pin)==GPIO_PIN_RESET)       //关闭泄压阀位置传感器Active
#define DRNCLOSE_ACT_N()                (HAL_GPIO_ReadPin(DrnClose_Cyl_Pos_GPIO_Port,DrnClose_Cyl_Pos_Pin)==GPIO_PIN_SET)         //关闭泄压阀位置传感器Not Active

#define COM_DISCHARGEON_ON()            (HAL_GPIO_WritePin(DischargeOn_Valve_GPIO_Port,DischargeOn_Valve_Pin,GPIO_PIN_SET))        //打开指令：打开泄压阀
#define COM_DISCHARGEON_OFF()           (HAL_GPIO_WritePin(DischargeOn_Valve_GPIO_Port,DischargeOn_Valve_Pin,GPIO_PIN_RESET))      //关闭指令：打开泄压阀

#define COM_DISCHARGEOFF_ON()           (HAL_GPIO_WritePin(DischargeOff_Valve_GPIO_Port,DischargeOff_Valve_Pin,GPIO_PIN_SET))             //打开指令：关闭泄压阀
#define COM_DISCHARGEOFF_OFF()          (HAL_GPIO_WritePin(DischargeOff_Valve_GPIO_Port,DischargeOff_Valve_Pin,GPIO_PIN_RESET))           //关闭指令：关闭泄压阀

//定义枚举类型

            
//定义结构体类型
typedef struct
{
    ubool_t ubComOpen;                         //打开泄压条件
    ubool_t ubComClose;                        //关闭泄压条件
    ubool_t ubOpenOk;                          //气缸打开达到
    ubool_t ubCloseOk;                         //气缸关闭达到
    uint8_t ucErr;                             //打开泄压阀故障标志：0-无故障 1-In故障 2-Out故障
    ubool_t ubErrPrs;                          //流程泄压故障标志：FALSE-无故障；TRUE-泄压流程超时故障
    ubool_t ubAlarmPrs;                        //异常开罐标志，在流程泄压过程中，压力达到安全阀值后，超过3min，激活标志;FALSE-未超时 ；TRUE-超时
    ubool_t ubValveDisOn;                      //FALSE-未激活；TRUE-激活
    ubool_t ubValveDisOff;                     //FALSE-未激活；TRUE-激活
    ubool_t ubDisChargeOnTreat;                //打开泄压阀指令 需要处理
    ubool_t ubDisChargeOffTreat;               //关闭泄压阀指令 需要处理
    ubool_t ubDisChargePrsTreat;               //泄压流程指令 需要处理
    ubool_t ubDisChargePrsTimeOutTreat;        //泄压流程超时时间设定 需要处理
    ubool_t ubDisChargePrsDelayTreat;          //泄压流程延时时间设定指令 需要处理
    ubool_t ubEnAlarmPrs;                      //异常开罐计时开始使能标志：当相对压力<=0后，连续计数达到3次（draPRESSVALVECNT），开始异常开罐计时
    ubool_t ubDone;                            //泄压流程完成标记
    uint8_t ucPressCnt;                        //泄压流程中用于记录相对压力小于或等于0后的次数
    uint16_t usTimeOut;                        //泄压流程超时时间设定
    uint16_t usTimeDelay;                      //泄压流程延时定时器，单位秒（当相对压力小于零后倒计时）
    ubool_t (*ChkOpenOk)(void);                //检测气缸打开是否达到
    ubool_t (*ChkCloseOk)(void);               //检测气缸关闭是否达到
    ubool_t (*DisChargeOn)(void);              //打开泄压
    ubool_t (*DisChargeOff)(void);             //关闭泄压
    ubool_t (*DisChargePrs)(void);             //泄压流程
    ubool_t (*DisChargeFoe)(void);             //强制泄压
} CylDrain_t;

/* extern variables-----------------------------------------------------------*/
extern CylDrain_t  CylDrain;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
