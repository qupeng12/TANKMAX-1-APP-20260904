/* Header */
/**
  ******************************************************************************
  * @file           : system.h
  * @brief          : system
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
#ifndef __SYSTEM_H__
#define __SYSTEM_H__

//定义结构体类型
typedef struct
{
    void (*Run)(void);
    void (*Error_Handler)(void);
    void (*Assert_Failed)(void);
    void (*Intx_Enable)(void);
    void (*Intx_Disable)(void);
} System_t;

/* extern variables-----------------------------------------------------------*/
extern System_t  System;
/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
