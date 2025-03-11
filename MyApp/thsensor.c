/* Header */
/**
  ******************************************************************************
  * @file           : thsensor.c
  * @brief          : thsensor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.09
  * @note           ：温湿度度传感器的使用
  ******************************************************************************
  **/
/* Header */


/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/

static void Measure_PeriodMode(void);                     //周期性测量温湿度

/* Public variables-----------------------------------------------------------*/
THSensor_t  THSensor = 
{
    0.0f,               //float fTempEnt;                     //环境温度
    0,                  //uint8_t ucHumEnt;                   //环境湿度
    0,                  //uint8_t ucTempEnt_H;                //环境温度*100高字节数据
    0,                  //uint8_t ucTempEnt_L;                //环境温度*100低字节数据
    0,                  //uint8_t ucHumEnt_H;                 //环境湿度*100高字节数据
    0,                  //uint8_t ucHumEnt_L;                 //环境湿度*100低字节数据
    FALSE,              //ubool_t ubTempEntErr;               //环境温度故障
    FALSE,              //ubool_t ubHumEntErr;                //环境湿度故障
    FALSE,              //ubool_t ubTempEntAlarm;             //环境温度警告
    FALSE,              //ubool_t ubHumEntAlarm;              //环境湿度警告
    0,                  //uint8_t ucNumTempEntErr;            //环境温度故障计数器Temperature Environment Err
    0,                  //uint8_t ucNumHumEntErr;             //环境湿度故障计数器Humidty Environment Err
    0,                  //uint8_t ucNumTempEntAlarm;          //环境温度警告计数器Temperature Environment Alarm
    0,                  //uint8_t ucNumHumEntAlarm;           //环境湿度警告计数器Humidty Environment Alarm
    Measure_PeriodMode  //void (*Measure_PeriodMode)(void);   //周期性测量模式

};

/* Private function prototypes------------------------------------------------*/      
static uint8_t CRC_8(uint8_t *,uint8_t);

/*
    * @name   Measure_PeriodMode
    * @brief  使用周期模式测量温湿度
    * @param  None 
    * @retval None      
*/
static void Measure_PeriodMode(void)
{
    uint8_t ucTHS_Buff[6]={0};
    uint16_t usTHS_uint=0;
    float fTHS_float=0;
    //启动软件I2C
    I2C_Th.Start();
    //写地址
    I2C_Th.Write_Byte(thsADDR & thsWRITE_CMD);
    //发命令：设置每秒测量的次数measurements per second,即mps，设置为10（MSB:0x27 LSB:0x37）
    I2C_Th.Write_Byte(0x27); //MSB 高8位
    I2C_Th.Write_Byte(0x37); //LSB 低8位
    //再次启动，改变数据方向
    I2C_Th.Start(); 
    //周期性测量定时器清零
    Timer6.usTHS_Measure_Timeout=0;
    do
    {
        if(Timer6.usTHS_Measure_Timeout >= TIMER_2s) //2s内没有获得数据，退出循环
            break;
        //启动软件I2C
        I2C_Th.Start();
        //写地址
        I2C_Th.Write_Byte(thsADDR & thsWRITE_CMD);
        //发命令，读数据（MSB:0xE0 LSB:0x00）
        I2C_Th.Write_Byte(0xE0); 
        I2C_Th.Write_Byte(0x00);
        //再次启动，改变数据方向
        I2C_Th.Start(); 
    }
    while(I2C_Th.Write_Byte(thsADDR | thsREAD_CMD )==NACK);//通过NACK来判断是否读取到数据（NACK代表无数据）
    
    //开始接收测量数据，并计算
    if(Timer6.usTHS_Measure_Timeout < TIMER_2s)
    {
        ucTHS_Buff[0]=I2C_Th.Read_Byte(ACK);                //温度高8位数据
        ucTHS_Buff[1]=I2C_Th.Read_Byte(ACK);                //温度低8位数据
        ucTHS_Buff[2]=I2C_Th.Read_Byte(ACK);                //温度CRC_8校验数据
        ucTHS_Buff[3]=I2C_Th.Read_Byte(ACK);                //湿度高8位数据
        ucTHS_Buff[4]=I2C_Th.Read_Byte(ACK);                //湿度低8位数据
        ucTHS_Buff[5]=I2C_Th.Read_Byte(NACK);               //湿度CRC_8校验数据
        I2C_Th.Stop();
        //开始计算温度
        if(CRC_8(ucTHS_Buff,2)==ucTHS_Buff[2]) //CRC-8校验
        {
            usTHS_uint=ucTHS_Buff[0]*256+ucTHS_Buff[1];         //重新组合测量数据数据
            fTHS_float=((float)usTHS_uint)*0.267032f-4500.0f;   //换算公式：175*测量数据/(65536-1)-45即0.00267032*测量数据-45（此处放大100倍）
            THSensor.fTempEnt=fTHS_float*0.01f;
            THSensor.ucTempEnt_H=(uint8_t)(( (uint16_t)fTHS_float )>>8);               //取高8位数据
            THSensor.ucTempEnt_L=(uint8_t)( ((uint16_t)fTHS_float)& 0x00FF);           //先把高8位数据清零，通过强制类型转换舍弃高8位数据
        }
        //开始计算湿度
        if(CRC_8(&ucTHS_Buff[3],2)==ucTHS_Buff[5]) //CRC-8校验
        {
            usTHS_uint=ucTHS_Buff[3]*256+ucTHS_Buff[4];
            fTHS_float=((float)usTHS_uint)*0.152590f;
            //THS_float=THS_float*0.01f;
            THSensor.ucHumEnt=(unsigned char)(fTHS_float*0.01f);                     //下位机打印信息时，自己/100
            THSensor.ucHumEnt_H=(uint8_t)(( (uint16_t)fTHS_float )>>8);               //取高8位数据 （上位机/100）
            THSensor.ucHumEnt_L=(uint8_t)( ((uint16_t)fTHS_float)& 0x00FF);           //先把高8位数据清零，通过强制类型转换舍弃高8位数据 （上位机/100）
        }
    }
    else //如果时间超时，例如断线、温湿度传感器未安装等,清零
    {
        THSensor.fTempEnt=0.0f;
        THSensor.ucTempEnt_H=0;
        THSensor.ucTempEnt_L=0;
        THSensor.ucHumEnt=0;
        THSensor.ucHumEnt_H=0;
        THSensor.ucHumEnt_L=0;
    
    }
        //对温度值进行检查 用于报警告和故障
        //1-负方向：如果温度小于等于故障值 或 2-正方向：如果温度大于等于故障值
         if(THSensor.fTempEnt <= thsT_E_MIN || THSensor.fTempEnt >= thsT_E_MAX)     //环境温度异常 
         {
            THSensor.ucNumTempEntErr++;
            if(THSensor.ucNumTempEntErr>thsNUM)                                                             //持续超过thsNUM次
            {
                //故障
                THSensor.ubTempEntErr=TRUE;
                THSensor.ucNumTempEntErr=0;
                //报警 清零
                THSensor.ubTempEntAlarm=FALSE;
                THSensor.ucNumTempEntAlarm=0;
            }
         }
        //1-负方向：如果温度大于故障值 且 小于等于报警值 或 2-正方向：如果温度小于故障值 且大于等于报警值 
        else if( (THSensor.fTempEnt > thsT_E_MIN && THSensor.fTempEnt <= thsT_E_MIN_ALARM) || (THSensor.fTempEnt < thsT_E_MAX && THSensor.fTempEnt >= thsT_E_MAX_ALARM))     //环境温度警告
         {
            THSensor.ucNumTempEntAlarm++;
            if(THSensor.ucNumTempEntAlarm>thsNUM)                                                             //持续超过thsNUM次
            {   
                //报警
                THSensor.ubTempEntAlarm=TRUE;
                THSensor.ucNumTempEntAlarm=0;
                //故障 清零
                THSensor.ubTempEntErr=FALSE;
                THSensor.ucNumTempEntErr=0;
            }
         }

         //正常
         else
         {
             THSensor.ubTempEntErr=FALSE;
             THSensor.ucNumTempEntErr=0;
             THSensor.ubTempEntAlarm=FALSE;
             THSensor.ucNumTempEntAlarm=0;
         }
         
         
        //对湿度值进行检查 用于报警告和故障
        //1-负方向：如果湿度小于等于故障值 或 2-正方向：如果湿度大于等于故障值
         if(THSensor.ucHumEnt <= thsH_E_MIN || THSensor.ucHumEnt>= thsH_E_MAX)     //环境湿度异常
         {
            THSensor.ucNumHumEntErr++;
            if(THSensor.ucNumHumEntErr>thsNUM)                                                             //持续超过thsNUM次
            {   
                //故障
                THSensor.ubHumEntErr=TRUE;
                THSensor.ucNumHumEntErr=0;
                //报警 清零
                THSensor.ubHumEntAlarm=FALSE;
                THSensor.ucNumHumEntAlarm=0;
                
            }
         }
         //1-负方向：如果湿度大于故障值 且 小于等于 报警值 或 2-正方向：如果湿度小于故障值 且大于等于报警值 
         else if( (THSensor.ucHumEnt > thsH_E_MIN && THSensor.ucHumEnt <= thsH_E_MIN_ALARM) || (THSensor.ucHumEnt < thsH_E_MAX &&THSensor.ucHumEnt>= thsH_E_MAX_ALARM))     //环境湿度警告
         {
            THSensor.ucNumHumEntAlarm++;
            if(THSensor.ucNumHumEntAlarm>thsNUM)                                                             //持续超过thsNUM次
            {
                //报警
                THSensor.ubHumEntAlarm=TRUE;
                THSensor.ucNumHumEntAlarm=0;
                //故障 清零
                THSensor.ubHumEntErr=FALSE;
                THSensor.ucNumHumEntErr=0;
            }
         }
         //正常
         else
         {
             THSensor.ubHumEntErr=FALSE;
             THSensor.ucNumHumEntErr=0;
             THSensor.ubHumEntAlarm=FALSE;
             THSensor.ucNumHumEntAlarm=0;
         
         }
         
  
}
/*
    * @name   CRC_8
    * @brief  CRC_8校验
    * @param  Crc_ptr->校验数据首地址
    *         LEN->校验数据长度
    * @retval CRC_Value -> 校验值
*/
static uint8_t CRC_8(uint8_t *pucCrc_ptr,uint8_t ucLEN)
{
    uint8_t ucCRC_Value=0xFF;
    uint8_t ucI=0,ucJ=0;
    for(ucI=0;ucI<ucLEN;ucI++)
    {
        ucCRC_Value^=*(pucCrc_ptr+ucI);
        for(ucJ=0;ucJ<8;ucJ++)
        {
            if(ucCRC_Value & 0x80)
            {
                ucCRC_Value=(ucCRC_Value << 1) ^ 0x31;
                
            }
            else
            {
                ucCRC_Value=(ucCRC_Value <<1);
            
            }
        
        }
    
    }
    return ucCRC_Value;
}
/********************************************************
  End Of File
********************************************************/
