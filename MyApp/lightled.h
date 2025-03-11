/* Header */
/**
  ******************************************************************************
  * @file           : lightled.h
  * @brief          : lightled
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
  
  *WS2811芯片数据位宽24bits，数据发送速度800K(bps),芯片内部的数据锁存器根据接收到的24bit数据，在OUTR\OUTG\OUTB控制端产生不同的占空比控制信号，等待
  *                 DIN端输入RESET信号时，所有芯片同步将接收到的数据送到各个段，芯片将在该信号结束后重新接收的数据，在接收完开始的24bit数据后
  *                 ，通过DO口转发数据，芯片在没有接收到RESET码前，OUTR\OUTG\OUTB管脚原输出保持不变，当接收到280us以上的低电平RESET码后，芯片
  *                 将刚才接收到的24bit PWM数据脉宽输出到OUTR\OUTG\OUTB引脚上。
  *                 定时器TIM4在CubeMX的设置：
  *                 1、TIM4预分频设置为0，
  *                 2、向上计数
  *                 3、自动重装载值设置为89（1/72M=13.89ns,90*13.89=1250.1ns~1.25us~800kHz）
  *                 4、内部时钟分频因子Internal Clock Division(CKD):No Division 不分频
  *                 5、自动重装载Disable
  *                 6、模式PWM mode 1(在PWM1模式下，无论是向上计数还是向下计数，TIMx_CNT<TIMx_CCR1时通道为有效电平)
  *                 7、其它：Slave Mode:Disable;Trigger Source:Disable;Clock Source:Internal Clock;Channel1:Disable;Channel2:Disable;Channel3:PWM Generation CH3;Channel4:Disable;
  *                         Combined Channels:Disable;Use ETR as Cleaning Source:Cancel;XOR activation:Cancel;One Pulse Mode:Cancel;
  *                         Master/Slave Mode:Disable;Trigger Event Selection:Reset;Pulse() 16 bits value :0;Output compare preload:Enable;Fast Mode:Disable;Ch Polarity:High (有效电平为高)
  *                 8、NVIC Settings: DMA1 channel5 global interrupt :Enable (DMA发送完毕后会产生中断并调用中断回调函数-HAL_DMA_IRQHandler(&hdma_tim4_ch3),这函数位于stm32f1xx_it.c的DMA1_Channel5_IRQHandler函数下，在其后必须关闭DMA(HAL_TIM_PWM_Stop_DMA(&htim4,TIM_CHANNEL_3);)，否则会多一个脉冲)
  *                 传输完成后中断回调过程如下：DMA1_Channel5_IRQHandler → HAL_DMA_IRQHandler → TIM_DMA_PulseCplt → HAL_TIM_PWM_PulseFinishedCallback（如果在这里关闭会在脉冲之前多一个脉冲）
  *                 void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim);每次PWM输出完成之后调用这个函数，在中断里面我们需要调用HAL_TIM_PWM_Stop_DMA(TIM_HandleTypeDef *htim, uint32_t Channel)停止DMA传输，否则它不会自己停止的。
  *                 
  *                 DMA在CubeMX的设置：
  *                 1、DMA Request:TIM4_CH3;Channel:DMA1 Channel5;Direction:Memory To Peripheral;Priority:Low;
  *                 2、Mode:Circular;
  *                 3、Increment Address:Memory;
  *                 4、Peripheral Data Width:Word;
  *                 5、Memory Data Width:Word
  *                 
  ****************************************************************************
  */
/* Header */
#ifndef __LIGHTLED_H__
#define __LIGHTLED_H__

#include "myapp.h"
#define ligBIT_H   ((uint8_t)65)                                //1码 (高580ns~1000ns 低220ns~420ns )比较值为65*13.89=902.85ns 903ns (pwm mode 1 当CNT<90 为有效电平(极性为高)，即高电平有效时间为903ns;580ns< <1000ns ,低电平有效时间1250-903=347ns;220ns< <420ns)
#define ligBIT_L   ((uint8_t)24)                                //0码 (高220ns~380ns  低580ns~1000ns)比较值24*13.89=333.36ns 333ns  (pwm mode 1 当CNT<90 为有效电平(极性为高)，即高电平有效时间333ns;220ns< <380ns,低电平有效时间1250-333=917ns;580ns< <1000ns)
#define ligBIT_N   ((uint8_t)24)                                //单组数据位宽
#define ligBIT_NS  ((uint8_t)3)                                 //3组（最小1组，最大255组）
#define ligBIT_R   ((uint16_t)276)                              //RESET码 >280us/1.25us=224,取276
#define ligNUM     ((uint16_t)(ligBIT_N*ligBIT_NS+ligBIT_R ))   //整个数据长度包括ligBIT_N*ligBIT_NS所有灯组数据长度+276 RESET码
//定义枚举类型

//定义结构体类型


typedef struct
{
    uint32_t usLed_buffer[ligNUM];          //定义为uint32_t，与DMA传输格式Word保持一致
    uint8_t ucColor;                        //0-red;1-green;2-blue
    ubool_t ubRedTreat;                     //开红灯指令 需要处理
    ubool_t ubGreenTreat;                   //开绿灯指令 需要处理
    ubool_t ubBlueTreat;                    //开蓝灯指令 需要处理
    void(*RGB)(uint8_t,uint8_t,uint8_t);    //显示灯
    void(*Off)(void);                       //关闭灯
}LightLed_t;
/* extern variables-----------------------------------------------------------*/
extern LightLed_t  LightLed;
/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
