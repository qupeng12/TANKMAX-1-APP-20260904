/* Header */
/**
  ******************************************************************************
  * @file           : timer6.c
  * @brief          : timer6
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           
  ******************************************************************************
  */
/* Header */


/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/

/* Private variables----------------------------------------------------------*/
static void Timer6_Start_IT(void);                                      //定时器6以中断模式启动

/* Public variables-----------------------------------------------------------*/
 
Timer6_t Timer6 = 
{
    0,                      //uint16_t volatile usMCU_Run_Timer;          //系统运行定时器
    0,                      //uint16_t volatile usTHS_Measure_Timeout;    //sht30温湿度传感器定时器
    0,                      //uint16_t volatile usCyl_Lock_Timer;         //上锁延时
    0,                      //uint16_t volatile usCyl_Clamp_Timer;        //夹紧延时
    0,                      //uint16_t volatile usCyl_Lift_Timer;         //提升延时
    0,                      //uint16_t volatile usCyl_Rotate_Timer;       //旋转延时
    0,                      //uint16_t volatile usCyl_Door_Timer;         //开关门延时
    0,                      //uint16_t volatile usFlowSensor_Timer;       //冷却液流量器延时
    0,                      //uint16_t volatile usCyl_Drain_Timer;        //泄压阀延时
    0,                      //uint16_t volatile usCyl_Prechg_Timer;       //预加压阀延时
    0,                      //uint16_t volatile usPrs_Prechg_Timer;       //预加压流程定时器
    0,                      //uint32_t volatile ulPrs_Drain_Timer;        //泄压流程定时器
    0,                      //uint16_t volatile usPSZero_Timer;           //压力传感器调零定时器
    0,                      //uint16_t volatile usPrs_DrainAfter_Timer;   //泄压流程异常情况的定时器
    0,                      //uint16_t volatile usPrs_Clean_Timer;        //清洗流程中打开泄压阀延时
    0,                      //uint32_t volatile ulPrs_Heat_Timer;         //单次总加热时间定时器
    0,                      //uint16_t volatile usPre_ChgTreat_Timer;     //预加压指令定时器
    0,                      //uint16_t volatile usPre_ChgTreat_Timer2;    //预加压指令定时器2
    Timer6_Start_IT         //void (*Timer6_Start_IT)();                  //定时器6以中断模式启动
    
};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   Timer6_Start_IT
    * @brief  定时器6以中断模式启动
    * @param  None
    * @retval None      
*/
static void Timer6_Start_IT(void)
{
  HAL_TIM_Base_Start_IT(&htim6);                                        //启动定时器6
    
}



/********************************************************
  End Of File
********************************************************/
