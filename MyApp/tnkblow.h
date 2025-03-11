/* Header */
/**
  ******************************************************************************
  * @file           : tnkblow.h
  * @brief          : tnkblow
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制充气来取大内罐
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(V2电路相反:引脚默认需要设置LOW)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反:SET为得电，RESET为不得电）
  ******************************************************************************
  */
/* Header */
#ifndef __TNKBLOW_H__
#define __TNKBLOW_H__

#include "myapp.h"

//宏定义
#define COM_BLOW_ON()       (HAL_GPIO_WritePin(Blow_Valve_GPIO_Port,Blow_Valve_Pin,GPIO_PIN_SET))        //打开指令：取罐
#define COM_BLOW_OFF()      (HAL_GPIO_WritePin(Blow_Valve_GPIO_Port,Blow_Valve_Pin,GPIO_PIN_RESET))      //关闭指令：关闭取罐


//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubEnBlow;           //FALSE-不满足；TRUE-满足
    ubool_t ubValve;            //FALSE-未激活；TRUE-激活
    ubool_t ubBlowOnTreat;      //打开取罐指令 需要处理
    ubool_t ubBlowOffTreat;     //关闭取罐指令 需要处理
    ubool_t (*BlowOn)(void);    //打开取罐
    void (*BlowOff)(void);      //关闭取罐
  
} TnkBlow_t;

/* extern variables-----------------------------------------------------------*/
extern TnkBlow_t  TnkBlow;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
