/* Header */
/**
  ******************************************************************************
  * @file           : key.c
  * @brief          : key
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

#if 0
/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/

/* Private variables----------------------------------------------------------*/
static void KEY0_Detect(void);
static void KEY1_Detect(void);
static void KEY2_Detect(void);
/* Public variables-----------------------------------------------------------*/
 
KEY_t KEY0 = 
{
    FALSE,
    FALSE,
    FALSE,
    KEY0_Detect,
};

KEY_t KEY1 = 
{
    FALSE,
    FALSE,
    FALSE,
    KEY1_Detect,
};
KEY_t KEY2 = 
{
    FALSE,
    FALSE,
    FALSE,
    KEY2_Detect,
};
/* Private function prototypes------------------------------------------------*/      

/*
    * @name   KEY0_Detect
    * @brief  KEY0按键0检测函数
    * @param  None
    * @retval None      
*/
static void KEY0_Detect(void)
{
   uint8_t i=0;
   if(KEY0.KeyFlag==TRUE)                                                                    //如果产生了外部中断
   {      
       KEY0.Click=FALSE;                                                                     //默认为  长按
       KEY0.Press=TRUE; 
        
       for(i=0;i<200;i++)
        {
            HAL_Delay(10);                                                                  //消抖
            //循环一次10ms，共计200次循环，时间为2s
            //在这2s时间段内，只要检测到按键有高电平，即可以设定为   单击
             if(HAL_GPIO_ReadPin(KEY0_GPIO_Port,KEY0_Pin)==GPIO_PIN_SET)                  
             {
                KEY0.Click=TRUE;                                                               
                KEY0.Press=FALSE;
                break; //跳出for循环
             }
        }
        
        if(KEY0.Click==TRUE)                                                                //单击  处理程序
        {
            LED.LED_Fun(LED0,LED_ON);                                                       //LED0亮
            printf("按键0被单击\r\n");        
        
        
        }
        
        if(KEY0.Press==TRUE)                                                                //长按  处理程序
        {
            LED.LED_Fun(LED0,LED_Flip);                                                       //LED0闪烁
            HAL_Delay(300);
            LED.LED_Fun(LED0,LED_Flip);
            HAL_Delay(300);
            LED.LED_Fun(LED0,LED_Flip);
            HAL_Delay(300);
            LED.LED_Fun(LED0,LED_Flip);
            HAL_Delay(300);
            printf("按键0被长按\r\n");        
        
        
        }
        
        KEY0.KeyFlag=FALSE;                                                                 //清除 相关标志
        KEY0.Click=FALSE;
        KEY0.Press=FALSE;
    
   } 
    
}

/*
    * @name   KEY1_Detect
    * @brief  KEY1按键1检测函数
    * @param  None
    * @retval None      
*/
static void KEY1_Detect(void)
{
     uint8_t i=0;
   if(KEY1.KeyFlag==TRUE)                                                                    //如果产生了外部中断
   {      
       KEY1.Click=FALSE;                                                                     //默认为  长按
       KEY1.Press=TRUE; 
        
       for(i=0;i<200;i++)
        {
            HAL_Delay(10);                                                                  //消抖
            //循环一次10ms，共计200次循环，时间为2s
            //在这2s时间段内，只要检测到按键有高电平，即可以设定为   单击
             if(HAL_GPIO_ReadPin(KEY1_GPIO_Port,KEY1_Pin)==GPIO_PIN_SET)                  
             {
                KEY1.Click=TRUE;                                                               
                KEY1.Press=FALSE;
                break; //跳出for循环
             }
            
        }
        
        if(KEY1.Click==TRUE)                                                                //单击  处理程序
        {
            LED.LED_Fun(LED1,LED_ON);                                                       //LED1亮
            printf("按键1被单击\r\n");               
        
        
        }
        
        if(KEY1.Press==TRUE)                                                                //长按  处理程序
        {
            LED.LED_Fun(LED1,LED_Flip);                                                       //LED1闪烁
            HAL_Delay(300);
            LED.LED_Fun(LED1,LED_Flip);
            HAL_Delay(300);
            LED.LED_Fun(LED1,LED_Flip);
            HAL_Delay(300);
            LED.LED_Fun(LED1,LED_Flip);
            HAL_Delay(300);
            printf("按键0被长按\r\n");        
        
                
        
        
        }
        
        KEY1.KeyFlag=FALSE;                                                                 //清除 相关标志
        KEY1.Click=FALSE;
        KEY1.Press=FALSE;
    
   } 

    
}

/*
    * @name   KEY2_Detect
    * @brief  KEY2按键2检测函数
    * @param  None
    * @retval None      
*/
static void KEY2_Detect(void)
{
     uint8_t i=0;
   if(KEY2.KeyFlag==TRUE)                                                                    //如果产生了外部中断
   {      
       KEY2.Click=FALSE;                                                                     //默认为  长按
       KEY2.Press=TRUE; 
        
       for(i=0;i<200;i++)
        {
            HAL_Delay(10);                                                                  //消抖
            //循环一次10ms，共计200次循环，时间为2s
            //在这2s时间段内，只要检测到按键有低电平，即可以设定为   单击
             if(HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)                  
             {
                KEY2.Click=TRUE;                                                               
                KEY2.Press=FALSE;
                break; //跳出for循环
             }
        }
        
        if(KEY2.Click==TRUE)                                                                //单击  处理程序
        {
            LED.LED_Fun(LED0,LED_OFF);                                                       //LED0灭
            LED.LED_Fun(LED1,LED_OFF);                                                       //LED1灭            
            printf("按键2被单击\r\n");
        }
        
        if(KEY2.Press==TRUE)                                                                //长按  处理程序
        {
            LED.LED_Fun(LED0,LED_Flip);                                                       //LED0及LED1闪烁
            LED.LED_Fun(LED1,LED_Flip);
            HAL_Delay(300);
            LED.LED_Fun(LED0,LED_Flip);
            LED.LED_Fun(LED1,LED_Flip);
            HAL_Delay(300);
            LED.LED_Fun(LED0,LED_Flip);
            LED.LED_Fun(LED1,LED_Flip);
            HAL_Delay(300);
            LED.LED_Fun(LED0,LED_Flip);
            LED.LED_Fun(LED1,LED_Flip);
            HAL_Delay(300);
            printf("按键2被长按\r\n");        
        
        
        }
        
        KEY2.KeyFlag=FALSE;                                                                 //清除 相关标志
        KEY2.Click=FALSE;
        KEY2.Press=FALSE;
    
   } 

    
}
#endif
/********************************************************
  End Of File
********************************************************/
