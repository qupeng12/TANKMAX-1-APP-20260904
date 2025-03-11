/* Header */
/**
  ******************************************************************************
  * @file           : key.h
  * @brief          : key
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
#ifndef __KEY_H__
#define __KEY_H__

#include "MyApp.h"

//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t volatile KeyFlag;
    ubool_t Click;
    ubool_t Press;
    void (*Key_Detect)(void);
} KEY_t;

/* extern variables-----------------------------------------------------------*/
extern KEY_t  KEY0;
extern KEY_t  KEY1;
extern KEY_t  KEY2;
/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
