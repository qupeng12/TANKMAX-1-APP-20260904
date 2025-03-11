/* Header */
/**
  ******************************************************************************
  * @file           : led.h
  * @brief          : led
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           
  *                 
  *                 
  ******************************************************************************
  */
/* Header */
#ifndef __LED_H__
#define __LED_H__

#include "myapp.h"

//定义枚举类型
typedef enum
{
    LED0 = (uint8_t)0x00,
    LED1 = (uint8_t)0x01,
//  LED2 = (uint8_t)0x02,
}LED_enum_t;

//定义结构体类型
typedef struct
{
    void (*On)(LED_enum_t);
    void (*Off)(LED_enum_t);
    void (*Flip)(LED_enum_t);
} LED_t;

/* extern variables-----------------------------------------------------------*/
extern LED_t  LED;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
