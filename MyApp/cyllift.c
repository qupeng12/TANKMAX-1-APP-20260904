/* Header */
/**
  ******************************************************************************
  * @file           : cyllift.c
  * @brief          : cyllift
  ************************************************************  ******************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :罐盖提升气缸
  ******************************************************************************
  */
  /* Header */

  /* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/


/* Private variables----------------------------------------------------------*/
static ubool_t ChkInOk(void);                         //检测气缸是否缩回达到
static ubool_t ChkOutOk(void);                        //检测气缸是否伸出达到
static ubool_t Up(void);                              //提升罐盖
static ubool_t Down(void);                            //下降罐盖
/* Public variables-----------------------------------------------------------*/

CylLift_t  CylLift =
{
    FALSE,      //ubool_t ubComIn;                          //气缸可缩回条件
    FALSE,      //ubool_t ubComOut;                         //气缸可伸出条件
    FALSE,      //ubool_t ubInOk;                           //气缸缩回达到
    FALSE,      //ubool_t ubOutOk;                          //气缸伸出达到
    0,          //uint8_t ucErr;                            //0-无故障 1-In故障 2-Out故障
    FALSE,      //ubool_t ubValveUp;                        //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubValveDown;                      //FALSE-未激活；TRUE-激活
    FALSE,      //ubool_t ubUpTreat;                        //提升指令 需要处理
    FALSE,      //ubool_t ubDownTreat;                      //下降指令 需要处理
    ChkInOk,    //ubool_t (*ChkInOk)(void);                 //检测气缸缩回是否达到
    ChkOutOk,   //ubool_t (*ChkOutOk)(void);                //检测气缸伸出是否达到
    Up,         //ubool_t (*Up)(void);                      //提升罐盖
    Down        //ubool_t (*Down)(void);                    //下降罐盖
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

    if(DOWN_ACT())//下降罐盖位置传感器为Active  PF7
    {
        CylLift.ubInOk = TRUE;
        return TRUE;
    }
    else//否则
    {
        CylLift.ubInOk = FALSE;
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

    if(UP_ACT())  //提升罐盖位置传感器Active    PF6
    {
        CylLift.ubOutOk = TRUE;
        return TRUE;
    }
    else//否则
    {
        CylLift.ubOutOk = FALSE;
        return FALSE;
    }

}

/*
    * @name   Up
    * @brief  提升罐盖
    * @param  None
    * @retval None
    * @note

*/
static ubool_t Up(void)
{

    CylLift.ucErr = 0;//给初始值无故障    

    if(CylLift.ubOutOk) //1-如果已经在提升位置，直接反馈提升指令操作完成
    {
        return TRUE;
    }
    else if(CylLift.ubComOut)//2-如果具备提升条件，落实提升
    {
        //先关闭下降指令    PE5
        COM_DOWN_OFF();
        CylLift.ubValveDown = FALSE;
        //再打开提升指令        PE6
        COM_UP_ON();
        CylLift.ubValveUp = TRUE;


        //延时检查开始
        Timer6.usCyl_Lift_Timer = 0;

        do
        {
            if(Timer6.usCyl_Lift_Timer > TIMER_10s) //超时
            {
                CylLift.ucErr = 2;                        //气缸伸出故障
                //                Log_printf(TMPry.ubLogFun,"罐盖提升未到达\r\n");
                                //return FALSE;
                break;
            }
            osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU

        } while(!CylLift.ubOutOk);

        return TRUE;
    }

    else                    //3-不具备运行条件
    {
        //不具备指令执行条件
    //        Log_printf(TMPry.ubLogFun,"提升罐盖不具备执行条件\r\n");

        return FALSE;
    }

}

/*
    * @name   Down
    * @brief  下降罐盖
    * @param  None
    * @retval None
    * @note

*/
static ubool_t Down(void)
{
    CylLift.ucErr = 0;//给初始值无故障
    if(CylLift.ubInOk) //1-如果已经在下降位置了，直接反馈下降指令执行成功
    {
        return TRUE;
    }
    else if(CylLift.ubComIn)//2-如果具备下降条件，落实下降指令
    {
        //先关闭提升指令
        COM_UP_OFF();
        CylLift.ubValveUp = FALSE;

        //再打开下降指令
        COM_DOWN_ON();
        CylLift.ubValveDown = TRUE;

        //延时检查开始
        Timer6.usCyl_Lift_Timer = 0;
        do
        {
            if(Timer6.usCyl_Lift_Timer > TIMER_10s) //超时
            {
                CylLift.ucErr = 1;                        //气缸缩回故障
                //            Log_printf(TMPry.ubLogFun,"罐盖下降未到达\r\n");
                            //return FALSE;
                break;
            }
            osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU

        } while(!CylLift.ubInOk);
        return TRUE;
    }
    else                  //3-不具备指令执行条件
    {

        //        Log_printf(TMPry.ubLogFun,"下降罐盖不具备执行条件\r\n");

        return FALSE;
    }

}
/********************************************************
  End Of File
********************************************************/
