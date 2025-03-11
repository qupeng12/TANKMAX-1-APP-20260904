/* Header */
/**
  ******************************************************************************
  * @file           : buzzer.h
  * @brief          : buzzer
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
#ifndef __BUZZER_H__
#define __BUZZER_H__

#include "myapp.h"

//定义枚举类型
typedef enum
{
    ON_Status = (uint8_t)0x00,
    OFF_Status = (uint8_t)0x01,

}Buzzer_enum_t;

//定义结构体类型
typedef struct
{
    Buzzer_enum_t Status;           //定义一个枚举变量用于状态记录
    void(*ON)(void);                //打开
    void(*OFF)(void);               //关闭
  
} Buzzer_t;

/* extern variables-----------------------------------------------------------*/
extern Buzzer_t  Buzzer;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
