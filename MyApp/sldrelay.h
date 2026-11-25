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
