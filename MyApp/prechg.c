/* Header */
/**
  ******************************************************************************
  * @file           : prechg.c
  * @brief          : prechg
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :控制预加压电磁阀
  *                 针对V1电路板，CubeMX里面配置的相关引脚默认需要设置High(V2电路相反:引脚默认需要设置LOW)
  *                 针对V1电路板，程序里面对GPIO设置为SET为不得电，RESET为得电（V2电路相反:SET为得电，RESET为不得电）
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/

static ubool_t PreChargeOn(void);                     //打开预加压阀
static void PreChargeOff(void);                       //关闭预加压阀
static ubool_t PreChargePrs(void);                    //预加压流程
/* Public variables-----------------------------------------------------------*/

PreChg_t  PreChg = 
{
    FALSE,              //ubool_t ubFlag;                         //指令类型：FALSE-关闭预加压阀；TRUE-预加压控制流程
    FALSE,              //ubool_t ubDone;                         //预加压流程完成标记FALSE-未完成；TRUE-完成  
    FALSE,              //ubool_t ubEnChg;                        //FALSE-不满足；TRUE-满足
    FALSE,              //ubool_t ubValve;                        //预加压电磁阀FALSE-未激活；TRUE-激活
    FALSE,              //ubool_t ubErrPrs;                       //FALSE-预加压流程无故障；TRUE-预备加压流程有故障
    90,                 //uint16_t usTimeOut;                     //预加压流程超时时间设定，秒
    2,                  //uint8_t ucTimeClear;                    //预加压流程清洗时间设定，秒
    0,                  //uint16_t usTarPress;                    //目标压力
    0.0f,               //float fCurPress;                        //当前压力
    FALSE,              //ubool_t ubSpFun;                         //特殊功能：FALSE-正常预加压,TRUE-先打开泄压阀（延迟一小段时间再关闭），再正常预加压
    FALSE,              //ubool_t ubPreChargeOnTreat;             //PreCharge On Treat  打开预加压阀指令 是否需要处理
    FALSE,              //ubool_t ubPreChargeOffTreat;            //PreCharge Off Treat  关预加压阀指令 是否需要处理
    FALSE,              //ubool_t ubPreChargePrsTreat;            //PreCharge Process Treat打开预加压流程指令 是否需要处理
    FALSE,              //ubool_t ubPreChargePrsTimeOutTreat;     //PreCharge Process TimeOut Treat 预加压流程超时时间设定指令 是否需要处理
    FALSE,              //ubool_t ubPreChargePrsTimeClearTreat;   //PreCharge Process Time Clear Treat 预加压流程清洗参数设定指令 是否需要处理
    PreChargeOn,        //ubool_t (*PreChargeOn)(void);           //打开预加压阀
    PreChargeOff,       //void (*PreChargeOff)(void);             //关闭预加压阀
    PreChargePrs,       //ubool_t (*PreChargePrs)(void);          //预加压流程
};

/* Private function prototypes------------------------------------------------*/      



/*
    * @name   PreChargeOn
    * @brief  打开预加压阀
    * @param  None 
    * @retval TRUE->执行成功；->FALSE不具备执行条件
    * @note   1、每次执行指令之前需要刷新状态，便于指令判断是否可以执行
*/
static ubool_t PreChargeOn(void)
{
    if(PreChg.ubEnChg)
    {
        COM_PRECHARGE_ON();
        PreChg.ubValve=TRUE;
        return TRUE;
    }
    else
    {
//        printf("打开预加压阀：不具备执行条件！\r\n");
        return FALSE;
    }


}

/*
    * @name   PreChargeOff
    * @brief  关闭预加压阀
    * @param  None 
    * @retval None      
*/
static void PreChargeOff(void)
{

    COM_PRECHARGE_OFF();
    PreChg.ubValve=FALSE;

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
    PreChg.ubDone=FALSE;
    
    if(PreChg.ubEnChg)
    {
        
         //给初始值无故障
         PreChg.ubErrPrs=FALSE;
        //延时检查开始
        Timer6.usPre_Charge_Timer=0;
        do
        {
            //打开预加压阀开始加压
            PreChg.PreChargeOn();
            printf("PreCharge_On_ing\r\n");
            if(Timer6.usPre_Charge_Timer > PreChg.usTimeOut*TIMER_1s) //超时 预加压超时设定值*1秒
            {
                PreChg.ubErrPrs=TRUE;                         //预加压超时，有故障
//                printf("预加压超时！\r\n");
                break;
            }
            printf("Pressure-Current：%d ;Pressure-Target:%d;Time：%d\r\n",(uint16_t)(PreChg.fCurPress*10) ,PreChg.usTarPress+prePRESSCON,(uint16_t)(Timer6.usPre_Charge_Timer/TIMER_1s));
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while( ((uint16_t)(PreChg.fCurPress*10) < (PreChg.usTarPress+prePRESSCON)) &&PreChg.ubFlag);
        //维持预加压流程条件 1 且 2           [3.预加压超时直接退出]
        //1.当前压力值 < （设定值+压力补偿系数）
        //2.关闭预加压阀45- 指令   没有下来(意思是通过关预加压阀指令来强制退出预加压流程的循环)

       //关闭预加压阀
        PreChg.PreChargeOff();
        
        if(!PreChg.ubErrPrs)//如果无故障，说明预加压流程完成
            PreChg.ubDone=TRUE;
        else//如果故障，预加压流程未完成
            PreChg.ubDone=FALSE;
        
        
        //Err=FALSE时到此预加压成功，Err=TRUE有故障
        return TRUE;
    }
    else
    {
//        printf("打开预加压阀：不具备执行条件！\r\n");
        return FALSE;
    }


}

/********************************************************
  End Of File
********************************************************/
