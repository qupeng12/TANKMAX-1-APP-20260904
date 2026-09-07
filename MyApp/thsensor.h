/* Header */
/**
  ******************************************************************************
  * @file           : thsensor.h
  * @brief          : thsensor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.09
  * @note           
  *                 
  *                 
  ******************************************************************************
  */
/* Header */
#ifndef __THSENSOR_H__
#define __THSENSOR_H__

#include "myapp.h"

//宏定义
#define thsNUM              ((uint8_t)10)                 //连续达成次数
#define thsT_E_MAX          (55.0f)                      //环境温度最大值55.0f
#define thsT_E_MIN          (-10.0f)                     //环境温度最小值-10.0f
#define thsH_E_MAX          ((uint8_t)95)                //环境湿度最大值95
#define thsH_E_MIN          ((uint8_t)1)                 //环境湿度最小值 1（不插温湿度传感器，数值为0）

#define thsT_E_MAX_ALARM    (45.0f)                      //环境温度警告最大值 45.0f
#define thsT_E_MIN_ALARM    (-5.0f)                       //环境温度警告最小值 -5.0f
#define thsH_E_MAX_ALARM    ((uint8_t)90)                //环境湿度警告最大值 90
#define thsH_E_MIN_ALARM    ((uint8_t)5)                 //环境湿度警告最小值 5（不插温湿度传感器，数值为0）

#define thsADDR             ((uint8_t)(0x44<<1))         //传感器地址,需要左移一位，因为第1位为W/R操作位
#define thsWRITE_CMD        ((uint8_t)0xFE)              //1111 1110 写指令为低电平，故第1位为0，thsWRITE_CMD & thsADDR（1与任何数等于它本身，0与任何数结果为0）后，便组成写指令的完成的数据
#define thsREAD_CMD         ((uint8_t)0x01)              //0000 0001  读指令为高电平，故第1为为1，thsREAD_CMD | thsADDR(0或任何数等于它本身，1或任何数结果为1)后，便组成读指令的完成数据

//定义枚举类型


//定义结构体类型
typedef struct
{
    float fTempEnt;                     //环境温度
    uint8_t ucHumEnt;                   //环境湿度
    uint8_t ucTempEnt_H;                //环境温度*100高字节数据
    uint8_t ucTempEnt_L;                //环境温度*100低字节数据
    uint8_t ucHumEnt_H;                 //环境湿度*100高字节数据
    uint8_t ucHumEnt_L;                 //环境湿度*100低字节数据
    ubool_t ubTempEntErr;               //环境温度故障
    ubool_t ubHumEntErr;                //环境湿度故障
    ubool_t ubTempEntAlarm;             //环境温度警告
    ubool_t ubHumEntAlarm;              //环境湿度警告
    uint8_t ucNumTempEntErr;            //环境温度故障计数器Temperature Environment Err
    uint8_t ucNumHumEntErr;             //环境湿度故障计数器Humidty Environment Err
    uint8_t ucNumTempEntAlarm;          //环境温度警告计数器Temperature Environment Alarm
    uint8_t ucNumHumEntAlarm;           //环境湿度警告计数器Humidty Environment Alarm
    void (*Measure_PeriodMode)(void);   //周期性测量模式
} THSensor_t;

/* extern variables-----------------------------------------------------------*/
extern THSensor_t  THSensor;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
