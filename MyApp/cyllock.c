/* Header */
/**
  ******************************************************************************
  * @file           : cyllock.c
  * @brief          : cyllock
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :安全上锁气缸
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static ubool_t ChkInOk(void);                         //检测气缸是否缩回达到
static ubool_t ChkOutOk(void);                        //检测气缸是否伸出达到
static ubool_t Lock(void);                            //上锁
static ubool_t Unlock(void);                          //解锁
/* Public variables-----------------------------------------------------------*/

CylLock_t  CylLock = 
{
    FALSE,      //ubool_t ubComIn;                          //气缸可缩回条件(上锁指令)
    FALSE,      //ubool_t ubComOut;                         //气缸可伸出条件（解锁指令）
    FALSE,      //ubool_t ubInOk;                           //气缸缩回达到（上锁位置到达）
    FALSE,      //ubool_t ubOutOk;                          //气缸可伸出达到（解锁位置到达）
    0,          //uint8_t ucErr;                            //气缸故障0-无故障 1-In故障 2-Out故障
    FALSE,      //ubool_t ubValveUnlock;                    //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubValveLock;                      //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubLockTreat;                      //上锁指令 需要处理
    FALSE,      //ubool_t ubUnlockTreat;                    //解锁指令 需要处理
    ChkInOk,    //ubool_t (*ChkInOk)(void);                 //检测气缸缩回是否达到
    ChkOutOk,   //ubool_t (*ChkOutOk)(void);                //检测气缸伸出是否达到
    Lock,       //ubool_t (*Lock)(void);                    //上锁
    Unlock      //ubool_t (*Unlock)(void);                  //解锁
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

    if(LOCK_ACT())//上锁位置传感器为Active
    {
        CylLock.ubInOk=TRUE;
        return TRUE;
    }
    else//否则
    {
        CylLock.ubInOk=FALSE;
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

    if(UNLOCK_ACT())  //解锁位置传感器Active
    {
        CylLock.ubOutOk=TRUE;
        return TRUE;
    } 
    else//否则
    {
        CylLock.ubOutOk=FALSE;
        return FALSE;
    }
    
}



/*
    * @name   Lock
    * @brief  上锁
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t Lock(void)
{
    CylLock.ucErr=0;//给初始值无故障
    
    if(CylLock.ubInOk)//1-如果已经在上锁位置，直接回复上锁成功
    {
        return TRUE;
    }
    else if(CylLock.ubComIn)//2-如果具备上锁条件，落实上锁指令
    {
         //先关闭解锁
        COM_UNLOCK_OFF();
        CylLock.ubValveUnlock=FALSE;
        //再打开上锁
        COM_LOCK_ON();
        CylLock.ubValveLock=TRUE;
            
        //延时检查开始
        Timer6.usCyl_Lock_Timer=0;
        do
        {
            if(Timer6.usCyl_Lock_Timer > TIMER_5s) //超时
            {
                CylLock.ucErr=1;                        //气缸缩回故障
//                Log_printf(TMPry.ubLogFun,"上锁未到达\r\n");
                //return FALSE;
                break;
            }
           osDelay(100);//把HAL_Delay(100)改成阻塞式延时osDelay(100)释放CPU
        
        }
        while(!CylLock.ubInOk);
    
        return TRUE;

    }
    else                //3- 不具备指令执行条件
    {


//        Log_printf(TMPry.ubLogFun,"上锁不具备执行条件\r\n");
        
        
        return FALSE;
    }

}

/*
    * @name   Unlock
    * @brief  解锁
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t Unlock(void)
{
    CylLock.ucErr=0;//给初始值无故障
    
    if(CylLock.ubOutOk)//1-如果已经在解锁位置，直接反馈解锁成功
    {
        return TRUE;
    }
    else if(CylLock.ubComOut)//2-如果具备解锁条件，落实解锁指令
    {

        //先关闭上锁
        COM_LOCK_OFF();
        CylLock.ubValveLock=FALSE;
            
        //再打开解锁
        COM_UNLOCK_ON();
        CylLock.ubValveUnlock=TRUE;
            
        //延时检查开始
        Timer6.usCyl_Lock_Timer=0;
        do
        {
            if(Timer6.usCyl_Lock_Timer > TIMER_5s) //超时
            {
                CylLock.ucErr=2;                        //气缸伸出故障
//                Log_printf(TMPry.ubLogFun,"解锁未到达\r\n");
                //return FALSE;
                break;
            }
           osDelay(100);//把HAL_Delay(100)改成阻塞式延时osDelay(100)释放CPU
        
        }
        while(!CylLock.ubOutOk);
        
        return TRUE;

    }
    else                    //3-不具备指令执行条件
    {

//        Log_printf(TMPry.ubLogFun,"解锁不具备执行条件\r\n");
        
        return FALSE;
    }

}

/********************************************************
  End Of File
********************************************************/
