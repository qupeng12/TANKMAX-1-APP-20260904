#include "myapp.h"

static void WavePowerOn(void);                        //打开微波电源
static void WavePowerOff(void);                       //关闭微波电源
/* Public variables-----------------------------------------------------------*/

SldRelay_t  SldRelay =
{
    WavePowerOn,    //void (*WavePowerOn)(void);          //打开微波电源
    WavePowerOff    //void (*WavePowerOff)(void);         //关闭微波电源
};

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
