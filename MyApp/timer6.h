/* Header */
/**
  ******************************************************************************
  * @file           : timer6.h
  * @brief          : timer6
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note
  ******************************************************************************
**/
/* Header */
#ifndef __TIMER6_H__
#define __TIMER6_H__

#include "myapp.h"

//定义枚举类型
typedef enum
{
    TIMER_5ms = (uint16_t)1,                      //Timer6时钟为72M，分频系数为72000000/1000000-1即分频后频率为1M，周期系数为1000000/200-1即为5ms(公式：1/1000000 *x=5ms=1/200s   ->x=1000000/200)
    TIMER_10ms = (uint16_t)2,
    TIMER_50ms = (uint16_t)10,
    TIMER_100ms = (uint16_t)20,
    TIMER_200ms = (uint16_t)40,
    TIMER_500ms = (uint16_t)100,
    TIMER_1s = (uint16_t)200,
    TIMER_2s = (uint16_t)400,
    TIMER_3s = (uint16_t)600,
    TIMER_5s = (uint16_t)1000,
    TIMER_10s = (uint16_t)2000,
    TIMER_12s = (uint16_t)2400,
    TIMER_15s = (uint16_t)3000,
    TIMER_30s = (uint16_t)6000,
    TIMER_1min = (uint16_t)12000,
    TIMER_2min = (uint16_t)24000,
    TIMER_3min = (uint16_t)36000,
    TIMER_4min = (uint16_t)48000,
    TIMER_5min = (uint16_t)60000,
    TIMER_1hour = (uint32_t)720000,
    TIMER_2hour = (uint32_t)1440000,
    TIMER_3hour = (uint32_t)2160000

}TIMER0_enum_t;

//定义结构体类型
typedef struct
{
    uint16_t volatile usMCU_Run_Timer;              //系统运行定时器
    uint16_t volatile usTHS_Measure_Timeout;        //sht30温湿度传感器定时器
    uint16_t volatile usCyl_Lock_Timer;             //上锁延时
    uint16_t volatile usCyl_Clamp_Timer;            //夹紧延时
    uint16_t volatile usCyl_Lift_Timer;             //提升延时
    uint16_t volatile usCyl_Rotate_Timer;           //旋转延时
    uint16_t volatile usCyl_Door_Timer;             //开关门延时
    uint16_t volatile usFlowSensor_Timer;           //冷却液流量器延时
    uint16_t volatile usCyl_Drain_Timer;            //泄压阀延时
    uint16_t volatile usCyl_Prechg_Timer;           //预加压阀延时
    uint16_t volatile usPrs_Prechg_Timer;           //预加压流程定时器
    uint32_t volatile ulPrs_Drain_Timer;            //泄压流程定时器
    uint16_t volatile usPSZero_Timer;               //压力传感器调零定时器
    uint16_t volatile usPrs_DrainAfter_Timer;       //泄压流程异常情况(相对压力小于零后开始计时)的定时器
    uint16_t volatile usPrs_Clean_Timer;            //清洗流程中打开泄压阀延时
    uint32_t volatile ulPrs_Heat_Timer;             //单次总加热时间定时器
    uint16_t volatile usPre_ChgTreat_Timer;         //预加压指令定时器
    uint16_t volatile usPre_ChgTreat2_Timer;        //预加压指令定时器2
    void (*Timer6_Start_IT)();                      //定时器6以中断模式启动

} Timer6_t;

/* extern variables-----------------------------------------------------------*/
extern Timer6_t  Timer6;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
