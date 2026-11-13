/* Header */
/**
  ******************************************************************************
  * @file           : myinit.c
  * @brief          : myinit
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
static void Peripheral_Set(void);

/* Public variables-----------------------------------------------------------*/
MyInit_t MyInit =
{
    Peripheral_Set
};

/* Private function prototypes------------------------------------------------*/
void DWT_Delay_Init(void) {
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void DWT_Delay_us(uint32_t us) {
    uint32_t start = DWT->CYCCNT;
    uint32_t cycles = us * (SystemCoreClock / 1000000);
    while((DWT->CYCCNT - start) < cycles);
}
/*
    * @name   Peripheral_Set
    * @brief  外设设置
    * @param  None
    * @retval None
*/
static void Peripheral_Set()
{
    DWT_Delay_Init();           //初始化DWT_Delay函数
    Timer6.Timer6_Start_IT();   //启动硬件定时器
    HMI.Init();                 //HMI初始化
    TPSensor.Init();            //温压传感器初始化
    Magnetron.Init();           //磁控管初始化
    FlowSensor.Init();          //流量传感器初始化
    LightLed.RGB(0, 0, 255);    //蓝色
    AT24.Init();                //AT24 EEPROM芯片初始化
    HAL_TIM_Base_Start_IT(&htim7);  //启动定时器7中断
    DWT_Delay_us(100000);           //延时100ms
    Buz_Start();   // 响
    DWT_Delay_us(200000);
    Buz_Stop();    // 停
}

/********************************************************
  End Of File
********************************************************/
