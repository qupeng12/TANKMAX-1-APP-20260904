/* Header */
/**
  ******************************************************************************
  * @file           : flowsensor.h
  * @brief          : flowsensor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :监控冷却液流量传感器
  ******************************************************************************
  *高级定时器-除具备通用定时器所有的功能外，还具备带死区控制的互补信号输出、刹车输入等功能,一般用于电机控制等
  *  TIM1-无
  *  TIM8-无
  *通用定时器-除可用作定时功能外还具有多路独立通道，可用于输入输出捕获
  *  TIM2-用于统计冷却液流量传感器脉冲数
  *  TIM3-用于输出PWM波（给微波电源输出PWM调整微波功率）
  *  TIM4-用于输出PWM波（给LED指示灯）
  *  TIM5-SYS
  *基本定时器-没有输入输出通道，常用作时基，即定时功能
  *  TIM6-硬件定时器用
  *  TIM7-用于统计CPU运行情况CPU_RunInfo
  ********************************************************************************
  *通用定时器TIM2/TIM3/TIM4/TIM5主要特性：
  *1、16位递增、递减、中心对齐计数器（计数值：0~65535）{基本定时器只有递增}
  *2、16位预分频器(分频系数：1~65536);实际预分频系数=PSC+1(这是为什么我们设置预分频系数的时候通常要减1)
  *3、可用于触发DAC、ADC（基础定时器只有DAC）
  *4、在更新事件（计数器溢出）时，可触发事件、输入捕获、输出比较、 产生中断 或 DMA 请求
  *5、4个独立通道，可用于 输入捕获、输出比较、输出PWM、单脉冲模式
  *6、使用外部信号控制定时器且可实现多个定时器互连的同步电路，支持编码器和霍尔传感器电路等（电机应用相关）
  *7、通用定时器的时钟源有以下四种：
  *a、内部时钟（CK_INT）,来自外设总线APB提供的时钟（72MHz）
  *b、外部时钟模式1：外部输入引脚（TIx）,来至定时器通道1或通道2引脚的信号(TI1_ED：双边沿检测，TI1FP1:通道1单边沿检测，TI2FP2:通道2单边沿检测)
  *c、外部时钟模式2：外部触发输入（ETR），来至可以复用为TIMx_ETR的IO引脚(ETR1)
  *d、内部触发输入（ITRx）,用于与芯片内部其它通用/高级定时器级联{ITR0\IRT1\IRT2\IRT3}
  *
  *通用定时器TIM2，通过GPIO引脚PA0进行输入捕获来读取水流量计的脉冲数量，TIM2_CH1，通道1，电路是低电平有效，故需要检测下降沿（反相）
  *配置从模式：外部时钟模式1，触发选择TI1FP1即通道1、上升沿触发、不分频(来一个上升沿就会产生一次捕获事件)、不滤波(不分频，不滤波,那么默认使用时钟源频率即72MHz)
  *配置步骤如下：
  *1.配置定时器基础工作参数：  HAL_TIM_IC_Init()[操作的主要寄存器：CR1、ARR、PSC；功能：初始化定时器的基本参数]
  *2.定时器输入捕获MSP初始化：    HAL_TIM_IC_MspInit()配置NVIC、CLOCK、GPIO等[操作的主要寄存器：无；功能：存放NVIC、CLOCK、GPIO相关代码]
  *3.配置定时器从模式等：        HAL_TIM_SlaveConfigSynchro()[操作的主要寄存器：CCMRx、CCER；功能：配置通道映射、捕获边沿、分频系数、滤波等]
  *4.使能输入捕获并启动计数器：     HAL_TIM_IC_Start()[]
  *5.获取计数器的值：      __HAL_TIM_GET_COUNTER()[读取计数器的值]
  *6.设置计数器的值：      __HAL_TIM_SET_COUNTER()[设定计数器的值]
  *第1~第3 为cubeMX自动生成的配置代码（main.c里面的 MX_TIM2_Init();）
  *第4 写在本文件的Init内
  *第5和第6 写在本驱动文件中
  *
  *CubeMX配置：
  *Slave Mode:External Clock Mode 1
  *Trigger Source:TI1FP1
  *Couter Setting-Prescaler:0
  *Couter Setting-Counter Mode:Up
  *Couter Setting-Counter Period:65535
  *Couter Setting-Internal Clock Division:No Division
  *Couter Setting-auto-reload preload:Disable
  *Couter Setting-Slave Mode Controller:ETR mode 1 (上升+1，下降再+1)
  *Trigger Output Parameters-Master/Slave Mode:Enable
  *Trigger Output Parameters-Trigger Event Selection:Enable
  *Trigger-Trigger Polarity:Falling Edge
  *Trigger-Trigger Filter:0
  *NVIC不启用
  ******************************************************************************
  */
/* Header */
#ifndef __FLOWSENSOR_H__
#define __FLOWSENSOR_H__

#include "myapp.h"

//宏定义
//以下两个宏定义已经被FlowSensor.ucCoolingHL及FlowSensor.ucCoolingLL取代 20240710
//#define floFSHL          ((uint8_t)60)           //High Limit0.93 0.9(54) 1.0(60) 2.0(120)
//#define floFSLL          ((uint8_t)18)           //Low Limit  0.3(18) 0.5(30) 0.6(36)
#define floFRC           (60.0f)                   //计数器统计2s钟的脉冲(上+1下再+1)数量令x，那么流量L/Min=(x/2*30)/900=x/60故转换参数设置为60{流量计900个脉冲等于1L}
#define floNUM           ((uint8_t)10)             //连续达成次数设定
//定义枚举类型


//定义结构体类型
typedef struct
{
    ubool_t ubDone;             //获取计数值成功的标志
    uint8_t ucFlowRateValue;    //流量中间数值
    float fFlowRate;            //流量真实值
    uint8_t ucFlowRate;         //流量真实值*10后取整数部分
    uint8_t ucCoolingHL;        //冷却流量上限，单位除以10L/Min(初始值9，0.9L/Min)
    uint8_t ucCoolingLL;        //冷却流量下限，单位除以10L/Min(初始值3，0.3L/Min)
    ubool_t ubErr;              //FALSE-无故障 TRUE-故障
    ubool_t ubOverTreat;        //流量过大故障 需要处理
    ubool_t ubLowTreat;         //流量不足故障 需要处理
    ubool_t ubCoolingHLTreat;   //冷却流量上限设定指令 需要处理
    ubool_t ubCoolingLLTreat;   //冷却流量下限设定指令 需要处理
    uint8_t ucNumLow;           //流量不足计数器,用于屏蔽信号干扰
    uint8_t ucNumOver;          //流量过大计数器,用于屏蔽信号干扰
    uint8_t ucNum2Low;          //流量不足计数器2，用于屏蔽连续多次报警
    uint8_t ucNum2Over;         //流量过大计数器2，用于屏蔽连续多次报警
    void (*Init)(void);         //初始化
    void (*FlowChk)(void);      //检测流量状态
  
} FlowSensor_t;

/* extern variables-----------------------------------------------------------*/
extern FlowSensor_t  FlowSensor;

/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
