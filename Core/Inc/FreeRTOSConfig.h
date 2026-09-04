/* USER CODE BEGIN Header */
/*
 * FreeRTOS Kernel V10.0.1
 * Copyright (C) 2017 Amazon.com, Inc. or its affiliates.  All Rights Reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 * http://www.FreeRTOS.org
 * http://aws.amazon.com/freertos
 *
 * 1 tab == 4 spaces!
 */
 /* USER CODE END Header */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/*-----------------------------------------------------------
 * Application specific definitions.
 *
 * These definitions should be adjusted for your particular hardware and
 * application requirements.
 *
 * These parameters and more are described within the 'configuration' section of the
 * FreeRTOS API documentation available on the FreeRTOS.org web site.
 *
 * See http://www.freertos.org/a00110.html
 *----------------------------------------------------------*/

 /* USER CODE BEGIN Includes */
 /* Section where include file can be added */
 /* USER CODE END Includes */

 /* Ensure definitions are only used by the compiler, and not by the assembler. */
#if defined(__ICCARM__) || defined(__CC_ARM) || defined(__GNUC__)
#include <stdint.h>
extern uint32_t SystemCoreClock;
#endif
#define configUSE_PREEMPTION                     1    // 1开启抢占式调度，高优先级任务可抢占，工业控制必开
#define configSUPPORT_STATIC_ALLOCATION          1    // 支持静态创建任务/队列，内存由用户数组提供
#define configSUPPORT_DYNAMIC_ALLOCATION         1    // 支持动态创建，从RTOS堆申请内存
#define configUSE_IDLE_HOOK                      0    // 关闭空闲任务钩子
#define configUSE_TICK_HOOK                      0    // 关闭系统节拍钩子
#define configCPU_CLOCK_HZ                       ( SystemCoreClock ) // MCU内核时钟
#define configTICK_RATE_HZ                       ((TickType_t)1000)  // 系统节拍1000Hz，1ms一个tick
#define configMAX_PRIORITIES                     ( 7 )   // 最大优先级数，可用0~6，共7级
#define configMINIMAL_STACK_SIZE                 ((uint16_t)128)   // 空闲任务栈大小，单位word
#define configTOTAL_HEAP_SIZE                    ((size_t)20480)   // RTOS总堆大小20KB
#define configMAX_TASK_NAME_LEN                  ( 30 )   // 任务名最大字符长度
#define configUSE_16_BIT_TICKS                   0       // 使用32位节拍计数器，防止计时溢出
#define configUSE_MUTEXES                        1       // 开启互斥锁，多任务共享资源保护
#define configQUEUE_REGISTRY_SIZE                8       // 调试用队列注册表数量
#define configUSE_PORT_OPTIMISED_TASK_SELECTION  1       // 硬件加速任务调度，提升切换速度

/* Co-routine definitions. */
#define configUSE_CO_ROUTINES                    0       // 关闭协程，现代RTOS用任务，不用协程
#define configMAX_CO_ROUTINE_PRIORITIES          ( 2 )   // 协程最大优先级，关闭协程此宏无效

/* Software timer definitions. */
#define configUSE_TIMERS                         1       // 开启FreeRTOS软件定时器功能
#define configTIMER_TASK_PRIORITY                ( 5 )   // 软件定时器服务任务优先级5
#define configTIMER_QUEUE_LENGTH                 10      // 定时器命令队列长度，最多缓存10条定时器命令
#define configTIMER_TASK_STACK_DEPTH             256     // 定时器任务栈深度，单位word(32位MCU 1word=4字节)

/* Set the following definitions to 1 to include the API function, or zero
to exclude the API function. */
#define INCLUDE_vTaskPrioritySet            1   // 允许动态修改任务优先级
#define INCLUDE_uxTaskPriorityGet           1   // 允许获取任务当前优先级
#define INCLUDE_vTaskDelete                 1   // 允许删除任务
#define INCLUDE_vTaskCleanUpResources       0   // 关闭任务资源自动清理
#define INCLUDE_vTaskSuspend                1   // 支持任务挂起/恢复
#define INCLUDE_vTaskDelayUntil             0   // ?关闭固定周期延时函数vTaskDelayUntil
#define INCLUDE_vTaskDelay                  1   // 支持相对延时vTaskDelay()
#define INCLUDE_xTaskGetSchedulerState      1   // 获取调度器运行状态
#define INCLUDE_xTimerPendFunctionCall      1   // 支持软件定时器异步回调函数

/* Cortex-M specific definitions. */
#ifdef __NVIC_PRIO_BITS
 /* __BVIC_PRIO_BITS will be specified when CMSIS is being used. */
#define configPRIO_BITS         __NVIC_PRIO_BITS
#else
#define configPRIO_BITS         4   
#endif

/* The lowest interrupt priority that can be used in a call to a "set priority"
function. */
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY   15   // 库层面，最低中断优先级(4bit，0~15)

/* The highest interrupt priority that can be used by any interrupt service
routine that makes calls to interrupt safe FreeRTOS API functions.  DO NOT CALL
INTERRUPT SAFE FREERTOS API FUNCTIONS FROM ANY INTERRUPT THAT HAS A HIGHER
PRIORITY THAN THIS! (higher priorities are lower numeric values. */
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5   // 可以调用FreeRTOS ISR版API的最高硬件中断优先级

/* Interrupt priorities used by the kernel port layer itself.  These are generic
to all Cortex-M ports, and do not rely on any particular library functions. */
/* RTOS内核自身滴答、PendSV中断优先级；由库最低中断优先级移位计算得到 */
#define configKERNEL_INTERRUPT_PRIORITY 		( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )
/* !!!! configMAX_SYSCALL_INTERRUPT_PRIORITY must not be set to zero !!!!
See http://www.FreeRTOS.org/RTOS-Cortex-M3-M4.html. */
/* 将库逻辑优先级移位，转换成NVIC寄存器实际写入值；高于此硬件优先级的中断禁止调用FreeRTOS的*FromISR API */
#define configMAX_SYSCALL_INTERRUPT_PRIORITY 	( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )

/* Normal assert() semantics without relying on the provision of an assert.h
header file. */
/* USER CODE BEGIN 1 */
#define configASSERT( x ) if ((x) == 0) {taskDISABLE_INTERRUPTS(); for( ;; );}
/* USER CODE END 1 */

/* Definitions that map the FreeRTOS port interrupt handlers to their CMSIS
standard names. */
#define vPortSVCHandler    SVC_Handler
#define xPortPendSVHandler PendSV_Handler

/* IMPORTANT: This define is commented when used with STM32Cube firmware, when the timebase source is SysTick,
              to prevent overwriting SysTick_Handler defined within STM32Cube HAL */

#define xPortSysTickHandler SysTick_Handler

              /* USER CODE BEGIN Defines */
              /* Section where parameter definitions can be added (for instance, to override default ones in FreeRTOS.h) */
              /* USER CODE END Defines */

#endif /* FREERTOS_CONFIG_H */
