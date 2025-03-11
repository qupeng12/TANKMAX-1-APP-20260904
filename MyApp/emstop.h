/* Header */
/**
  ******************************************************************************
  * @file           : emstop.h
  * @brief          : emstop
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :急停按钮监控
  *                 
  *                 
  ******************************************************************************
  */
/* Header */
#ifndef __EMSTOP_H__
#define __EMSTOP_H__

#include "myapp.h"

//宏定义
#define EMSTOP_ACT()       (HAL_GPIO_ReadPin(EM_Stop_GPIO_Port,EM_Stop_Pin)==GPIO_PIN_SET)              //急停按钮已激活
#define EMSTOP_ACT_N()     (HAL_GPIO_ReadPin(EM_Stop_GPIO_Port,EM_Stop_Pin)==GPIO_PIN_RESET)            //急停按钮未激活


//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubDownTreat;                //FALSE-不需要处理；TRUE-需要处理
    ubool_t ubUpTreat;                  //FALSE-不需要处理；TRUE-需要处理
    ubool_t ubErr;                      //FALSE-无故障；TRUE-故障
    ubool_t (*EmStopChk)(void);         //急停按钮检测  
} EmStop_t;

/* extern variables-----------------------------------------------------------*/
extern EmStop_t  EmStop;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
