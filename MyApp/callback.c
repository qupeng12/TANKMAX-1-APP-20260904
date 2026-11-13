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
    case Up_Cyl_Pos_Pin://6提升罐盖位置到达
        if(UP_ACT())
            CylLift.ubOutOk = TRUE;
        else
            CylLift.ubOutOk = FALSE;
        break;
    case Down_Cyl_Pos_Pin://7下降罐盖位置到达
        if(DOWN_ACT())
            CylLift.ubInOk = TRUE;
        else
            CylLift.ubInOk = FALSE;
        break;
    case Clamp_Cyl_Pos_Pin://10夹紧卡箍位置到达
        if(CLAMP_ACT())
            CylClamp.ubOutOk = TRUE;
        else
            CylClamp.ubOutOk = FALSE;
        break;
    case Release_Cyl_Pos_Pin://1松开卡箍位置到达
        if(RELEASE_ACT())
            CylClamp.ubInOk = TRUE;
        else
            CylClamp.ubInOk = FALSE;
        break;
    case Lock_Cyl_Pos_Pin://11上锁位置到达
        if(LOCK_ACT())
            CylLock.ubInOk = TRUE;
        else
            CylLock.ubInOk = FALSE;
        break;
    case Unlock_Cyl_Pos_Pin://12解锁位置到达
        if(UNLOCK_ACT())
            CylLock.ubOutOk = TRUE;
        else
            CylLock.ubOutOk = FALSE;
        break;
    case Diversion_Cyl_Pos_Pin://8转开罐盖位置到达
        if(DIVERSION_ACT())
            CylRotate.ubOutOk = TRUE;
        else
            CylRotate.ubOutOk = FALSE;
        break;
    case Regress_Cyl_Pos_Pin://9归中罐盖位置到达
        if(REGRESS_ACT())
            CylRotate.ubInOk = TRUE;
        else
            CylRotate.ubInOk = FALSE;
        break;
    case DrnOpen_Cyl_Pos_Pin://2泄压阀打开位置达到
        if(DRNOPEN_ACT())
            CylDrain.ubOpenOk = TRUE;
        else
            CylDrain.ubOpenOk = FALSE;
        break;
    case DrnClose_Cyl_Pos_Pin://3泄压阀关闭位置达到
        if(DRNCLOSE_ACT())
            CylDrain.ubCloseOk = TRUE;
        else
            CylDrain.ubCloseOk = FALSE;
        break;
    case Open_Cyl_Pos_Pin://13打开舱门位置达到
        if(OPEN_ACT)
            CylDoor.ubOutOk = TRUE;
        else
            CylDoor.ubOutOk = FALSE;
        break;
    case Close_Cyl_Pos_Pin://14关闭舱门位置达到
        if(CLOSE_ACT)
            CylDoor.ubInOk = TRUE;
        else
            CylDoor.ubInOk = FALSE;
        break;
    case AirPress_Err_Pin://4低压气源检测
        if(AIRPRESS_ACT())
        {
            //标记低压气源正常待处理
            AirPress.ucNumNG = 0;
            AirPress.ubErr = FALSE;
        }
        else
        {
            //低压气源传感器发生变化后，对异常统计及故障清零
            AirPress.ucNumNG = 0;
            AirPress.ubErr = TRUE;
        }
        break;
    case Fan_Stall_Alarm_Pin://15左右风扇检测
        if(EXHAUST_ACT())
        {
            //                FanExhaust.ubErr=FALSE;
            //                Log_printf(TMPry.ubLogFun,"抽风机正常\r\n");
        }
        else
            FanExhaust.ubExhaustErrTreat = TRUE;
        break;
    case EM_Stop_Pin://5急停按钮检测
        if(EMSTOP_ACT())
        {
            EmStop.ubDownTreat = TRUE; //标记数据待处理
            EmStop.ubErr = TRUE;
            //Log_printf(TMPry.ubLogFun,"急停按钮被按下!\r\n");
        }
        else
        {
            EmStop.ubUpTreat = TRUE;//标记数据待处理
            EmStop.ubErr = FALSE;
            //Log_printf(TMPry.ubLogFun,"急停按钮被恢复!\r\n");
        }
        break;
    default:
        Log_printf(TMPry.ubLogFun, "Err - extenal pin number is incorrect！\r\n");
    }
}

/*
    * @name   HAL_UARTEx_RxEventCallback
    * @brief  串口空闲中断回调函数
    * @param  *huart -> 处理串口的结构体指针；Size ->
    * @retval None
*/
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef* huart, uint16_t Size)
{
    BaseType_t xHigherPriorityTaskWoken = pdFAIL;
    if(huart->Instance == hmiHUART_HMI.Instance)
    {
        //解析HMI协议
        HMI.Protocal();
        //快进快出
        //释放二值信号量
        xSemaphoreGiveFromISR(hmiBinarySemHandle, &xHigherPriorityTaskWoken);
        //如果有高优先级任务就绪，执行一次任务切换
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

/********************************************************
  End Of File
********************************************************/
