/* Header */
/**
  ******************************************************************************
  * @file           : airpress.c
  * @brief          : airpress
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06------TEST2
  * @note           :低压气源模块（控制低压阀及读取压力数值传感器）
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static void AirPressChk(void);                          //检测低压气源压力是否在范围内
static ubool_t AirPressOn(void);                        //打开低压气源总阀
static ubool_t AirPressOff(void);                       //关闭低压气源总阀
/* Public variables-----------------------------------------------------------*/

AirPress_t  AirPress = 
{
    0,          //uint8_t ucNumOK;                                  //气源正常达到次数
    0,          //uint8_t ucNumNG;                                  //气源异常达到次数
    FALSE,      //ubool_t ubNGTreat;                                //FALSE-不需要处理；TRUE-需要处理 低压气源异常
    FALSE,      //ubool_t ubEnOn;                                   //FALSE-不满足；TRUE-满足
    FALSE,      //ubool_t ubEnOff;                                  //FALSE-不满足；TRUE-满足
    FALSE,      //ubool_t ubErr;                                    //FALSE-无故障；TRUE-故障
    FALSE,      //ubool_t ubValve;                                  //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubAirPressOnTreat;                        //打开低压气源指令 需要处理
    FALSE,      //ubool_t ubAirPressOffTreat;                       //关闭低压气源指令 需要处理
    AirPressChk,//void (*AirPressChk)(void);                        //读取气源状态
    AirPressOn, //ubool_t (*AirPressOn)(void);                      //打开低压气源
    AirPressOff //ubool_t (*AirPressOff)(void);                     //关闭低压气源
};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   AirPressChk
    * @brief  检测低压气源
    * @param  None                                  
    * @retval None      
*/
static void AirPressChk(void)
{
    if(AIRPRESS_ACT()&&AirPress.ubValve)                   //传感器正常且电磁阀是打开的
    {
        AirPress.ucNumNG=0;                                //只要正常一次，把异常统计次数清零
        //AirPress.ucNumOK++;
//        if(AirPress.ucNumOK>airNUM)                      //连续正常 airNUM次后
//        {
//            //确实正常
            AirPress.ubErr=FALSE;
//            AirPress.ucNumOK=0;
//        }
    
    }
    else                                                   //传感器异常或电磁阀未打开
    {
//        AirPress.ucNumOK=0;                                //只要异常一次，把正常统计次数清零
        AirPress.ucNumNG++;
        if(AirPress.ucNumNG>airNUM)                        //连续异常 airNUM次后
        {
            //确实异常
            AirPress.ubErr=TRUE;
            AirPress.ucNumNG=0;
        }
        
        
    }

}


/*
    * @name   AirPressOn
    * @brief  打开气源总阀
    * @param  None 
    * @retval TRUE->执行成功；FALSE->不具备执行条件      
    * @note   1、每次执行指令之前需要刷新状态，便于指令判断是否可以执行
*/
static ubool_t AirPressOn(void)
{                                                        
    if(AirPress.ubEnOn)
    {
        COM_AIRPRESS_ON();
        AirPress.ubValve=TRUE;
        //打开气源后，对异常统计及故障清零
        AirPress.ucNumNG=0;
        AirPress.ubErr=FALSE;

        return TRUE;
    }
    else
        return FALSE;

}

/*
    * @name   AirPressOff
    * @brief  关闭气源总阀
    * @param  None 
    * @retval None      
    * @note   1、每次执行指令之前需要刷新状态，便于指令判断是否可以执行
*/
static ubool_t AirPressOff(void)
{
    if(AirPress.ubEnOff)
    {
        COM_AIRPRESS_OFF();
        AirPress.ubValve=FALSE;
        //关闭气源后，对异常统计及故障清零
        AirPress.ucNumNG=0;
        AirPress.ubErr=FALSE;
        return TRUE;
    }
    else
        return FALSE;


}
/********************************************************
  End Of File
********************************************************/
