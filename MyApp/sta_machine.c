/* Header */
/**
  ******************************************************************************
  * @file           : sta_machine.c
  * @brief          : sta_machine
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
static void STA1_Fun(void);
static void STA2_Fun(void);
static void STA3_Fun(void);
static void STA4_Fun(void);
static void STA5_Fun(void);

/* Public variables-----------------------------------------------------------*/
 
STA_Machine_t STA_Machine = 
{
    STA1,                                                   //默认状态为STA1
    STA1_Fun,
    STA2_Fun,
    STA3_Fun,
    STA4_Fun,
    STA5_Fun   
};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   STA1_Fun
    * @brief  STA1功能函数,LED0亮
    * @param  None
    * @retval None      
*/
static void STA1_Fun(void)
{
    HAL_Delay(1000);
    LED.On(LED0);
    STA_Machine.unSTA_Machine_status=STA2;                      //切换状态机到STA2
    
}


/*
    * @name   STA2_Fun
    * @brief  STA2功能函数,LED0灭
    * @param  None
    * @retval None      
*/
static void STA2_Fun(void)
{
    HAL_Delay(1000);
    LED.Off(LED0);
    STA_Machine.unSTA_Machine_status=STA3;                      //切换状态机到STA3    
}
/*
    * @name   STA3_Fun
    * @brief  STA3功能函数,LED0闪烁6次
    * @param  None
    * @retval None      
*/
static void STA3_Fun(void)
{
    HAL_Delay(500);
    LED.Flip(LED0);
    HAL_Delay(500);
    LED.Flip(LED0);
    HAL_Delay(500);
    LED.Flip(LED0);
    HAL_Delay(500);
    LED.Flip(LED0);
    HAL_Delay(500);
    LED.Flip(LED0);
    HAL_Delay(500);
    LED.Flip(LED0);
    STA_Machine.unSTA_Machine_status=STA4;                      //切换状态机到STA4
}
/*
    * @name   STA4_Fun
    * @brief  STA4功能函数,LED0急速闪烁6次
    * @param  None
    * @retval None      
*/
static void STA4_Fun(void)
{
    HAL_Delay(500);
    LED.Flip(LED0);
    HAL_Delay(100);
    LED.Flip(LED0);
    HAL_Delay(100);
    LED.Flip(LED0);
    HAL_Delay(100);
    LED.Flip(LED0);
    HAL_Delay(100);
    LED.Flip(LED0);
    HAL_Delay(100);
    LED.Flip(LED0);
    STA_Machine.unSTA_Machine_status=STA5;                      //切换状态机到STA5    
}
/*
    * @name   STA5_Fun
    * @brief  STA5功能函数,LED0灭
    * @param  None
    * @retval None      
*/
static void STA5_Fun(void)
{
    HAL_Delay(500);
    LED.Off(LED0);  
    STA_Machine.unSTA_Machine_status=STA1;                      //切换状态机到STA1    
}
/********************************************************
  End Of File
********************************************************/
