/* Header */
/**
  ******************************************************************************
  * @file           : cyldrain.c
  * @brief          : cyldrain
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :泄压（排放）气缸
  ******************************************************************************
  */
/* Header */

/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static ubool_t ChkOpenOk(void);                       //检测气缸是否打开达到
static ubool_t ChkCloseOk(void);                      //检测气缸是否关闭达到
static ubool_t DisChargeOn(void);                     //打开泄压
static ubool_t DisChargeOff(void);                    //关闭泄压
static ubool_t DisChargePrs(void);                    //泄压过程
static ubool_t DisChargeFoe(void);                    //强制泄压
/* Public variables-----------------------------------------------------------*/

CylDrain_t  CylDrain = 
{
    FALSE,          //ubool_t ubComOpen;                         //打开泄压条件
    FALSE,          //ubool_t ubComClose;                        //关闭泄压条件
    FALSE,          //ubool_t ubOpenOk;                          //气缸缩回达到
    FALSE,          //ubool_t ubCloseOk;                         //气缸伸出达到
    0,              //uint8_t ucErr;                             //打开泄压阀故障标志：0-无故障 1-In故障 2-Out故障
    FALSE,          //ubool_t ubErrPrs;                          //流程泄压故障标志：FALSE-无故障；TRUE-泄压流程超时故障
    FALSE,          //ubool_t ubAlarmPrs;                        //异常开罐标志：在流程泄压过程中，压力达到安全阀值后，超过3min，激活标志;FALSE-未超时 ；TRUE-超时
    FALSE,          //ubool_t ubValveDisOn;                      //FALSE-未激活；TRUE-激活
    FALSE,          //ubool_t ubValveDisOff;                     //FALSE-未激活；TRUE-激活
    FALSE,          //ubool_t ubDisChargeOnTreat;                //打开泄压阀指令 需要处理
    FALSE,          //ubool_t ubDisChargeOffTreat;               //关闭泄压阀指令 需要处理
    FALSE,          //ubool_t ubDisChargePrsTreat;               //泄压流程指令 需要处理
    FALSE,          //ubool_t ubDisChargePrsTimeOutTreat;        //泄压流程超时时间设定 需要处理
    FALSE,          //ubool_t ubDisChargePrsDelayTreat;          //泄压流程延时时间设定指令 需要处理
    FALSE,          //ubool_t ubEnAlarmPrs;                      //使能倒计时（当相对压力小于或等于0）
    TRUE,           //ubool_t ubDone;                            //泄压流程完成标记
    0,              //uint8_t ucPressCnt;                        //泄压流程中用于记录压力小于某数值的次数
    360,            //uint16_t usTimeOut;                        //泄压流程超时时间设定
    40,             //uint16_t usTimeDelay;                      //泄压流程延时定时器，单位秒（当相对压力小于零后倒计时）
    ChkOpenOk,      //ubool_t (*ChkOpenOk)(void);                //检测气缸打开是否达到
    ChkCloseOk,     //ubool_t (*ChkCloseOk)(void);               //检测气缸关闭是否达到
    DisChargeOn,    //ubool_t (*DisChargeOn)(void);              //打开泄压
    DisChargeOff,   //ubool_t (*DisChargeOff)(void);             //关闭泄压
    DisChargePrs,   //ubool_t (*DisChargePrs)(void);             //泄压流程
    DisChargeFoe    //ubool_t (*DisChargeFoe)(void);             //强制泄压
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

    if(DRNOPEN_ACT())//打开位置传感器为Active
    {
        CylDrain.ubOpenOk=TRUE;
        return TRUE;
    }
    else//否则
    {
        CylDrain.ubOpenOk=FALSE;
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

    if(DRNCLOSE_ACT())  //关闭位置传感器Active
    {
        CylDrain.ubCloseOk=TRUE;
        return TRUE;
    } 
    else//否则
    {
        CylDrain.ubCloseOk=FALSE;
        return FALSE;
    }
    
}


/*
    * @name   DischargeOn
    * @brief  打开泄压
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t DisChargeOn(void)
{
    CylDrain.ucErr=0;//给初始值无故障
    
    if(CylDrain.ubOpenOk)//1-如果已经在打开泄压阀位置，直接反馈打开泄压阀成功
    {
        return TRUE;
    }
    else if(CylDrain.ubComOpen)//2-如果具备打开泄压阀条件，落实打开泄压阀指令
    {
        //先关闭（关闭泄压）
        COM_DISCHARGEOFF_OFF();
        CylDrain.ubValveDisOff=FALSE;
        //再打开（打开泄压）
        COM_DISCHARGEON_ON();
        CylDrain.ubValveDisOn=TRUE;
        //延时检查开始
        Timer6.usCyl_Drain_Timer=0;
        do
        {
            if(Timer6.usCyl_Drain_Timer > TIMER_10s) //超时
            {
                CylDrain.ucErr=1;                        //气缸打开故障
//                Log_printf(TMPry.ubLogFun,"打开泄压阀未到达\r\n");
                //return FALSE;
                break;
            }
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylDrain.ubOpenOk);
        
        return TRUE;
    }
    else                    //3-不具备指令执行条件
    {

//        Log_printf(TMPry.ubLogFun,"打开泄压阀不具备执行条件\r\n");
        return FALSE;
    }

}

/*
    * @name   DisChargeOff
    * @brief  关闭泄压
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t DisChargeOff(void)
{
    CylDrain.ucErr=0;//给初始值无故障

    if(CylDrain.ubCloseOk)//1-如果已经在关闭泄压阀位置，直接反馈关闭泄压阀成功
    {
        return TRUE;
    }
    else if(CylDrain.ubComClose)//2-如果具备关闭泄压阀条件，落实关闭泄压阀指令
    {
        //先关闭(打开泄压）
        COM_DISCHARGEON_OFF();
        CylDrain.ubValveDisOn=FALSE;
        //再打开(关闭泄压)
        COM_DISCHARGEOFF_ON();
        CylDrain.ubValveDisOff=TRUE;
        //延时检查开始
        Timer6.usCyl_Drain_Timer=0;
        
        do
        {
            if(Timer6.usCyl_Drain_Timer > TIMER_10s) //超时
            {
                CylDrain.ucErr=2;                        //气缸关闭故障
//                Log_printf(TMPry.ubLogFun,"关闭泄压阀未到达\r\n");
                //return FALSE;
                break;
            }
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylDrain.ubCloseOk);
    
        return TRUE;
    
    }
    else                    //3-不具备指令执行条件
    {
//        Log_printf(TMPry.ubLogFun,"关闭泄压阀不具备执行条件！\r\n");
        return FALSE;
    }

}
/*
    * @name   DisChargePrs
    * @brief  泄压流程
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t DisChargePrs(void)
{
    ubool_t tmp=TRUE;
    //流程泄压故障清零
    CylDrain.ubErrPrs=FALSE;
    //异常开罐警告清零
    CylDrain.ubAlarmPrs=FALSE;
    //计数器清零
    CylDrain.ucPressCnt=0;
    //异常开罐计时器开始计时标志清零
    CylDrain.ubEnAlarmPrs=FALSE;

    if(CylDrain.ubDone&&CylDrain.ubOpenOk)//20250911 泄压流程完成条件增加泄压阀位置状态是否为打开   //1-如果泄压流程完成（之前是只判定泄压阀是否已经打开CylDrain.ubOpenOk，有BUG，现在改成是否泄压完成2023.12.26）
    {
//        Log_printf(TMPry.ubLogFun,"泄压流程已经结束\r\n");
        return TRUE;
    }
    else if(CylDrain.ubComOpen)//2-如果满足泄压条件
    {                              
        //延时检查开始
        Timer6.ulPrs_Drain_Timer=0;
        //打开泄压阀开始泄压
        if(!CylDrain.DisChargeOn()|| CylDrain.ucErr > 0 ) //如果 不具备泄压条件或泄压阀存在故障，结束流程
        {
//            Log_printf(TMPry.ubLogFun,"不具备泄压条件或打开泄压阀存在故障\r\n");
            //打开泄压阀存在故障
            CylDrain.ubErrPrs=TRUE;
            CylDrain.ubAlarmPrs=FALSE;
            //如果存在故障，直接返回：后续程序将不被执行
            return TRUE;
        }
        
        
        //如果打开泄压阀具备条件且不存在故障，将进入循环，将对异常开罐计时器及泄压流程超时故障计时器进行统计处理
        do
        {
            /**********************************异常开罐计时器统计*********************************/
            if(CylDrain.ubEnAlarmPrs)//相对压力值小于或等于0后，连续达到次数>=draPRESSVALVECNT 3次
            {
                if(tmp)//如果是第一次进来
                {
                    Timer6.usPrs_DrainAfter_Timer=0;
                    tmp=FALSE;
                }
                if(Timer6.usPrs_DrainAfter_Timer>TIMER_3min) //如果当相对压力小于或等于0后，超过3分钟
                {
//                    Log_printf(TMPry.ubLogFun,"相对压力小于0后，迟迟未泄压完成，时间超过3min\r\n");
                    CylDrain.ubEnAlarmPrs=FALSE;
                    CylDrain.ubErrPrs=FALSE;//流程泄压故障标志清零
                    CylDrain.ubAlarmPrs=TRUE;//异常开罐警告标志激活
                    //强制流程泄压完成
                    CylDrain.ubDone=TRUE;
                    Timer6.usPrs_DrainAfter_Timer=0;
                
                }
            }
             /**********************************流程泄压超时计时器统计*********************************/
            if(Timer6.ulPrs_Drain_Timer > CylDrain.usTimeOut*TIMER_1s) //超时
            {
                CylDrain.ubErrPrs=TRUE;                        //泄压流程超时故障
                CylDrain.ubAlarmPrs=TRUE;                      
//                Log_printf(TMPry.ubLogFun,"泄压流程超时！\r\n");
                break;
            }
            Log_printf(TMPry.ubLogFun,"CylDrain.ucPressCnt:%d---CylDrain.ubDone:%d\r\n",CylDrain.ucPressCnt,CylDrain.ubDone);

           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylDrain.ubDone);//&&CylDrain.ucFlag==3
        //维持泄压流程条件 1且2          [3.泄压流程超时直接退出]
        //1、泄压流程未完成
        //2、关闭泄压阀指令 没有下来时(取消通过关泄压指令来跳过流程泄压20240322)
        return TRUE;
    }
    else
    {
//        Log_printf(TMPry.ubLogFun,"泄压流程：不具备执行条件！\r\n");
        return FALSE;
    }


}
/*
    * @name   DischargeFoe
    * @brief  强制泄压
    * @param  None 
    * @retval None      
    * @note   
              
*/
static ubool_t DisChargeFoe(void)
{
    
    CylDrain.ucErr=0;//给初始值无故障
    
    if(CylDrain.ubOpenOk)//1-如果已经在打开泄压阀位置，直接反馈打开泄压阀成功
    {
        return TRUE;
    }
    else
    {
        //先关闭(关闭泄压）
        COM_DISCHARGEOFF_OFF();
        CylDrain.ubValveDisOff=FALSE;
        //再打开(打开泄压）
        COM_DISCHARGEON_ON();
        CylDrain.ubValveDisOn=TRUE;
        //延时检查开始
        Timer6.usCyl_Drain_Timer=0;
        do
        {
            if(Timer6.usCyl_Drain_Timer > TIMER_10s) //超时
            {
                CylDrain.ucErr=1;                        //气缸打开故障
//                Log_printf(TMPry.ubLogFun,"打开泄压阀未到达\r\n");
                break;
            }
           osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
        
        }
        while(!CylDrain.ubOpenOk);
        
        if(CylDrain.ucErr==1)
        {
            return FALSE;
        }
        else
        {
            return TRUE;
        }

    }
}
/********************************************************
  End Of File
********************************************************/
