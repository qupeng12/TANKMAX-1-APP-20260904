/* Header */
/**
  ******************************************************************************
  * @file           : fancooling.c
  * @brief          : fancooling
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2025.05
  * @note           :控制罐盖冷却电机
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static void CoolingOn(void);                        //打开罐盖冷却电机
static void CoolingOff(void);                       //关闭罐盖冷却电机
/* Public variables-----------------------------------------------------------*/
FanCooling_t  FanCooling = 
{
    FALSE,      //ubool_t ubCoolingOnTreat;           //打开罐盖冷却电机指令 需要处理
    FALSE,      //ubool_t ubCoolingOffTreat;          //关闭罐盖冷却电机指令 需要处理
    CoolingOn,  //void (*CoolingOn)(void);            //打开罐盖冷却电机
    CoolingOff  //void (*CoolingOff)(void);           //关闭罐盖冷却电机
};

/* Private function prototypes------------------------------------------------*/      



/*
    * @name   CoolingOn
    * @brief  打开罐盖冷却电机
    * @param  None 
    * @retval None      
*/
static void CoolingOn(void)
{
    COM_COOLING_ON();

}

/*
    * @name   CoolingOff
    * @brief  关闭罐盖冷却电机
    * @param  None 
    * @retval None      
*/
static void CoolingOff(void)
{

    COM_COOLING_OFF();

}
/********************************************************
  End Of File
********************************************************/
