#ifndef __ISENSOR_H__
#define __ISENSOR_H__

#include "myapp.h"

//宏定义
#define ISENSOR_ACT()      (HAL_GPIO_ReadPin(ISensor_Err_GPIO_Port,ISensor_Err_Pin)==GPIO_PIN_RESET)            //低电平有异物

//定义结构体类型
typedef struct
{
    ubool_t ubErr;                                    //FALSE-无故障；TRUE-故障
    ubool_t(*ISensorChk)(void);                      //检查红外传感器状态
} ISensor_t;

/* extern variables-----------------------------------------------------------*/
extern ISensor_t  ISensor;

#endif

