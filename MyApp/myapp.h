/* Header */
/**
  ******************************************************************************
  * @file           : myapp.h
  * @brief          : myapp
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
#ifndef __MYAPP_H__
#define __MYAPP_H__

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
#endif
/********************************************************
  End Of File
********************************************************/
