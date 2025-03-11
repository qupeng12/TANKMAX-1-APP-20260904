/* Header */
/**
  ******************************************************************************
  * @file           : sldrelay.c
  * @brief          : sldrelay
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制固态继电器
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/

static void WavePowerOn(void);                        //打开微波电源
static void WavePowerOff(void);                       //关闭微波电源
/* Public variables-----------------------------------------------------------*/

SldRelay_t  SldRelay = 
{
    FALSE,          //ubool_t ubWavePowerOnTreat;         //打开微波电源指令 需要处理
    FALSE,          //ubool_t ubWavePowerOffTreat;        //关闭微波电源指令  需要处理
    WavePowerOn,    //void (*WavePowerOn)(void);          //打开微波电源
    WavePowerOff    //void (*WavePowerOff)(void);         //关闭微波电源

};

/* Private function prototypes------------------------------------------------*/     


/*
    * @name   WavePowerOn
    * @brief  打开微波电源
    * @param  None 
    * @retval None      
*/
static void WavePowerOn(void)
{
    COM_WAVE_ON();

}

/*
    * @name   WavePowerOff
    * @brief  关闭微波电源
    * @param  None 
    * @retval None      
*/
static void WavePowerOff(void)
{

    COM_WAVE_OFF();

}

/********************************************************
  End Of File
********************************************************/
