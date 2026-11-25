#ifndef __TNKBLOW_H__
#define __TNKBLOW_H__

#include "myapp.h"

//宏定义
#define COM_BLOW_ON()       (HAL_GPIO_WritePin(Blow_Valve_GPIO_Port,Blow_Valve_Pin,GPIO_PIN_SET))        //打开指令：取罐
#define COM_BLOW_OFF()      (HAL_GPIO_WritePin(Blow_Valve_GPIO_Port,Blow_Valve_Pin,GPIO_PIN_RESET))      //关闭指令：关闭取罐

//定义结构体类型
typedef struct
{
    ubool_t ubEnBlow;           //FALSE-不满足；TRUE-满足
    ubool_t ubValve;            //FALSE-未激活；TRUE-激活
    ubool_t(*BlowOn)(void);    //打开取罐
    void (*BlowOff)(void);      //关闭取罐

} TnkBlow_t;

/* extern variables-----------------------------------------------------------*/
extern TnkBlow_t  TnkBlow;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
