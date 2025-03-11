/* Header */
/**
  ******************************************************************************
  * @file           : callback.c
  * @brief          : callback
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

/* Public variables-----------------------------------------------------------*/
 extern osSemaphoreId hmiBinarySemHandle;
/* Private function prototypes------------------------------------------------*/

/*
    * @name   HAL_GPIO_EXTI_Callback
    * @brief  外部中断回调函数
    * @param  GPIO_Pin -> 连接外部中断的引脚号
    * @retval None      
*/
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    switch(GPIO_Pin)
    {
         case Up_Cyl_Pos_Pin://提升罐盖位置到达

             if(UP_ACT())        //读取该引脚的电平，低电平为on HAL_GPIO_ReadPin(Up_Cyl_Pos_GPIO_Port,Up_Cyl_Pos_Pin)==GPIO_PIN_RESET
             {
                CylLift.ubOutOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"提升罐盖位置到达On\r\n");
             }

             else // if(UP_ACT_N()) //读取该引脚的电平，高电平为off  HAL_GPIO_ReadPin(Up_Cyl_Pos_GPIO_Port,Up_Cyl_Pos_Pin)==GPIO_PIN_SET
             {
                CylLift.ubOutOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"提升罐盖位置到达Off\r\n");
             }

         
         break;
             
         case Down_Cyl_Pos_Pin://下降罐盖位置到达
             
             if(DOWN_ACT())    //读取该引脚的电平，低电平为on HAL_GPIO_ReadPin(Down_Cyl_Pos_GPIO_Port,Down_Cyl_Pos_Pin)==GPIO_PIN_RESET
             {
                CylLift.ubInOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"下降罐盖位置到达On\r\n");
             }

             else// if(DOWN_ACT_N()) //读取该引脚的电平，高电平为off HAL_GPIO_ReadPin(Down_Cyl_Pos_GPIO_Port,Down_Cyl_Pos_Pin)==GPIO_PIN_SET
             {
                CylLift.ubInOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"下降罐盖位置到达Off\r\n");
             }

         
         break;
             
         case Clamp_Cyl_Pos_Pin://夹紧卡箍位置到达
//             Log_printf(TMPry.ubLogFun,"夹紧卡箍位置到达检测\r\n");
             if(CLAMP_ACT())  //读取该引脚的电平，低电平为on  HAL_GPIO_ReadPin(Clamp_Cyl_Pos_GPIO_Port,Clamp_Cyl_Pos_Pin)==GPIO_PIN_RESET
             {
                CylClamp.ubOutOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"夹紧卡箍位置到达On\r\n");
             }

             else// if(CLAMP_ACT_N()) //读取该引脚的电平，高电平为off HAL_GPIO_ReadPin(Clamp_Cyl_Pos_GPIO_Port,Clamp_Cyl_Pos_Pin)==GPIO_PIN_SET
             {
                CylClamp.ubOutOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"夹紧卡箍位置到达Off\r\n");
             }

         
         break;
             
         case Release_Cyl_Pos_Pin://松开卡箍位置到达
             
             if(RELEASE_ACT())  //读取该引脚的电平，低电平为on HAL_GPIO_ReadPin(Release_Cyl_Pos_GPIO_Port,Release_Cyl_Pos_Pin)==GPIO_PIN_RESET
             {
                CylClamp.ubInOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"松开卡箍位置到达On\r\n");
             }
                     
             else// if(RELEASE_ACT_N()) //读取该引脚的电平，高电平为off HAL_GPIO_ReadPin(Release_Cyl_Pos_GPIO_Port,Release_Cyl_Pos_Pin)==GPIO_PIN_SET
             {
                CylClamp.ubInOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"松开卡箍位置到达Off\r\n");
             }

         break;
             
         case Lock_Cyl_Pos_Pin://上锁位置到达
             
             if(LOCK_ACT())  //读取该引脚的电平，低电平为on HAL_GPIO_ReadPin(Lock_Cyl_Pos_GPIO_Port,Lock_Cyl_Pos_Pin)==GPIO_PIN_RESET
             {
                CylLock.ubInOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"上锁位置到达On\r\n");
             }

             else // if(LOCK_ACT_N()) //读取该引脚的电平，高电平为off HAL_GPIO_ReadPin(Lock_Cyl_Pos_GPIO_Port,Lock_Cyl_Pos_Pin)==GPIO_PIN_SET
             {
                CylLock.ubInOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"上锁位置到达Off\r\n");
             }

         
         break;

         case Unlock_Cyl_Pos_Pin://解锁位置到达
             
             if(UNLOCK_ACT())  //读取该引脚的电平，低电平为on HAL_GPIO_ReadPin(Unlock_Cyl_Pos_GPIO_Port,Unlock_Cyl_Pos_Pin)==GPIO_PIN_RESET
             {
//                CylLock.ubOutOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"解锁位置到达On\r\n");
             }

             else// if(UNLOCK_ACT_N()) //读取该引脚的电平，高电平为off HAL_GPIO_ReadPin(Unlock_Cyl_Pos_GPIO_Port,Unlock_Cyl_Pos_Pin)==GPIO_PIN_SET
             {
                CylLock.ubOutOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"解锁位置到达Off\r\n");
             }
             
         break;
                 
         case Diversion_Cyl_Pos_Pin://转开罐盖位置到达
             if(DIVERSION_ACT())  //读取该引脚的电平，低电平为on HAL_GPIO_ReadPin(Diversion_Cyl_Pos_GPIO_Port,Diversion_Cyl_Pos_Pin)==GPIO_PIN_RESET
             {
                CylRotate.ubOutOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"转开罐盖位置到达On\r\n");
             }

             else// if(DIVERSION_ACT_N()) //读取该引脚的电平，高电平为off HAL_GPIO_ReadPin(Diversion_Cyl_Pos_GPIO_Port,Diversion_Cyl_Pos_Pin)==GPIO_PIN_SET
             {
                CylRotate.ubOutOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"转开罐盖位置到达Off\r\n");
             }

         
         break;
             
         case Regress_Cyl_Pos_Pin://归中罐盖位置到达
             if(REGRESS_ACT())  //读取该引脚的电平，低电平为on HAL_GPIO_ReadPin(Regress_Cyl_Pos_GPIO_Port,Regress_Cyl_Pos_Pin)==GPIO_PIN_RESET
             {
                CylRotate.ubInOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"归中罐盖位置到达On\r\n");
             }

             else// if(REGRESS_ACT_N()) //读取该引脚的电平，高电平为off HAL_GPIO_ReadPin(Regress_Cyl_Pos_GPIO_Port,Regress_Cyl_Pos_Pin)==GPIO_PIN_SET
             {
                CylRotate.ubInOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"归中罐盖位置到达Off\r\n");
             }

         break;
             
         case DrnOpen_Cyl_Pos_Pin://泄压阀打开位置达到

             if(DRNOPEN_ACT())  //读取该引脚的电平
             {
                CylDrain.ubOpenOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"泄压阀打开位置到达On\r\n");
             }

             else //读取该引脚的电平  if(DRNOPEN_ACT_N())
             {
                CylDrain.ubOpenOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"泄压阀打开位到达Off\r\n");
             }

         break;
             
         case DrnClose_Cyl_Pos_Pin://泄压阀关闭位置达到
//             Log_printf(TMPry.ubLogFun,"DrnClose_Cyl_Pos_Pin\r\n");
             if(DRNCLOSE_ACT())  //读取该引脚的电平
             {
                CylDrain.ubCloseOk=TRUE;
//                Log_printf(TMPry.ubLogFun,"泄压阀关闭位置到达On\r\n");
             }

             else //读取该引脚的电平  if(DRNCLOSE_ACT_N())
             {
                CylDrain.ubCloseOk=FALSE;
//                Log_printf(TMPry.ubLogFun,"泄压阀关闭位置到达Off\r\n");
             }

         break;

         case Open_Cyl_Pos_Pin://打开舱门位置达到
             //Log_printf(TMPry.ubLogFun,"打开\r\n");
             if(OPEN_ACT)  //读取该引脚的电平
             {
                CylDoor.ubOutOk=TRUE;
                //Log_printf(TMPry.ubLogFun,"舱门打开位置到达On\r\n");
             }
             else// if(OPEN_ACT_N()) //读取该引脚的电平
             {
                CylDoor.ubOutOk=FALSE;
                //Log_printf(TMPry.ubLogFun,"舱门打开位置到达Off\r\n");
             }

         break;
             
         case Close_Cyl_Pos_Pin://关闭舱门位置达到
             //Log_printf(TMPry.ubLogFun,"关闭\r\n");
             if(CLOSE_ACT)  //读取该引脚的电平
             {
                CylDoor.ubInOk=TRUE;
                //Log_printf(TMPry.ubLogFun,"舱门关闭位置到达On\r\n");
             }

             else// if(CLOSE_ACT_N()) //读取该引脚的电平
             {
                CylDoor.ubInOk=FALSE;
                //Log_printf(TMPry.ubLogFun,"舱门关闭位置到达Off\r\n");
             }

         break;
             
         case AirPress_Err_Pin://低压气源检测
             if(AIRPRESS_ACT())  //TRUE为正常（读到低电平）HAL_GPIO_ReadPin(AirPres_Err_GPIO_Port,AirPres_Err_Pin)==GPIO_PIN_RESET
             {
                 //标记低压气源正常待处理
//                Log_printf(TMPry.ubLogFun,"标记低压气源正常\r\n");
                  //低压气源传感器发生变化后，对异常统计及故障清零
                  AirPress.ucNumNG=0;
                  AirPress.ubErr=FALSE;
             }

             else// if(AIRPRESS_ACT_N()) //TRUE为异常（读到高电平） HAL_GPIO_ReadPin(AirPres_Err_GPIO_Port,AirPres_Err_Pin)==GPIO_PIN_SET
             {
                  //低压气源传感器发生变化后，对异常统计及故障清零
                  AirPress.ucNumNG=0;
                  AirPress.ubErr=FALSE;
                 //标记低压气源异常待处理
                 AirPress.ubNGTreat=TRUE;
//                Log_printf(TMPry.ubLogFun,"标记低压气源异常\r\n");
             }

         break;
             
         case Fan_Stall_Alarm_Pin://抽风机检测
             if(EXHAUST_ACT())
             {
//                FanExhaust.ubErr=FALSE;
//                Log_printf(TMPry.ubLogFun,"抽风机正常\r\n");
             }

             else// if(EXHAUST_ACT_N())
             {
                 //标记风机异常故障待处理
                FanExhaust.ubExhaustErrTreat=TRUE;
//                Log_printf(TMPry.ubLogFun,"抽风机异常\r\n");
             }

         break;

             
         case EM_Stop_Pin://急停按钮检测
             if(EMSTOP_ACT())
             {
                EmStop.ubDownTreat=TRUE; //标记数据待处理
                EmStop.ubErr=TRUE;
                //Log_printf(TMPry.ubLogFun,"急停按钮被按下!\r\n");
             }

             else// if(EMSTOP_ACT_N())
             {
                EmStop.ubUpTreat=TRUE;//标记数据待处理
                EmStop.ubErr=FALSE;
               //Log_printf(TMPry.ubLogFun,"急停按钮被恢复!\r\n");
             }

         break;

        default:Log_printf(TMPry.ubLogFun,"Err - extenal pin number is incorrect！\r\n");

    }

}

/*
    * @name   HAL_UARTEx_RxEventCallback
    * @brief  串口空闲中断回调函数
    * @param  *huart -> 处理串口的结构体指针；Size -> 
    * @retval None      
*/
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{  
    BaseType_t xHigherPriorityTaskWoken=pdFAIL;
    
    if(huart->Instance == hmiHUART_HMI.Instance)
    {

        //解析HMI协议
          HMI.Protocal();
        //快进快出
        //释放二值信号量
        xSemaphoreGiveFromISR(hmiBinarySemHandle,&xHigherPriorityTaskWoken);
        //如果有高优先级任务就绪，执行一次任务切换
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        
    }

}


/*
    * @name   HAL_TIM_PWM_PulseFinishedCallback
    * @brief  PWM脉冲发送完毕回调函数
    * @param  *htim -> 定时器句柄
    * @retval None      
*/
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if(htim ==&htim4)
    {
//   把关闭DMA传输放到stm32f1xxx_it.c下的DMA1_Channel5_IRQHandler函数去关闭，就不会产生多余的脉冲
//        osDelay(1);
//        HAL_TIM_PWM_Stop_DMA(&htim4,TIM_CHANNEL_3);
//        printf("\r\n 222 \r\n");

    }
}

/********************************************************
  End Of File
********************************************************/
