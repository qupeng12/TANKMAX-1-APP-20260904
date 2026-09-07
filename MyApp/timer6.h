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
  *基本定时器TIM6/TIM7,主要特性：
  *1、16位递增计数器（计数值：0~65535）{基本定时器不能递减}
  *2、16位预分频器(分频系数：1~65536);实际预分频系数=PSC+1(这是为什么我们设置预分频系数的时候通常要减1)
  *3、可用于触发DAC（当溢出产生后）
  *4、在更新事件（计数器溢出）时，可 产生中断 或 DMA 请求
  *5、基本定时器的时钟源来至内部时钟(RCC的TIMxCLK的内部时钟（CK_INT）)，频率72MHz（经过了/2 和x2的分频系数，最终不变）
  *6、溢出条件：计数器CNT=ARR(自动重载寄存器-影子寄存器：是实际上起作用的寄存器，不可直接访问，实际上它起到一个缓冲的作用)
  *7、溢出后，可以产生  “更新事件-预装载寄存的值加载到对应影子寄存器，同时UG位可产生软件更新事件，”   和   “中断或DMA请求”
  *8、定时器溢出时间计算方法：Tout=(ARR+1)*(PSC+1)/Ft{其中Tout定时器溢出时间，Ft是定时器的时钟源频率（未经过分频的），ARR是自动重装载寄存器的值，PSC是预分频器寄存器的值}
  *公式推导：
  *未经过分频的时钟频率Ft/(PSC+1)就可以得到经过分频后的时钟频率，转换为时间即计一个数需要的时间为频率的倒数（PSC+1）/Ft
  *那么计（ARR+1）个数需要的时间=（ARR+1）*(PSC+1)/Ft
  *举例：假设我们需要设定计一个数的时间是1us（那么PSC需要设置为多少？），即（PSC+1）/Ft=1us=1/1000000s,而基础定时器的时钟源是Ft=72000000，那么PSC+1=Ft/1000000=72000000/100000 故PSC=72000000/1000000-1
  *举例：假设我们需要设定5ms产生一次中断（那么ARR需要设置为多少？），5ms=5000us 那么ARR+1=5000=1000000/200 故ARR=1000000/200-1
  *举例：所以如果我们需要设定5ms产生一次溢出的定时器是，PSC需要设定为72000000/1000000-1，ARR需要设置为1000000/200-1
  *
  *
  *定时器中断配置步骤：
  *1-配置定时器基础工作参数：HAL_TIM_Base_Init();主要寄存器有CR1\ARR\PSC
  *2-定时器基础MSP初始化：HAL_TIM_Base_MspInit();存放配置NVIC、CLOCK、GPIO初始化代码；
  *3-使能更新中断并启动计数器：HAL_TIM_Base_Start_IT()；主要寄存器有DIER\CR1
  *4-设置优先级，使能中断：HAL_NVIC_SetPriority()、HAL_NVIC_EnableIRQ();
  *5-编写中断服务函数：TIMx_IRQHandler()等->HAL_TIM_IRQHandler()；主要寄存器有SR
  *6-编写定时器更新中断回调函数：HAL_TIM_PeriodElapsedCallBack(){启用FreeRTOS后，该函数自动在main.c里面生成了}
  *
  *基本定时器6CubeMX设定（5ms产生一次溢出）：
  *Mode:Activated
  *参数设定：
  *Counter Settings-Prescaler(PSC-26 bits value):72000000/1000000-1（详见举例）
  *Counter Mode:Up（基础定时器只有递增计数）
  *Counter Period(AutoReload Register-16bits value):1000000/200-1（详见举例）
  *auto-reload preload:Enabled（启用缓冲，ARR影子寄存器）
  *Trigger Event Selection:Reset(UG bit from TIMx_EGR)
  *NVIC Setting: TIM6 global interrupt:Enabled Preemption Priority:14 Sub Priority:0
  ******************************************************************************
  */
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
    TIMER_12s= (uint16_t)2400,
    TIMER_15s=(uint16_t)3000,
    TIMER_30s = (uint16_t)6000,
    TIMER_1min=(uint16_t)12000,
    TIMER_2min=(uint16_t)24000,
    TIMER_3min = (uint16_t)36000,
    TIMER_4min=(uint16_t)48000,
    TIMER_5min=(uint16_t)60000,
    TIMER_1hour=(uint32_t)720000,
    TIMER_2hour=(uint32_t)1440000,
    TIMER_3hour=(uint32_t)2160000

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
