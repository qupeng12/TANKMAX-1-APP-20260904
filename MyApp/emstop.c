/* Header */
/**
  ******************************************************************************
  * @file           : emstop.c
  * @brief          : emstop
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :急停按钮监控
  ******************************************************************************
  */
  /* Header */

  /* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/

/* Private variables----------------------------------------------------------*/

static ubool_t EmStopChk(void);                   //急停检测
/* Public variables-----------------------------------------------------------*/

EmStop_t  EmStop =
{
    FALSE,          //ubool_t ubDownTreat;                //按下，中断中赋值
    FALSE,          //ubool_t ubUpTreat;                  //抬起，中断中赋值
    FALSE,          //ubool_t ubErr;                      //按下true，抬起false
    EmStopChk,      //ubool_t (*EMStopChk)(void);         //急停按钮检测
};

/* Private function prototypes------------------------------------------------*/



/*
    * @name   EmStopChk
    * @brief  急停检测
    * @param  None
    * @retval True->急停按钮被按下 False->急停按钮未被按下
*/
static ubool_t EmStopChk(void)
{
    if(EMSTOP_ACT())     //急停按钮被按下   PD5
    {
        EmStop.ubErr = TRUE;
        return TRUE;
    }
    else//否则  ，未被按下
    {
        EmStop.ubErr = FALSE;
        return FALSE;
    }
}


/********************************************************
  End Of File
********************************************************/
