/* Header */
/**
  ******************************************************************************
  * @file           : lightled.c
  * @brief          : lightled
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note
  *
  ****************************************************************************
  */
  /* Header */


  /* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/
//uint16_t usLed_buffer[ligNUM];
/* Private variables----------------------------------------------------------*/
static void RGB(uint8_t, uint8_t, uint8_t);
static void Off(void);

/* Public variables-----------------------------------------------------------*/

LightLed_t LightLed =
{
    {0},
    2,      //uint8_t ucColor;                        //0-red;1-green;2-blue      //默认蓝色
    FALSE,  //ubool_t ubRedTreat;                     //开红灯指令 需要处理
    FALSE,  //ubool_t ubGreenTreat;                   //开绿灯指令 需要处理
    TRUE,  //ubool_t ubBlueTreat;                     //开蓝灯指令 需要处理      //默认蓝色
    RGB,    //void(*RGB)(uint8_t,uint8_t,uint8_t);    //显示灯
    Off     //void(*Off)(void);                       //关闭灯
};
/* Private function prototypes------------------------------------------------*/
/*
    * @name   RGB
    * @brief  显示颜色
    * @param  R->Red G->Green B->Blue
    * @retval None
*/
static void RGB(uint8_t ucRed, uint8_t ucGreen, uint8_t ucBlue)
{
    uint16_t usI;
    uint8_t ucJ, ucR, ucG, ucB;
    //先赋值
    ucR = ucRed;
    ucG = ucGreen;
    ucB = ucBlue;

    //将RGB数据进行转换，准备第1组灯组显示数据
    for(usI = 0;usI < ligBIT_N;usI++)
    {
        if(usI < 8)                                               //Red
        {
            LightLed.usLed_buffer[usI] = ((ucR & 0x80) ? ligBIT_H : ligBIT_L);
            ucR <<= 1;
        }
        else if(usI >= 8 && usI < 16)                                 //Green
        {
            LightLed.usLed_buffer[usI] = ((ucG & 0x80) ? ligBIT_H : ligBIT_L);
            ucG <<= 1;
        }
        else if(usI >= 16 && usI < ligBIT_N)                          //Blue
        {
            LightLed.usLed_buffer[usI] = ((ucB & 0x80) ? ligBIT_H : ligBIT_L);
            ucB <<= 1;
        }
    }
    //如果显示灯组数量ligBIT_NS大于1，把第一组数据拷贝给后续其它灯组
    for(ucJ = 1;ucJ < ligBIT_NS;ucJ++)
    {
        for(usI = ligBIT_N * ucJ;usI < ligBIT_N * (ucJ + 1);usI++)
        {
            LightLed.usLed_buffer[usI] = LightLed.usLed_buffer[usI - ligBIT_N * ucJ];
        }
    }

    //准备RESET码数据
    for(usI = ligBIT_N * ligBIT_NS;usI < ligNUM;usI++)
    {
        LightLed.usLed_buffer[usI] = 0;//复位信号，全为低电平
    }
    //DMA模式启动并发送PWM数据
    HAL_TIM_PWM_Start_DMA(&htim4, TIM_CHANNEL_3, LightLed.usLed_buffer, ligNUM);

    //    //打印数组数据，测试用
    //    Log_printf(TMPry.ubLogFun,"\r\n") ;
    //    
    //    if(TMPry.ubLogFun)
    //    {
    //        for(usI=0;usI<ligBIT_N*ligBIT_NS;usI++)
    //        {
    //            printf("%d-",LightLed.usLed_buffer[usI]) ;
    //            if( (usI+1)%24==0)
    //                printf("%d-%d-%d-%d\r\n",ligNUM,ucRed,ucGreen,ucBlue);
    //        }
    //    }

}

/*
    * @name   Light_Off
    * @brief  关闭灯（没有使用）
    * @param  None
    * @retval None
*/
static void Off(void)
{
    memset(LightLed.usLed_buffer, 0, ligNUM);
    //    uint16_t usI;
    //    for(usI=0;usI<ligBIT_N*ligBIT_NS;usI++)
    //        usLed_buffer[usI]=ligBIT_L;                     //写入0码给所有灯组
    //    for(usI=ligBIT_N*ligBIT_NS;usI<ligNUM;usI++)        
    //        usLed_buffer[usI]=0;                            //RESET码占空比为0，全为低电平
    //    
        //DMA模式启动并发送PWM数据(调用DMA将显存中的内容实时搬运至定时器的比较寄存器中)
    HAL_TIM_PWM_Start_DMA(&htim4, TIM_CHANNEL_3, LightLed.usLed_buffer, ligNUM);

    //    Log_printf(TMPry.ubLogFun,"PWM Off\r\n");
}
/********************************************************
  End Of File
********************************************************/
