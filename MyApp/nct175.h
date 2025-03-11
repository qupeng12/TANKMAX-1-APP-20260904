/* Header */
/**
  ******************************************************************************
  * @file           : NCT175.H
  * @brief          : NCT175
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
#ifndef __NCT175_H__
#define __NCT175_H__

#include "MyApp.h"

//宏定义 
#define MCU_TEMPERATURE     0                           //启用测量MCU内部温度
#if MCU_TEMPERATURE
#define V25                 1.43                        //F103ZET6 25摄氏度时候Vsense值为1.43
#define Avg_Slope           4.3                         //F103ZET6 典型值4.3mv/c
#define V103                3.3                         //芯片的基准电压3.3v
#define AdcBit              4096                        //2^12=4096
#endif
#define NCT_TEMPERATURE 1                               //启用NCT175芯片测量主板温度
#if NCT_TEMPERATURE
#define NCT175_ADDR         (uint8_t)(0x49<<1)          //传感器地址,需要左移一位，因为第1位为W/R操作位
#define NCT175_Reg_ADDR     (uint8_t)(0x00)             //存储温度数据的寄存器地址
#define Write_CMD           0xFE                        //1111 1110 写指令为低电平，故第1位为0，Write_CMD & NCT175_ADDR（1与任何数等于它本身，0与任何数结果为0）后，便组成写指令的完成的数据
#define Read_CMD            0x01                        //0000 0001  读指令为高电平，故第1为为1，Read_CMD | NCT175_ADDR(0或任何数等于它本身，1或任何数结果为1)后，便组成读指令的完成数据
#endif
//定义枚举类型


//定义结构体类型
typedef struct
{
#if NCT_TEMPERATURE    
    float fTemperature;                                 //温度
    void (*Measure)(void);                              //测量温度
#endif    
#if MCU_TEMPERATURE
    float fTemperature_Inner;                           //MCU内部温度
    void (*Measure_Inner)(void);                        //测量MCU内部温度
#endif    
} NCT175_t;

/* extern variables-----------------------------------------------------------*/
extern NCT175_t  NCT175;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
