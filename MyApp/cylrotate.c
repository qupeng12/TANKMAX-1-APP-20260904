/* Header */
/**
  ******************************************************************************
  * @file           : cylrotate.c
  * @brief          : cylrotate
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :罐盖旋转气缸
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static ubool_t ChkInOk(void);                         //检测气缸是否缩回达到
static ubool_t ChkOutOk(void);                        //检测气缸是否伸出达到
static ubool_t Diversion(void);                       //转开罐盖
static ubool_t Regress(void);                         //归中罐盖
/* Public variables-----------------------------------------------------------*/

CylRotate_t  CylRotate = 
{
    FALSE,      //ubool_t ubComIn;                          //气缸可缩回条件(归中罐盖指令)
    FALSE,      //ubool_t ubComOut;                         //气缸可伸出条件（转开罐盖指令）
    FALSE,      //ubool_t ubInOk;                           //气缸缩回达到（归中罐盖位置到达）
    FALSE,      //ubool_t ubOutOk;                          //气缸可伸出达到（转开罐盖位置到达）
    0,          //uint8_t ucErr;                            //气缸故障0-无故障 1-In故障 2-Out故障
    FALSE,      //ubool_t ubValveReg;                       //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubValveDiv;                       //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubDivTreat;                       //转开指令 需要处理
    FALSE,      //ubool_t ubRegTreat;                       //归中指令 需要处理
    ChkInOk,    //ubool_t (*ChkInOk)(void);                 //检测气缸缩回是否达到
    ChkOutOk,   //ubool_t (*ChkOutOk)(void);                //检测气缸伸出是否达到
    Diversion,  //ubool_t (*Diversion)(void);               //罐盖转开
    Regress     //ubool_t (*Regress)(void);                 //罐盖归中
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

    if(REGRESS_ACT())//归中罐盖位置传感器为Active
    {
        CylRotate.ubInOk=TRUE;
        return TRUE;
    }
    else//否则
    {
        CylRotate.ubInOk=FALSE;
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

    if(DIVERSION_ACT())  //转开罐盖位置传感器Active
    {
        CylRotate.ubOutOk=TRUE;
        return TRUE;
    } 
    else//否则
    {
        CylRotate.ubOutOk=FALSE;
        return FALSE;
    }
    
}


/*
    * @name   Diversion
    * @brief  转开罐盖
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t Diversion(void)
{
    CylRotate.ucErr=0;//给初始值无故障
    
    if(CylRotate.ubOutOk)//1-如果已经在转开位置，直接反馈转开成功
    {
        return TRUE;
    }
    else if(CylRotate.ubComOut)//2-如果具备转开条件，落实转开指令
    {
        //先关闭归中
        COM_REGRESS_OFF();
        CylRotate.ubValveReg=FALSE;
        //再打开转开
        COM_DIVERSION_ON();
        CylRotate.ubValveDiv=TRUE;
        //延时检查开始
        Timer6.usCyl_Rotate_Timer=0;
        do
        {
            if(Timer6.usCyl_Rotate_Timer > TIMER_5s) //超时
            {
                CylRotate.ucErr=2;                        //气缸伸出故障
//                Log_printf(TMPry.ubLogFun,"罐盖转开未到达\r\n");
                //return FALSE;
                break;
            }
           osDelay(500);//把HAL_Delay(500)改成阻塞式延时osDelay(500)释放CPU
        
        }
        while(!CylRotate.ubOutOk);
        
        return TRUE;
    }
    else                    //3-不具备指令执行条件
    {

//        Log_printf(TMPry.ubLogFun,"转开罐盖不具备执行条件\r\n");
        
        
        return FALSE;
    }
}

/*
    * @name   Regress
    * @brief  归中罐盖
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t Regress(void)
{
    CylRotate.ucErr=0;//给初始值无故障
     if(CylRotate.ubInOk)//1-如果已经在归中位置，直接恢复归中成功
    {
        return TRUE;
    }
     else if(CylRotate.ubComIn)//2-如果具备归中条件，落实归中指令
    {
        //先关闭转开
        COM_DIVERSION_OFF();
        CylRotate.ubValveDiv=FALSE;
        //再打开归中
        COM_REGRESS_ON();
        CylRotate.ubValveReg=TRUE;
        //延时检查开始
        Timer6.usCyl_Rotate_Timer=0;
        do
        {
            if(Timer6.usCyl_Rotate_Timer > TIMER_5s) //超时
            {
                CylRotate.ucErr=1;                        //气缸缩回故障
//                Log_printf(TMPry.ubLogFun,"罐盖归中未到达\r\n");
                //return FALSE;
                break;
            }
           osDelay(500);//把HAL_Delay(500)改成阻塞式延时osDelay(500)释放CPU
        
        }
        while(!CylRotate.ubInOk);
        
        return TRUE;
    }
    else                    //3-不具备指令执行条件
    {
    //
//        Log_printf(TMPry.ubLogFun,"归中罐盖不具备执行条件\r\n");
        return FALSE;
    }

}

/********************************************************
  End Of File
********************************************************/
