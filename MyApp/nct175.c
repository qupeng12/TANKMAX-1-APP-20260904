/* Header */
/**
  ******************************************************************************
  * @file           : NCT175.c
  * @brief          : NCT175
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           ：板载NCT175DMR2G及F103ZET6内部温度传感器的使用
  *                 
  *                 
  *                 
  *                 
  ******************************************************************************
  **/
/* Header */


/* Includes ------------------------------------------------------------------*/
#include "MyApp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
#if NCT_TEMPERATURE
static void Measure(void);                     //测量温度
#endif
#if MCU_TEMPERATURE
static void Measure_Inner(void);               //测量MCU温度
#endif
/* Public variables-----------------------------------------------------------*/
 
NCT175_t  NCT175 = 
{
 #if NCT_TEMPERATURE
    0.0,
    Measure,
#endif    
#if MCU_TEMPERATURE
    0.0,
    Measure_Inner
#endif
};

/* Private function prototypes------------------------------------------------*/      
#if NCT_TEMPERATURE
/*
    * @name   Measure
    * @brief  测量温度
    * @param  None 
    * @retval None      
*/
static void Measure(void)
{
    uint8_t NCT175_Buff[2]={0x00};
    uint16_t NCT175_Data=0;
    
    Timer6.NCT175_Measure_Timeout=0;
    do
    {
        if(Timer6.NCT175_Measure_Timeout >= TIMER_2s) //2s内没有获得数据，退出循环
            break;
        I2C_Nct.Start();
        I2C_Nct.Write_Byte(NCT175_ADDR & Write_CMD);
        I2C_Nct.Write_Byte(NCT175_Reg_ADDR);
        I2C_Nct.Start();     
    }
    while(I2C_Nct.Write_Byte(NCT175_ADDR | Read_CMD )==NACK);
    //开始接收测量数据，并计算
    if(Timer6.NCT175_Measure_Timeout < TIMER_2s)
    {
        NCT175_Buff[0]=I2C_Nct.Read_Byte(ACK);
        NCT175_Buff[1]=I2C_Nct.Read_Byte(NACK);
        I2C_Nct.Stop();
        //开始计算
        NCT175_Data=(NCT175_Buff[0]<<8 |NCT175_Buff[1])>>4;
        if((NCT175_Data>0x000)&&(NCT175_Data<0x7D0))//正向温度 0~+125
        {
            NCT175.fTemperature=(NCT175_Data)/16.0;
        }

        else if((NCT175_Data>0xC90)&&(NCT175_Data<0xFFF))//负向温度 -55~0
        {
            NCT175.fTemperature=(NCT175_Data-4096)/16.0;
        }
    
    }
    printf("当前主板温度：%f\r\n",NCT175.fTemperature);
  
}
#endif



#if MCU_TEMPERATURE
/*
    * @name   Measure_Inner
    * @brief  测量温度
    * @param  None 
    * @retval None      
*/
static void Measure_Inner(void)
{
    uint32_t Vsense=0;
    HAL_ADC_Start(&hadc1);                                                  //启动
    HAL_ADC_PollForConversion(&hadc1,10);                                   //转换
    Vsense=HAL_ADC_GetValue(&hadc1);                                        //获取数字量
    NCT175.fTemperature_Inner=(V25-Vsense*V103/AdcBit)/(Avg_Slope/1000)+25; //通过数字量*分辨率3.3/4096即可以计算测量到的电压，进而计算温度 
    
     printf("当前MCU温度：%f\r\n",NCT175.fTemperature_Inner);
}
#endif
/********************************************************
  End Of File
********************************************************/
