/* Header */
/**
  ******************************************************************************
  * @file           : led.c
  * @brief          : led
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
static void On(LED_enum_t);
static void Off(LED_enum_t);
static void Flip(LED_enum_t);
/* Public variables-----------------------------------------------------------*/
 
LED_t LED = 
{
    On,
    Off,
    Flip
};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   On
    * @brief  LED显示
    * @param  Num -> 编号
    * @retval None      
*/
static void On(LED_enum_t LED_Num)
{
    //条件选择语句
    switch(LED_Num)
    {
        case LED0: HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET); break;
        case LED1: HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_RESET); break;
//      case LED2: HAL_GPIO_WritePin(LED2_GPIO_Port,LED2_Pin,GPIO_PIN_RESET); break;
    }
}



/*
    * @name   Off
    * @brief  LED关闭
    * @param  Num -> 编号
    * @retval None      
*/
void Off(LED_enum_t LED_Num)
{
    //条件选择语句
    switch(LED_Num)
    {
        case LED0: HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET); break;
        case LED1: HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_SET); break;
//      case LED2: HAL_GPIO_WritePin(LED2_GPIO_Port,LED2_Pin,GPIO_PIN_SET); break;
    }
}

/*
    * @name   Flip
    * @brief  LED取反
    * @param  Num -> 编号
    * @retval None      
*/
void Flip(LED_enum_t LED_Num)
{
    //条件选择语句
    switch(LED_Num)
    {
        case LED0: HAL_GPIO_TogglePin(LED0_GPIO_Port,LED0_Pin); break;
        case LED1: HAL_GPIO_TogglePin(LED1_GPIO_Port,LED1_Pin); break;
//      case LED2: HAL_GPIO_TogglePin(LED2_GPIO_Port,LED2_Pin); break;
    }
}
/********************************************************
  End Of File
********************************************************/
