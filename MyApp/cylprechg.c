/* Header */
/**
  ******************************************************************************
  * @file           : cylprechg.c
  * @brief          : cylprechg
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2024.08
  * @note           :控制预加压气缸,电路板及程序均按双电控设计（实际电磁阀安装的是2位五通单电控电磁阀：断电默认关闭）
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static ubool_t ChkOpenOk(void);                       //检测气缸是否打开达到
static ubool_t ChkCloseOk(void);                      //检测气缸是否关闭达到
static ubool_t PreChargeOn(void);                     //打开预加压阀
static ubool_t PreChargeOff(void);                    //关闭预加压阀
static ubool_t PreChargePrs(void);                    //预加压流程
/* Public variables-----------------------------------------------------------*/

CylPreChg_t  CylPreChg = 
{
    FALSE,              //ubool_t ubFlag;                         //指令类型：FALSE-关闭预加压阀；TRUE-预加压控制流程
    FALSE,              //ubool_t ubDone;                         //预加压流程完成标记FALSE-未完成；TRUE-完成  
    FALSE,              //ubool_t ubEnChg;                        //FALSE-不满足；TRUE-满足
    FALSE,              //ubool_t ubValvePreOn;                   //打开预加压阀FALSE-未激活；TRUE-激活
    FALSE,              //ubool_t ubValvePreOff;                  //关闭预加压阀FALSE-未激活；TRUE-激活
    FALSE,              //ubool_t ubOpenOk;                       //打开预加压阀位置达到
    FALSE,              //ubool_t ubCloseOk;                      //关闭预加压阀位置达到
    0,                  //uint8_t ucErr;                          //打开预加压阀故障标志：0-无故障 1-In故障 2-Out故障
    FALSE,              //ubool_t ubErrPrs;                       //FALSE-预加压流程无故障；TRUE-预备加压流程有故障
    90,                 //uint16_t usTimeOut;                     //预加压流程超时时间设定，秒
    2,                  //uint8_t ucTimeClear;                    //预加压流程清洗时间设定，秒
    0,                  //uint16_t usTarPress;                    //目标压力
    0.0f,               //float fCurPress;                        //当前压力
    FALSE,              //ubool_t ubSpFun;                        //特殊功能：FALSE-正常预加压,TRUE-先打开泄压阀（延迟一小段时间再关闭），再正常预加压
    FALSE,              //ubool_t ubPreChargeOnTreat;             //PreCharge On Treat  打开预加压阀指令 是否需要处理
    FALSE,              //ubool_t ubPreChargeOffTreat;            //PreCharge Off Treat  关预加压阀指令 是否需要处理
    FALSE,              //ubool_t ubPreChargePrsTreat;            //PreCharge Process Treat打开预加压流程指令 是否需要处理
    FALSE,              //ubool_t ubPreChargePrsTimeOutTreat;     //PreCharge Process TimeOut Treat 预加压流程超时时间设定指令 是否需要处理
    FALSE,              //ubool_t ubPreChargePrsTimeClearTreat;   //PreCharge Process Time Clear Treat 预加压流程清洗参数设定指令 是否需要处理
    ChkOpenOk,          //ubool_t (*ChkOpenOk)(void);             //检测气缸打开是否达到
    ChkCloseOk,         //ubool_t (*ChkCloseOk)(void);            //检测气缸关闭是否达到
    PreChargeOn,        //ubool_t (*PreChargeOn)(void);           //打开预加压阀
    PreChargeOff,       //void (*PreChargeOff)(void);             //关闭预加压阀
    PreChargePrs,       //ubool_t (*PreChargePrs)(void);          //预加压流程
};

/* Private function prototypes------------------------------------------------*/      

/*
    * @name   ChkOpenOk
    * @brief  检测气缸打开是否达到
    * @param  None 
    * @retval None      
*/
static ubool_t ChkOpenOk(void)
{

    if(PRECHGOPEN_ACT())//打开位置传感器为Active
    {
        CylPreChg.ubOpenOk=TRUE;
        return TRUE;
    }
    else//否则
    {
        CylPreChg.ubOpenOk=FALSE;
        return FALSE;
    }
    
}

/*
    * @name   ChkCloseOk
    * @brief  检测气缸关闭是否达到
    * @param  None 
    * @retval None      
*/
static ubool_t ChkCloseOk(void)
{

    if(PRECHGCLOSE_ACT())  //关闭位置传感器Active
    {
        CylPreChg.ubCloseOk=TRUE;
        return TRUE;
    } 
    else//否则
    {
        CylPreChg.ubCloseOk=FALSE;
        return FALSE;
    }
    
}

/*
    * @name   PreChargeOn
    * @brief  打开预加压阀
    * @param  None 
    * @retval TRUE->执行成功；->FALSE不具备执行条件
    * @note   1、每次执行指令之前需要刷新状态，便于指令判断是否可以执行
*/
static ubool_t PreChargeOn(void)
{
    CylPreChg.ucErr=0;//给初始值无故障
    
    if(CylPreChg.ChkOpenOk())//1-如果已经在打开预加压阀位置，直接反馈打开预加压阀成功
    {
        return TRUE;
    }
    else if(CylPreChg.ubEnChg)//2-如果具备打开预加压阀条件，落实打开预加压阀指令
    {
        //先关闭（关闭预加压阀）
        COM_PRECHARGEOFF_OFF();
        CylPreChg.ubValvePreOff=FALSE;
        
        //再打开
        COM_PRECHARGEON_ON();
        CylPreChg.ubValvePreOn=TRUE;
        //延时检查开始
        Timer6.usCyl_Prechg_Timer=0;
        do
        {
            if(Timer6.usCyl_Prechg_Timer > TIMER_10s) //超时
            {
                CylPreChg.ucErr=1;                        //气缸打开故障
//                Log_printf(TMPry.ubLogFun,"打开预加压阀未到达\r\n");
                break;
            }
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylPreChg.ChkOpenOk()); //由于预加压阀位置传感器没有外部中断，每次需要读取一下状态
        
        return TRUE;
    }
    else
    {
//        Log_printf(TMPry.ubLogFun,"打开预加压阀：不具备执行条件！\r\n");
        return FALSE;
    }


}

/*
    * @name   PreChargeOff
    * @brief  关闭预加压阀
    * @param  None 
    * @retval TRUE->执行成功；->FALSE不具备执行条件
    * @note   1、每次执行指令之前需要刷新状态，便于指令判断是否可以执行
*/
static ubool_t PreChargeOff(void)
{
    CylPreChg.ucErr=0;//给初始值无故障

    if(CylPreChg.ChkCloseOk())//1-如果已经在关闭预加压阀位置，直接反馈关闭预加压阀成功
    {
        return TRUE;
    }
    else
    {
        //先关闭（打开预加压阀）
        COM_PRECHARGEON_OFF();
        CylPreChg.ubValvePreOn=FALSE;
        
        //再打开（关闭预加压阀）
        COM_PRECHARGEOFF_ON();
        CylPreChg.ubValvePreOff=TRUE;
        //延时检查开始
        Timer6.usCyl_Prechg_Timer=0;
        
        do
        {
            if(Timer6.usCyl_Prechg_Timer > TIMER_10s) //超时
            {
                CylPreChg.ucErr=2;                        //气缸关闭故障
//                Log_printf(TMPry.ubLogFun,"关闭预加压阀未到达\r\n");
                break;
            }
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylPreChg.ChkCloseOk());//由于预加压阀位置传感器没有外部中断，每次需要读取一下状态
        
        //根据ucErr结果进行区分
        if(CylPreChg.ucErr==0)
        {
            return TRUE;
        }
        else
        {
            return FALSE;
        
        }

    
    }



}


/*
    * @name   PreChargePrs
    * @brief  预加压流程
    * @param  None 
    * @retval TRUE->执行成功；->FALSE不具备执行条件
    * @note   
              
*/
static ubool_t PreChargePrs(void)
{
    //给定初值，预加压流程未完成
    CylPreChg.ubDone=FALSE;
    
    if(CylPreChg.ubEnChg)
    {
        
         //给初始值无故障
         CylPreChg.ubErrPrs=FALSE;
        //延时检查开始
        Timer6.usPrs_Prechg_Timer=0;
        do
        {
            //打开预加压阀开始加压
            CylPreChg.PreChargeOn();
            Log_printf(TMPry.ubLogFun,"PreCharge_On_ing\r\n");
            if(Timer6.usPrs_Prechg_Timer > CylPreChg.usTimeOut*TIMER_1s) //超时 预加压超时设定值*1秒
            {
                CylPreChg.ubErrPrs=TRUE;                         //预加压超时，有故障
//                Log_printf(TMPry.ubLogFun,"预加压超时！\r\n");
                break;
            }
            Log_printf(TMPry.ubLogFun,"Pressure-Current：%d ;Pressure-Target:%d;Time：%d\r\n",(uint16_t)(CylPreChg.fCurPress*10) ,CylPreChg.usTarPress+prePRESSCON,(uint16_t)(Timer6.usPrs_Prechg_Timer/TIMER_1s));
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while( ((uint16_t)(CylPreChg.fCurPress*10) < (CylPreChg.usTarPress+prePRESSCON)) &&CylPreChg.ubFlag);
        //维持预加压流程条件 1 且 2           [3.预加压超时直接退出]
        //1.当前压力值 < （设定值+压力补偿系数）
        //2.关闭预加压阀45- 指令   没有下来(意思是通过关预加压阀指令来强制退出预加压流程的循环)

       //关闭预加压阀
        CylPreChg.PreChargeOff();
        
        if(!CylPreChg.ubErrPrs)//如果无故障，说明预加压流程完成
            CylPreChg.ubDone=TRUE;
        else//如果故障，预加压流程未完成
            CylPreChg.ubDone=FALSE;
        
        
        //Err=FALSE时到此预加压成功，Err=TRUE有故障
        return TRUE;
    }
    else
    {
//        Log_printf(TMPry.ubLogFun,"打开预加压阀：不具备执行条件！\r\n");
        return FALSE;
    }


}

/********************************************************
  End Of File
********************************************************/
