/* Header */
/**
  ******************************************************************************
  * @file           : isensor.c
  * @brief          : isensor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :关门区域异物检测（红外线传感器Infrared Sensor）
  *                 ：低电平有异物，高电平正常
  ******************************************************************************
  */
/* Header */
#ifndef __ISENSOR_H__
#define __ISENSOR_H__

#include "myapp.h"

//宏定义
#define ISENSOR_ACT()      (HAL_GPIO_ReadPin(ISensor_Err_GPIO_Port,ISensor_Err_Pin)==GPIO_PIN_RESET)            //低电平有异物

//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubTreat;                                  //FALSE-不需要处理；TRUE-需要处理
    ubool_t ubErr;                                    //FALSE-无故障；TRUE-故障
    ubool_t (*ISensorChk)(void);                      //检查红外传感器状态
  
} ISensor_t;

/* extern variables-----------------------------------------------------------*/
extern ISensor_t  ISensor;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
