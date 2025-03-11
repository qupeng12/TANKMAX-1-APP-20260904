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


/*
	* @name   Peripheral_Set
	* @brief  外设设置
	* @param  None
	* @retval None      
*/
static void Peripheral_Set()
{

    Log_printf(TMPry.ubLogFun,"*****************TANK-MAX-APP*****************\r\n");

    Timer6.Timer6_Start_IT();                                           //启动硬件定时器
    //1-CPU运行时间-启动定时器7用于统计CPU运行时间(不需要注释以下一行)
    //HAL_TIM_Base_Start_IT(&htim7);                                    //启动定时器7,50us（20kHZ）中断一次用于统计CPU运行时间
    //HMI初始化
    HMI.Init();
    //温压传感器初始化
    TPSensor.Init();
    //磁控管初始化
    Magnetron.Init();
    //打开低压气源总开关(开机不自动上气，待上位机按下复位按钮后，再上气) 
    //AirPres.AirPresOn();
    //流量传感器初始化
    FlowSensor.Init();
    //状态指示灯显示蓝色
    LightLed.RGB(0,0,255);//蓝色检修
    //AT24 EEPROM芯片初始化
    AT24.Init();
}

/********************************************************
  End Of File
********************************************************/
