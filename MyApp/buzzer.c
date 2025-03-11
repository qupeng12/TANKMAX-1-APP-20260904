  /* Header */
/**
  ******************************************************************************
  * @file           : buzzer.c
  * @brief          : buzzer
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           
  *                 
  *                 
  ******************************************************************************
  */
/* Header */


/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/

/* Private variables----------------------------------------------------------*/
static void Buzzer_ON(void);
static void Buzzer_OFF(void);
/* Public variables-----------------------------------------------------------*/
Buzzer_t Buzzer = 
{
    OFF_Status,
    Buzzer_ON,
    Buzzer_OFF
};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   Buzzer_ON
    * @brief  打开蜂鸣器
    * @param  None
    * @retval None      
*/
static void Buzzer_ON(void)
{
    Buzzer.Status=ON_Status;
    HAL_TIM_PWM_Start(&htim4,TIM_CHANNEL_3);                              //启动PWM定时器
}


/*
    * @name   Buzzer_OFF
    * @brief  关闭蜂鸣器
    * @param  None
    * @retval None      
*/
static void Buzzer_OFF(void)
{
    Buzzer.Status=OFF_Status;
    HAL_TIM_PWM_Stop(&htim4,TIM_CHANNEL_3);                              //关闭PWM定时器
}


/********************************************************
  End Of File
********************************************************/
