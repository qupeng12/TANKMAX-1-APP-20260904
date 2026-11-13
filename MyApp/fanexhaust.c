/* Header */
/**
  ******************************************************************************
  * @file           : fanexhaust.c
  * @brief          : fanexhaust
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制风机
  ******************************************************************************
  */
  /* Header */

  /* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private variables----------------------------------------------------------*/
static void ExhaustChk(void);                       //检测风机状态
static void ExhaustOn(void);                        //打开风机
static void ExhaustOff(void);                       //关闭风机
/* Public variables-----------------------------------------------------------*/
FanExhaust_t  FanExhaust =
{
    0,          //uint8_t ucNumOK;                    //正常计数器
    0,          //uint8_t ucNumNG;                    //异常计数器
    FALSE,      //ubool_t ubErr;                      //FALSE-无故障；TRUE-故障
    FALSE,      //ubool_t ubValve;                    //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubExhaustOnTreat;           //打开风机指令 需要处理
    FALSE,      //ubool_t ubExhaustOffTreat;          //关闭风机指令 需要处理
    FALSE,      //ubool_t ubExhaustErrTreat;          //风机故障     需要处理
    ExhaustChk, //void (*ExhaustChk)(void);           //检查风机状态
    ExhaustOn,  //void (*ExhaustOn)(void);            //打开风机
    ExhaustOff  //void (*ExhaustOff)(void);           //关闭风机
};

/* Private function prototypes------------------------------------------------*/

/*
    * @name   ExhaustChk
    * @brief  检测风机状态
    * @param  None
    * @retval None
    *不通电 0v，通电不转 4.94v，通电转 0.94v
*/
static void ExhaustChk(void)
{
    //    Log_printf(TMPry.ubLogFun,"FanExhaust.ucNumOK:%d---FanExhaust.ucNumNG:%d\r\n",FanExhaust.ucNumOK,FanExhaust.ucNumNG);
    if(FanExhaust.ubValve == TRUE)  //风机激活状态下，检测风机转速
    {
        if(EXHAUST_ACT())           //正常  PF15=RESET
        {
            FanExhaust.ucNumNG = 0;                    //只要正常一次，对异常次数统计清零
            FanExhaust.ucNumOK++;
            if(FanExhaust.ucNumOK > fanNUM)
            {
                FanExhaust.ubErr = FALSE;
                FanExhaust.ucNumOK = 0;
            }
        }
        else   //异常
        {
            FanExhaust.ucNumOK = 0;                    //只要异常一次，对正常次数统计清零
            Log_printf(TMPry.ubLogFun, "风扇堵转%d\r\n", FanExhaust.ucNumNG);
            FanExhaust.ucNumNG++;
            if(FanExhaust.ucNumNG > fanNUM)
            {
                FanExhaust.ubErr = TRUE;
                FanExhaust.ucNumNG = 0;
            }
        }
    }
    else
    {
        FanExhaust.ucNumOK = 0;
        FanExhaust.ucNumNG = 0;
        FanExhaust.ubErr = FALSE;
    }
}

/*
    * @name   ExhaustOn
    * @brief  打开风机  PF11、PF12
    * @param  None
    * @retval None
*/
static void ExhaustOn(void)
{
    COM_EXHAUST_ON();
    osDelay(1000);
    FanExhaust.ubValve = TRUE;
}

/*
    * @name   ExhaustOff
    * @brief  关闭风机  PF11、PF12
    * @param  None
    * @retval None
*/
static void ExhaustOff(void)
{
    COM_EXHAUST_OFF();
    FanExhaust.ubValve = FALSE;
}
/********************************************************
  End Of File
********************************************************/
