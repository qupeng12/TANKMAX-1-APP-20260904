/* Header */
/**
  ******************************************************************************
  * @file           : cylclamp.c
  * @brief          : cylclamp
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :卡箍夹紧气缸
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static ubool_t ChkInOk(void);                         //检测气缸是否缩回达到
static ubool_t ChkOutOk(void);                        //检测气缸是否伸出达到
static ubool_t Clamp(void);                           //夹紧卡箍
static ubool_t Release(void);                         //松开卡箍
/* Public variables-----------------------------------------------------------*/

CylClamp_t  CylClamp = 
{
    FALSE,      //ubool_t ubComIn;                          //气缸可缩回条件(打开卡箍指令)
    FALSE,      //ubool_t ubComOut;                         //气缸可伸出条件（夹紧卡箍指令）
    FALSE,      //ubool_t ubInOk;                           //气缸缩回达到（打开卡箍位置到达）
    FALSE,      //ubool_t ubOutOk;                          //气缸可伸出达到（夹紧卡箍位置到达）
    0,          //uint8_t ucErr;                            //气缸故障0-无故障 1-In故障 2-Out故障
    FALSE,      //ubool_t ubValveClamp;                     //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubValveRelease;                   //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubClampTreat;                     //夹紧指令 需要处理
    FALSE,      //ubool_t ubReleaseTreat;                   //松开指令 需要处理
    ChkInOk,    //ubool_t (*ChkInOk)(void);                 //检测气缸缩回是否达到
    ChkOutOk,   //ubool_t (*ChkOutOk)(void);                //检测气缸伸出是否达到
    Clamp,      //ubool_t (*Clamp)(void);                   //夹紧卡箍
    Release     //ubool_t (*Release)(void);                 //松开卡箍
};

/* Private function prototypes------------------------------------------------*/      
/*
    * @name   ChkInOk
    * @brief  检测气缸缩回是否达到
    * @param  None 
    * @retval None      
*/
static ubool_t ChkInOk(void)
{

    if(RELEASE_ACT())//松开位置传感器为Active
    {
        CylClamp.ubInOk=TRUE;
        return TRUE;
    }
    else//否则
    {
        CylClamp.ubInOk=FALSE;
        return FALSE;
    }
    
}

/*
    * @name   ChkOutOk
    * @brief  检测气缸伸出是否达到
    * @param  None 
    * @retval None      
*/
static ubool_t ChkOutOk(void)
{

    if(CLAMP_ACT())  //夹紧位置传感器Active
    {
        CylClamp.ubOutOk=TRUE;
        return TRUE;
    } 
    else//否则
    {
        CylClamp.ubOutOk=FALSE;
        return FALSE;
    }
    
}



/*
    * @name   Clamp
    * @brief  夹紧罐盖
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t Clamp(void)
{   
    CylClamp.ucErr=0;//给初始值无故障
       
    if(CylClamp.ubOutOk) //1-如果已经在夹紧位置 ，直接反馈夹紧成功
    {
        return TRUE;
    }
    else if(CylClamp.ubComOut)//2-如果具备夹紧条件，落实夹紧指令
    {
        //先关闭松开
        COM_RELEASE_OFF();
        CylClamp.ubValveRelease=FALSE;
        //再打开夹紧
        COM_CLAMP_ON();
        CylClamp.ubValveClamp=TRUE;
        //延时检查开始
        Timer6.usCyl_Clamp_Timer=0;
        do
        {
            if(Timer6.usCyl_Clamp_Timer > TIMER_5s) //超时
            {
                CylClamp.ucErr=2;                     //气缸伸出故障
//                Log_printf(TMPry.ubLogFun,"卡箍夹紧未到达\r\n");

                break;
            }
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylClamp.ubOutOk);
        
        return TRUE;
    }
    else
    {
    //不具备指令执行条件
//        Log_printf(TMPry.ubLogFun,"卡箍夹紧不具备执行条件\r\n");
        
        return FALSE;
    }

}

/*
    * @name   Release
    * @brief  松开罐盖
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t Release(void)
{
    CylClamp.ucErr=0;//给初始值无故障
    
    if(CylClamp.ubInOk)//1-如果已经在松开位置，直接反馈松开成功
    {
        return TRUE;
    }
    else if(CylClamp.ubComIn)//2-如果具备松开条件，落实松开指令
    {
        //先关闭夹紧
        COM_CLAMP_OFF();
        CylClamp.ubValveClamp=FALSE;
        //再打开松开
        COM_RELEASE_ON();
        CylClamp.ubValveRelease=TRUE;

        //延时检查开始
        Timer6.usCyl_Clamp_Timer=0;
       
        do
        {
            if(Timer6.usCyl_Clamp_Timer > TIMER_5s) //超时
            {
                CylClamp.ucErr=1;                        //气缸缩回故障
//                Log_printf(TMPry.ubLogFun,"卡箍松开未到达\r\n");
                break;
            }
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylClamp.ubInOk);

        return TRUE;
    }
    else                    //3-不具备指令执行条件
    {
    //不具备执行条件
//        Log_printf(TMPry.ubLogFun,"卡箍松开不具备执行条件\r\n");
        
        return FALSE;
    }

}
/********************************************************
  End Of File
********************************************************/
