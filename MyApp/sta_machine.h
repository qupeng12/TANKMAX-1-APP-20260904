/* Header */
/**
  ******************************************************************************
  * @file           : sta_machine.h
  * @brief          : sta_machine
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
#ifndef __STA_MACHINE_H__
#define __STA_MACHINE_H__

#include "myapp.h"

//定义枚举类型
typedef enum
{
    STA1 = (uint8_t)0x01,
    STA2 = (uint8_t)0x02,
    STA3 = (uint8_t)0x03,
    STA4 = (uint8_t)0x04,
    STA5 = (uint8_t)0x05,
}STA_Machine_enum_t;

//定义结构体类型
typedef struct
{
    STA_Machine_enum_t unSTA_Machine_status;        //定义一个枚举类型的变量，用于状态机的状态切换
    void (* STA1_Fun)(void);
    void (* STA2_Fun)(void);
    void (* STA3_Fun)(void);
    void (* STA4_Fun)(void);
    void (* STA5_Fun)(void);
    
} STA_Machine_t;

/* extern variables-----------------------------------------------------------*/
extern STA_Machine_t  STA_Machine;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
