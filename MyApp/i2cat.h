/* Header */
/**
  ******************************************************************************
  * @file           : i2cat.h
  * @brief          : i2cat
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           ：使用软件模拟I2C通讯协议用于与At24cxx EEPRom进行通讯
  *                 
  *                 
  ******************************************************************************
  */
/* Header */
#ifndef __I2CAT_H__
#define __I2CAT_H__

#include "myapp.h"

//宏定义

//置位与清零SCL管脚
#define SET_SCL_AT() (HAL_GPIO_WritePin(AT_SCL_GPIO_Port,AT_SCL_Pin,GPIO_PIN_SET))
#define CLR_SCL_AT() (HAL_GPIO_WritePin(AT_SCL_GPIO_Port,AT_SCL_Pin,GPIO_PIN_RESET))
//置位与清零SDA管脚
#define SET_SDA_AT() (HAL_GPIO_WritePin(AT_SDA_GPIO_Port,AT_SDA_Pin,GPIO_PIN_SET))
#define CLR_SDA_AT() (HAL_GPIO_WritePin(AT_SDA_GPIO_Port,AT_SDA_Pin,GPIO_PIN_RESET))
//读SDA管脚状态
#define READ_SDA_AT() (HAL_GPIO_ReadPin(AT_SDA_GPIO_Port,AT_SDA_Pin))
//定义枚举类型


//定义结构体类型
typedef struct
{
    void(*Init)(void);//I2C初始化
    void(*Start)(void);//I2C起始信号
    void(*Stop)(void);//I2C停止信号
    ACK_enum_t(*Write_Byte)(uint8_t);//I2C写字节
    uint8_t(*Read_Byte)(ACK_enum_t);//I2C读字节   
    
} I2C_At_t;

/* extern variables-----------------------------------------------------------*/
extern I2C_At_t  I2C_At;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
