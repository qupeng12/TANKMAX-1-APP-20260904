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
**/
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
    void(*RGB)(uint8_t, uint8_t, uint8_t);    //显示灯
    void(*Off)(void);                       //关闭灯
}LightLed_t;
/* extern variables-----------------------------------------------------------*/
extern LightLed_t  LightLed;
/* extern function prototypes-------------------------------------------------*/

#endif
/********************************************************
  End Of File
********************************************************/
