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

//定义结构体类型
typedef struct
{
    ubool_t ubDownTreat;                //按下，中断中赋值
    ubool_t ubUpTreat;                  //抬起，中断中赋值
    ubool_t ubErr;                      //按下true，抬起false
    ubool_t(*EmStopChk)(void);          //急停按钮检测  
} EmStop_t;

/* extern variables-----------------------------------------------------------*/
extern EmStop_t  EmStop;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
