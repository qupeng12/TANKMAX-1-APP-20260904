/* Header */
/**
  ******************************************************************************
  * @file           : I2cNct.H
  * @brief          : I2cNct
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
#ifndef __I2CNCT_H__
#define __I2CNCT_H__

#include "MyApp.h"

//宏定义


//定义枚举类型


//定义结构体类型
typedef struct
{
    void        (*Init)(void);//I2C初始化
    void        (*Start)(void);//I2C起始信号
    void        (*Stop)(void);//I2C停止信号
    ACK_enum_t  (*Write_Byte)(uint8_t);//I2C写字节
    uint8_t     (*Read_Byte)(ACK_enum_t);//I2C读字节   
    
} I2C_Nct_t;

/* extern variables-----------------------------------------------------------*/
extern I2C_Nct_t  I2C_Nct;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
