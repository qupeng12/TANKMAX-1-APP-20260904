/* Header */
/**
  ******************************************************************************
  * @file           : mcylTest.h
  * @brief          : mcylTest
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.10
  * @note           :Motion Cylinder Test
  *                 
  *                 
  ******************************************************************************
  */
/* Header */
#ifndef __MCYLTEST_H__
#define __MCYLTEST_H__

#include "myapp.h"

//宏定义


//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t Swh;                                    //0-停；1-启
    ubool_t Sta;                                    //0-不在运行；1-正在运行
    uint32_t T;                                     //当前运行次数
    uint32_t TT;                                    //总运行次数
    void (*Init)(void);                             //初始化
    void (*Save)(void);                             //存储数据
    void (*Reset)(void);                            //重置所有数据
    void (*Run)(void);                              //运行
  
} MCylTest_t;

/* extern variables-----------------------------------------------------------*/
extern MCylTest_t  MCylTest;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
