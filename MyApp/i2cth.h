/* Header */
/**
  ******************************************************************************
  * @file           : i2cth.h
  * @brief          : i2cth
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
#ifndef __I2CTH_H__
#define __I2CTH_H__

#include "myapp.h"

//宏定义
//置位与清零SCL管脚
#define SET_SCL_TH()    (HAL_GPIO_WritePin(TH_SCL_GPIO_Port,TH_SCL_Pin,GPIO_PIN_SET))
#define CLR_SCL_TH()    (HAL_GPIO_WritePin(TH_SCL_GPIO_Port,TH_SCL_Pin,GPIO_PIN_RESET))
//置位与清零SDA管脚
#define SET_SDA_TH()    (HAL_GPIO_WritePin(TH_SDA_GPIO_Port,TH_SDA_Pin,GPIO_PIN_SET))
#define CLR_SDA_TH()    (HAL_GPIO_WritePin(TH_SDA_GPIO_Port,TH_SDA_Pin,GPIO_PIN_RESET))
//读SDA管脚状态
#define READ_SDA_TH()   (HAL_GPIO_ReadPin(TH_SDA_GPIO_Port,TH_SDA_Pin))

//定义枚举类型


//定义结构体类型
typedef struct
{
    void (*Init)(void);//I2C初始化
    void (*Start)(void);//I2C起始信号
    void (*Stop)(void);//I2C停止信号
    ACK_enum_t (*Write_Byte)(uint8_t);//I2C写字节
    uint8_t (*Read_Byte)(ACK_enum_t);//I2C读字节   
    
} I2C_Th_t;

/* extern variables-----------------------------------------------------------*/
extern I2C_Th_t  I2C_Th;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
