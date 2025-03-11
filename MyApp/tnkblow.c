/* Header */
/**
  ******************************************************************************
  * @file           : tnkblow.C
  * @brief          : tnkblow
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制吹气来取大内罐
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/

static ubool_t BlowOn(void);                     //打开取罐
static void BlowOff(void);                       //关闭取罐
/* Public variables-----------------------------------------------------------*/

TnkBlow_t  TnkBlow = 
{
    FALSE,      //ubool_t ubEnBlow;           //FALSE-不满足；TRUE-满足
    FALSE,      //ubool_t ubValve;            //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubBlowOnTreat;      //打开取罐指令 需要处理
    FALSE,      //ubool_t ubBlowOffTreat;     //关闭取罐指令 需要处理
    BlowOn,     //ubool_t (*BlowOn)(void);    //打开取罐
    BlowOff     //void (*BlowOff)(void);      //关闭取罐
};

/* Private function prototypes------------------------------------------------*/      



/*
    * @name   BlowOn
    * @brief  打开取罐
    * @param  None 
    * @retval None      
    * @note   
*/
static ubool_t BlowOn(void)
{
    if(TnkBlow.ubEnBlow)       //是否满足吹罐条件
    {
        COM_BLOW_ON();
        TnkBlow.ubValve=TRUE;
        return TRUE;
    }
    else
        return FALSE;


}

/*
    * @name   BlowOff
    * @brief  关闭取罐
    * @param  None 
    * @retval None      
*/
static void BlowOff(void)
{

    COM_BLOW_OFF();
    TnkBlow.ubValve=FALSE;

}
/********************************************************
  End Of File
********************************************************/
