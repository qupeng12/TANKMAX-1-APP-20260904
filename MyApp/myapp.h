/* Header */
/**
  ******************************************************************************
  * @file           : myapp.h
  * @brief          : myapp
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :qu.
  * @Date           :2023.06
  * @note
  *
  *
  ******************************************************************************
  */
  /* Header */
#ifndef __MYAPP_H__
#define __MYAPP_H__

//CPU运行时间-在freertos.c中，声明外部变量ulCPU_RunTime（如不需要注释以下一行）
//extern uint32_t ulCPU_RunTime;                    //main.c里面定义了CPU的运行时间变量

//定义事件组用于独立看门够监控每个任务 (HMI PRS这两个任务无法监控，因为时间太长)

#define BIT_EMSTOPTASK01_EVENT      (EventBits_t)(0x0001 << 0) //设置事件掩码位1
#define BIT_TPMTASK02_EVENT         (EventBits_t)(0x0001 << 1) //设置事件掩码位2
#define BIT_CHKTASK03_EVENT         (EventBits_t)(0x0001 << 2) //设置事件掩码位3
#define BIT_HEATTASK04_EVENT        (EventBits_t)(0x0001 << 3) //设置事件掩码位4
#define BIT_STATASK05_EVENT         (EventBits_t)(0x0001 << 4) //设置事件掩码位5
#define BIT_FTHTASK06_EVENT         (EventBits_t)(0x0001 << 5) //设置事件掩码位6
#define BIT_MOVETASK07_EVENT        (EventBits_t)(0x0001 << 6) //设置事件掩码位7
#define BIT_LED0TASK08_EVENT        (EventBits_t)(0x0001 << 7) //设置事件掩码位8
#define BIT_DEVTASK09_EVENT         (EventBits_t)(0x0001 << 8) //设置事件掩码位9
#define BIT_LIGHTTASK10_EVENT       (EventBits_t)(0x0001 << 9) //设置事件掩码位10
#define BIT_TASKALL_EVENT           (BIT_EMSTOPTASK01_EVENT | BIT_CHKTASK03_EVENT | BIT_HEATTASK04_EVENT | BIT_STATASK05_EVENT | BIT_FTHTASK06_EVENT | BIT_LED0TASK08_EVENT | BIT_LIGHTTASK10_EVENT)
#define BIT_TPM_EVENT               (EventBits_t)(0x0001 << 0) 
#define BIT_HEAT_EVENT              (EventBits_t)(0x0001 << 1)
#define BIT_TPH_EVENT               (BIT_TPM_EVENT | BIT_HEAT_EVENT)
#define BIT_BUT_CLK_EVENT               (EventBits_t)(0x0001 << 0) 
#define BIT_BUT_DCLK_EVENT              (EventBits_t)(0x0001 << 1)
#define BIT_BUT_LCLK_EVENT              (EventBits_t)(0x0001 << 2)

/* Includes ------------------------------------------------------------------*/
//以下CubeMX初始化相关
#include "main.h"
#include "dma.h"
#include "iwdg.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "adc.h"
#include "math.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"
//以下三个用于FREERTOS相关
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"

//以下用于用于自定义程序相关
#include "public.h"
#include "myinit.h"
#include "callback.h"
#include "led.h"
#include "timer6.h"
#include "i2cth.h"
#include "thsensor.h"
#include "i2cat.h"
#include "at24.h"
#include "tpsensor.h"
#include "magnetron.h"
#include "hmi.h"
//#include "prechg.h"     //2.0版本 预加压-电磁阀
#include "cylprechg.h"  //2.1版本 预加压-气缸
#include "cyllift.h"
#include "cylclamp.h"
#include "cylrotate.h"
#include "cyllock.h"
#include "cyldrain.h"
#include "cyldoor.h"
#include "sldrelay.h"
#include "airpress.h"
#include "flowsensor.h"
#include "fanexhaust.h"
#include "tnkblow.h"
#include "emstop.h"
#include "isensor.h"
#include "lightled.h"
#include "flash.h"
#include "myiwdg.h"
#include "fancooling.h"

#include "key.h"
#include "bsp_buz.h"
#endif
/********************************************************
  End Of File
********************************************************/
