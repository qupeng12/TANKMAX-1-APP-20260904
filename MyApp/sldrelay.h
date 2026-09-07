/* Header */
/**
  ******************************************************************************
  * @file           : sldrelay.h
  * @brief          : sldrelay
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制固态继电器
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(V2电路相反:引脚默认需要设置LOW)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反:SET为得电，RESET为不得电）
  ******************************************************************************
  */
  /* Header */
#ifndef __SLDRELAY_H__
#define __SLDRELAY_H__

#include "myapp.h"

//宏定义 

#define COM_WAVE_ON()         (HAL_GPIO_WritePin(WavePower_Valve_GPIO_Port,WavePower_Valve_Pin,GPIO_PIN_SET))
#define COM_WAVE_OFF()        (HAL_GPIO_WritePin(WavePower_Valve_GPIO_Port,WavePower_Valve_Pin,GPIO_PIN_RESET))
//定义个缓冲区用于存储DMA写过来的数据

//定义枚举类型

//定义结构体类型
typedef struct
{
    ubool_t ubWavePowerOnTreat;         //打开微波电源指令 需要处理
    ubool_t ubWavePowerOffTreat;        //关闭微波电源指令  需要处理
    void (*WavePowerOn)(void);          //打开微波电源
    void (*WavePowerOff)(void);         //关闭微波电源
} SldRelay_t;

/* extern variables-----------------------------------------------------------*/
extern SldRelay_t  SldRelay;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
