/* Header */
/**
  ******************************************************************************
  * @file           : isensor.c
  * @brief          : isensor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :关门区域异物检测（红外线传感器Infrared Sensor）
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static ubool_t ISensorChk(void);                       //检测红外传感器状态
/* Public variables-----------------------------------------------------------*/

ISensor_t  ISensor = 
{
    FALSE,          //ubool_t ubTreat;                                  //FALSE-不需要处理；TRUE-需要处理
    FALSE,          //ubool_t ubErr;                                    //FALSE-无故障；TRUE-故障
    ISensorChk,     //ubool_t (*ISensorChk)(void);                      //检查红外传感器状态
};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   ISensorChk
    * @brief  检测红外传感器状态
    * @param  None                                  
    * @retval None      
*/
static ubool_t ISensorChk(void)
{
    if(ISENSOR_ACT())     //TRUE为异常
    {
        ISensor.ubErr=TRUE;
        return FALSE;
    }
    else//否则 ,正常
    {
        ISensor.ubErr=FALSE;
        return TRUE;
    }

}



/********************************************************
  End Of File
********************************************************/
