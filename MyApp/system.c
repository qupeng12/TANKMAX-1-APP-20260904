/* Header */
/**
  ******************************************************************************
  * @file           : system.c
  * @brief          : system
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
static void Run(void); 
static void Error_Handler(void);
static void Assert_Failed(void);
static void Intx_Disable(void);
static void Intx_Enable(void);
/* Public variables-----------------------------------------------------------*/
System_t System = 
{
    Run,
    Error_Handler,
    Assert_Failed,
    Intx_Enable,
    Intx_Disable
};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   Run
    * @brief  系统运行
    * @param  None
    * @retval None      
*/
static void Run()
{
//    uint8_t i=0;

//    HAL_Delay(1000);	 	
    //0.LED灯闪烁(Timer6的回调函数有LED0的设置)
//    LED.LED_Fun(LED1,LED_Flip);
    //按键检测
//    KEY0.Key_Detect();
//    KEY1.Key_Detect();
//    KEY2.Key_Detect();
    
     //1.串口通讯数据处理
     //HMI.Handler();
    //2.使用NCT175温度传感器测量温度
    
     osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
}

/*
    * @name   Error_Handler
    * @brief  系统错误处理
    * @param  None
    * @retval None      
*/
static void Error_Handler()
{
    /* User can add his own implementation to report the HAL error return state */
}

/*
    * @name   Assert_Failed
    * @brief  函数参数错误处理
    * @param  None
    * @retval None      
*/
static void Assert_Failed()
{
    /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
}

/*
    * @name   Intx_Disable
    * @brief  关闭所有中断(但是不包括fault和NMI中断)
    * @param  无
    * @retval  无
 */
static void Intx_Disable(void)
{
    __ASM volatile("cpsid i");
}

/*
    * @name   Intx_Enable
    * @brief  开启所有中断
    * @param  无
    * @retval  无
 */
static void Intx_Enable(void)
{
    __ASM volatile("cpsie i");
}


/********************************************************
  End Of File
********************************************************/
