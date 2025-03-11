/* Header */
/**
  ******************************************************************************
  * @file           : cyldoor.c
  * @brief          : cyldoor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :门驱动气缸
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static ubool_t ChkInOk(void);                         //检测气缸是否缩回达到
static ubool_t ChkOutOk(void);                        //检测气缸是否伸出达到
static ubool_t Open(void);                            //打开门
static ubool_t Close(void);                           //关闭门
/* Public variables-----------------------------------------------------------*/

CylDoor_t  CylDoor = 
{
    FALSE,      //ubool_t ubComIn;                          //气缸可缩回条件(关门指令)
    FALSE,      //ubool_t ubComOut;                         //气缸可伸出条件（开门指令）
    FALSE,      //ubool_t ubInOk;                           //气缸缩回达到（关门位置到达）
    FALSE,      //ubool_t ubOutOk;                          //气缸可伸出达到（开门位置到达）
    0,          //uint8_t ucErr;                            //气缸故障0-无故障 1-In故障 2-Out故障
    FALSE,      //ubool_t ubValveOpen;                      //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubValveClose;                     //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubOpenTreat;                      //开门指令 需要处理
    FALSE,      //ubool_t ubCloseTreat;                     //关门指令 需要处理
    ChkInOk,    //ubool_t (*ChkInOk)(void);                 //检测气缸缩回是否达到
    ChkOutOk,   //ubool_t (*ChkOutOk)(void);                //检测气缸伸出是否达到
    Open,       //ubool_t (*Open)(void);                    //开门
    Close       //ubool_t (*Close)(void);                   //关门
};

/* Private function prototypes------------------------------------------------*/      
/*
    * @name   ChkInOk
    * @brief  检测气缸缩回是否达到（关门是否到达）
    * @param  None 
    * @retval None      
*/
static ubool_t ChkInOk(void)
{

    if(CLOSE_ACT)//关门位置传感器为Active
    {
        CylDoor.ubInOk=TRUE;
        return TRUE;
    }
    else//否则
    {
        CylDoor.ubInOk=FALSE;
        return FALSE;
    }
    
}

/*
    * @name   ChkOutOk
    * @brief  检测气缸伸出是否达到(开门位置是否到达)
    * @param  None 
    * @retval None      
*/
static ubool_t ChkOutOk(void)
{

    if(OPEN_ACT)  //开门位置传感器Active
    {
        CylDoor.ubOutOk=TRUE;
        return TRUE;
    } 
    else//否则
    {
        CylDoor.ubOutOk=FALSE;
        return FALSE;
    }
    
}


/*
    * @name   Open
    * @brief  打开舱门
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t Open(void)
{
    CylDoor.ucErr=0;//

    if(CylDoor.ubOutOk)//1-如果已经在打开舱门位置，直接反馈打开舱门成功
    {
        return TRUE;
    }
    //打开门之前需要检查一下是否符合条件
    else if(CylDoor.ubComOut)   //2-如果具备打开舱门条件，落实打开舱门指令
    {
        //先关闭舱门,并延时250毫秒
        COM_CLOSE_ON();
        CylDoor.ubValveClose=TRUE;
        osDelay(250);
        //先关闭门
        COM_CLOSE_OFF();
        CylDoor.ubValveClose=FALSE;
        //再打开门
        COM_OPEN_ON();
        CylDoor.ubValveOpen=TRUE;
            
        //延时检查开始
        Timer6.usCyl_Door_Timer=0;
            
        do
        {
            if(Timer6.usCyl_Door_Timer > TIMER_12s) //超时,12秒
            {
                CylDoor.ucErr=2;                        //气缸伸出故障
//                Log_printf(TMPry.ubLogFun,"开门未到达\r\n");
                //return FALSE;
                break;
            }
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylDoor.ubOutOk);
        //开门成功后延迟2s ，把电磁阀切换到中封式
        osDelay(1000);
        COM_CLOSE_OFF();
        COM_OPEN_OFF();
        
        return TRUE;

    }
    else                //3-不具备指令执行条件
    {

//        Log_printf(TMPry.ubLogFun,"不具备开门条件\r\n");
        return FALSE;
    }
//    #endif
}

/*
    * @name   Close
    * @brief  关闭舱门
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t Close(void)
{
 
    CylDoor.ucErr=0;

    if(CylDoor.ubInOk)//1-如果已经在关闭舱门位置，直接反馈关闭舱门成功
    {
        return TRUE;
    
    }
    else if(CylDoor.ubComIn)//2-如果具备关闭舱门条件，落实关闭舱门指令 
    {
        //先打开打开门，并延时250毫秒
        COM_OPEN_ON();
        CylDoor.ubValveOpen=TRUE;
        osDelay(250);
        //先关闭打开门
        COM_OPEN_OFF();
        CylDoor.ubValveOpen=FALSE;
        //再打开关闭门
        COM_CLOSE_ON();
        CylDoor.ubValveClose=TRUE;
            
        //延时检查开始
        Timer6.usCyl_Door_Timer=0;
            
        do
        {
            if(Timer6.usCyl_Door_Timer > TIMER_12s) //超时,12秒
            {
                CylDoor.ucErr=1;                        //气缸缩回故障
    //            Log_printf(TMPry.ubLogFun,"关门未到达\r\n");
                //return FALSE;
                break;
            }
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylDoor.ubInOk);
        //关门成功后延迟2s ，把电磁阀切换到中封式
        osDelay(1000);
        COM_CLOSE_OFF();
        COM_OPEN_OFF();
        return TRUE;

    }
    else                //3- 不具备指令执行条件
    {
    //
    //需要报故障,暂时使用打印功能替代
//        Log_printf(TMPry.ubLogFun,"不具备开门条件\r\n");
        return FALSE;
    }

}

/********************************************************
  End Of File
********************************************************/
