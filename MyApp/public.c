/* Header */
/**
  ******************************************************************************
  * @file           : public.c
  * @brief          : public
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           
  ******************************************************************************
  */
/* Header */
/* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/
#pragma import(__use_no_semihosting)             
//标准库需要的支持函数                 
struct __FILE 
{ 
    int handle; 

}; 
//定义_sys_exit()以避免使用半主机模式    
void _sys_exit(int x) 
{ 
    x = x; 
} 
//重定义fputc函数----即串口重定向USART3
int fputc(int ch, FILE *f)
{      
    while((pubHUART_DEBUG->SR&0x40)==0);//循环发送,直到发送完毕   
    pubHUART_DEBUG->DR = (uint8_t) ch;      
    return ch;
}

/* Private variables----------------------------------------------------------*/
FILE __stdout;  
/* Public variables-----------------------------------------------------------*/

/* Private function prototypes------------------------------------------------*/
static void Update(void);
static ubool_t EnergyPlatChk(void);
static ubool_t OriginPosChk(void);
static ubool_t EnHeating(void);
static void SVChk(void);
static ubool_t ClosePosChk(void);
static ubool_t ChgPosChk(void);
static void vGetStartTime(uint32_t*,uint32_t*);
static void vGetIntervalTime(uint32_t,uint32_t,uint32_t*,uint32_t*);

TMPry_t TMPry=
{
    TRUE,           //ubool_t ubPost;                           //0-关闭主动上报；1-打开主动上报
    TRUE,           //ubool_t ubCrossChkFun;                    //unsign char Cross Check Function 是否打开交叉检测功能 0-关闭；1-打开
    FALSE,          //ubool_t ubUpdating;                       //正在刷新0-不在运行；1-正在运行
    2023,           //uint16_t usYears;                         //仪器属性当前年份
    12,             //uint8_t  ucMouths;                        //仪器属性当前月份
    06,             //uint8_t  ucDays;                          //仪器属性当前日期
    40,             //uint8_t  ucTempOfAirDelta;                //仪器气体温度与载荷液温度差 default 40
    80.0f,          //float fDefTempOfResetPara;                //仪器属性默认复位开罐温度设定(初始值80.0f)
    1.0f,           //float fDefTempOfResetOffset;              //仪器属性默认复位开罐温度偏移量（用于打开安全锁前提条件）（初始值1.0f）
    9,              //uint32_t ulTotalNumOfFaultPara;           //仪器黑匣子记录严重故障条数
    FALSE,          //ubool_t ubOriginPosPry;                   //仪器属性是否在初始位置Original position property
    FALSE,          //ubool_t ubEnergyPlatPry;                  //仪器属性能源平台是否正常Energy platform property
    FALSE,          //ubool_t ubOriginPosTreat;                 //初始位置查询指令是否已处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubEnergyPlatTreat;                //能源平台查询指令是否已处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubSVTreat;                        //传感器及电磁阀查询指令是否已处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubSNTreat;                        //序列号查询指令是否已处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubVerTreat;                       //固件版本号查询指令是否已处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubDefTempOfResetTreat;            //仪器属性默认复位开罐温度设定指令 需要处理
    FALSE,          //ubool_t ubHandShakeTreat;                 //仪器握手指令是否已处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubDateSetTreat;                   //仪器设定日期指令是否已经处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubPrintEEPRomTreat;               //仪器黑匣子打印指令是否已经处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubClosePosChkTreat;               //查询初始位置指令是否已经处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubEmBtnChkTreat;                  //查询急停按钮指令是否已经处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubCrossChkOnTreat;                //打开位置互锁指令是否已经处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubCrossChkOffTreat;               //关闭位置互锁指令是否已经被处理，0-不需要处理，1-需要处理
    FALSE,          //ubool_t ubLogFun;                         //打印日志功能是否启用，0-不启用，1-启用
    FALSE,          //ubool_t ubLogFunTreat;                    //打印日志功能设置需要处理
    TRUE,           //ubool_t ubAliveHeat;                      //上位机状态加热标志
    pubALIVENUM,    //uint8_t ucAliveCnt;                       //上位机状态计数器,使用宏定义赋初始值
    Update,         //void(*Update)(void);                      //刷新所有气缸位置传感器状态
    EnergyPlatChk,  //ubool_t(*EnergyPlatChk)(void);            //Energy plateform check 能源平台检测
    OriginPosChk,   //ubool_t(*OriginPosChk)(void);             //Original position check 初始位置检测
    EnHeating,      //ubool_t(*EnHeating)(void);                //检测是否可以加热
    SVChk,          //void(*SVChk)(void);                       //传感器Sensor-电磁阀Valve检测
    ClosePosChk,    //ubool_t(*ClosePosChk)(void);              //Close position check 闭合位置检测
    ChgPosChk,      //ubool_t(*ChgPosChk)(void);                //Charge Position Check 加压位置检测
    vGetStartTime,  //void (*vGetStartTime)(uint32_t*,uint32_t*);                         //获取起始时间
    vGetIntervalTime//void (*vGetIntervalTime)(uint32_t,uint32_t,uint32_t*,uint32_t*);    //获取时间间隔
};
/*
    * @name   Update
    * @brief  仪器状态刷新
    * @param  None 
    * @retval None      
*/
static void Update(void)
{
    //如果正在运行
    if (TMPry.ubUpdating)
    {
        Log_printf(TMPry.ubLogFun,"Update is running!\r\n");
        return;
    }

    //正式开始运行，Updating置1
    TMPry.ubUpdating=TRUE;
//    Log_printf(TMPry.ubLogFun,"Updating\r\n");
    
    //所有条件检查一遍
    //0.急停开关检测
    EmStop.EmStopChk();
    //1.低压气源检测
    AirPress.AirPressChk();
    //2.风机检测
    FanExhaust.ExhaustChk();
    
    //3.水流量检测(已经被移至FTH_TASK)
    //FlowSensor.FlowChk();
    //4.环境温湿度检测(已经被移至FTH_TASK)
    //THSensor.Measure_PeriodMode();
    //5.旋转气缸
    CylRotate.ChkInOk();
    CylRotate.ChkOutOk();
    //6.提升气缸
    CylLift.ChkInOk();
    CylLift.ChkOutOk();
    //7.夹紧气缸
    CylClamp.ChkInOk();
    CylClamp.ChkOutOk();
    //8.上锁气缸
    CylLock.ChkInOk();
    CylLock.ChkOutOk();
    //9.舱门气缸
    CylDoor.ChkInOk();
    CylDoor.ChkOutOk();
    //10.泄压气缸
    CylDrain.ChkCloseOk();
    CylDrain.ChkOpenOk();
    //11.预加压气缸
    CylPreChg.ChkCloseOk();
    CylPreChg.ChkOpenOk();
    //12.门区域检测(移动到关门动作之前检测一次即可)
    ISensor.ISensorChk();

    //根据检测后的各组件状态，刷新指令运行的前提条件是否具备
    
    //如果开启位置互锁功能
    if(TMPry.ubCrossChkFun)
    {
        
       /*******************************A-转开罐盖指令执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-提升位置:CylLift.ubOutOk
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&CylLift.ubOutOk   )//
           CylRotate.ubComOut=TRUE;
       else
           CylRotate.ubComOut=FALSE;
       
       /*******************************B-归中罐盖指令执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-提升位置:CylLift.ubOutOk
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&CylLift.ubOutOk   ) //
           CylRotate.ubComIn=TRUE;
       else
           CylRotate.ubComIn=FALSE;
       
        /*******************************C-提升罐盖指令执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-松开位置:CylClamp.ubInOk
        //5-归中位置或转开位置:CylRotate.ubInOk || CylRotate.ubOutOk
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&CylClamp.ubInOk&&(CylRotate.ubInOk||CylRotate.ubOutOk))
       {
           CylLift.ubComOut=TRUE;

       }
       else
       {
           CylLift.ubComOut=FALSE;

       }
       
        /*******************************D-下降罐盖指令执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-松开位置:CylClamp.ubInOk
        //5-归中位置:CylRotate.ubInOk
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&CylClamp.ubInOk&&CylRotate.ubInOk)//
           CylLift.ubComIn=TRUE;
       else
           CylLift.ubComIn=FALSE;
       
       /*******************************E-夹紧卡箍指令执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-下降位置:CylLift.ubInOk
        //5-归中位置:CylRotate.ubInOk
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&CylLift.ubInOk&&CylRotate.ubInOk)
           CylClamp.ubComOut=TRUE;
       else
           CylClamp.ubComOut=FALSE;
       
       /*******************************F-松开卡箍指令执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-归中位置或转开位置：CylRotate.ubInOk || CylRotate.ubOutOk
        //5-解锁位置:CylLock.ubOutOk
        //6-[罐内相对压力小于或等于0 且大于-2（排除断线）] or [压力传感器超级权限TPSensor.ubPSSuper==TRUE] 即((TPSensor.fPress2 <=0.0f && TPSensor.fPress2>-2.0f)||TPSensor.ubPSSuper)
        //6-泄压流程完成 CylDrain.ubDone 或压力传感器超级权限TPSensor.ubPSSuper
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&(CylRotate.ubInOk || CylRotate.ubOutOk)&&CylLock.ubOutOk&&(CylDrain.ubDone||TPSensor.ubPSSuper))
           CylClamp.ubComIn=TRUE;
       else
           CylClamp.ubComIn=FALSE;
       

       /*******************************G-打开泄压阀指令执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-温度小于:TPSensor.fTempLiq2< 默认复位开罐温度+默认复位开罐温度的补偿参数
        //5-预加压电磁关:!PreChg.ubValve（去掉该条件：为了实现清洗流程：打开预加压阀之前打开泄压阀一小段时间） &&!PreChg.ubValve
       if(!EmStop.ubErr && !AirPress.ubErr && AirPress.ubValve && TPSensor.fTempLiq2 < (TMPry.fDefTempOfResetPara+TMPry.fDefTempOfResetOffset)  ) //温度低于76.0f度可以泄压 
           CylDrain.ubComOpen=TRUE;
       else
           CylDrain.ubComOpen=FALSE;
           
        /*******************************H-关闭泄压阀指令执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve)
           CylDrain.ubComClose=TRUE;
       else
           CylDrain.ubComClose=FALSE;
       
       
       
       /*******************************I-上锁指令执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-夹紧位置:CylClamp.ubOutOk
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&CylClamp.ubOutOk) //
           CylLock.ubComIn=TRUE;
       else
           CylLock.ubComIn=FALSE;

        /*******************************J-解锁条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-[罐内相对压力小于或等于0 且大于-2（排除断线）] or [压力传感器超级权限TPSensor.ubPSSuper==TRUE] 即((TPSensor.fPress2 <=0.0f && TPSensor.fPress2>-2.0f)||TPSensor.ubPSSuper)
        //4-泄压流程完成 CylDrain.ubDone 或压力传感器超级权限TPSensor.ubPSSuper
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&(CylDrain.ubDone||TPSensor.ubPSSuper)) 
       {
           CylLock.ubComOut=TRUE;

       }
       else
       {
           CylLock.ubComOut=FALSE;

       }  
       
       /*******************************K-打开舱门执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve)
            CylDoor.ubComOut=TRUE;
       else
           CylDoor.ubComOut=FALSE;
       
       /*******************************L-关闭舱门执行条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-红外传感器未检测到异物: !ISensor.ubErr
       if (!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&!ISensor.ubErr)
            CylDoor.ubComIn=TRUE;
       else
           CylDoor.ubComIn=FALSE;
       
        /*******************************M-是否满足打开预加压阀条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-仪器在可加压位置:TMPry.ChgPosChk()
        //5-磁控管属性中极限温度Magnetron.usTempMaxLimitPara 大于0(压力传感器超级权限使能时，不能打开预加压阀)
       
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&TMPry.ChgPosChk()&& Magnetron.usTempMaxLimitPara > 0) 
           CylPreChg.ubEnChg=TRUE;
       else
           CylPreChg.ubEnChg=FALSE;
    }
    
    //如果关闭位置互锁功能
    else
      {
          if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve) //如果没有急停且低压气源传感器ok及低压气源电磁阀打开
          {
              //归中
              CylRotate.ubComIn=TRUE;
              //转开
              CylRotate.ubComOut=TRUE;
              
              //下降
              CylLift.ubComIn=TRUE;
              //提升
              CylLift.ubComOut=TRUE;
              
              
              //松开 必须检查压力（相对压力小于等于0 且 大于-2.0）或压力传感器的超级权限 (TPSensor.fPress2 <=0.0f && TPSensor.fPress2>-2.0f)||TPSensor.ubPSSuper
              //松开 必须检查泄压流程是否完成 或 压力传感器超级权限 (CylDrain.ubDone||TPSensor.ubPSSuper)
              if(CylDrain.ubDone||TPSensor.ubPSSuper)
                  CylClamp.ubComIn=TRUE;
              else
                  CylClamp.ubComIn=FALSE;
              //夹紧
              CylClamp.ubComOut=TRUE;
              
              
              //上锁
              CylLock.ubComIn=TRUE;
             
              //解锁 必须检查压力（相对压力小于等于0 且 大于-2.0）或压力传感器的超级权限
              //解锁 必须检查泄压流程是否完成 或 压力传感器超级权限 (CylDrain.ubDone||TPSensor.ubPSSuper)
              if(CylDrain.ubDone||TPSensor.ubPSSuper)
                  CylLock.ubComOut=TRUE;
              else
                  CylLock.ubComOut=FALSE;
              
              //泄压及保压
              CylDrain.ubComOpen=TRUE;
              CylDrain.ubComClose=TRUE;
              //开门及关门
              CylDoor.ubComIn=TRUE;
              CylDoor.ubComOut=TRUE;
              //预加压
              CylPreChg.ubEnChg=TRUE;
          }
          else   //如果急停或低压传感器NG或低压气源电磁未打开
          {
              //归中及转开
              CylRotate.ubComIn=FALSE;
              CylRotate.ubComOut=FALSE;
              //下降及提升
              CylLift.ubComIn=FALSE;
              CylLift.ubComOut=FALSE;
              //松开及夹紧
              CylClamp.ubComIn=FALSE;
              CylClamp.ubComOut=FALSE;
              //解锁及上锁
              CylLock.ubComIn=FALSE;
              CylLock.ubComOut=FALSE;
              //泄压及保压
              CylDrain.ubComOpen=FALSE;
              CylDrain.ubComClose=FALSE;
              //关门及开门
              CylDoor.ubComIn=FALSE;
              CylDoor.ubComOut=FALSE;
              //预加压
              CylPreChg.ubEnChg=FALSE;
          
          }
      }
      
      
      /*********************************以下不受位置互锁约束************************************/

       /*******************************N-泄压流程完成条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-罐内相对压力小于或等于0 且大于-2（排除断线）
        //5-相对压力小于或等于0后计数器读到TMPry.usDrainPrsDelayPara次满足 //20240703之前使用宏定义draPRESSCNT
       if(!EmStop.ubErr&&!AirPress.ubErr&&AirPress.ubValve&&TPSensor.fPress2 <=0.0f && TPSensor.fPress2>-2.0f) //相对压力值小于或等于0 且大于-2（-10线断开）
       {
           CylDrain.ucPressCnt++;
           if(CylDrain.ucPressCnt>=draPRESSVALVECNT)//相对压力小于或等于0 后，连续达到次数统计达到异常泄压的安全阀值且异常开罐开始计时标志未使能
           {
               //只要满足一次条件（相对压力<=0后，连续达到3次），就使能异常开罐计时器开始计时标志，后续再发现相对压力>0,不影响异常开罐计时器开始计时的使能标志
//               Log_printf(TMPry.ubLogFun,"Discharge abnormal counting:%d | Setting:%d\r\n",CylDrain.ucPressCnt,CylDrain.usTimeDelay);
               //使能异常开罐计时器开始计时标志
               CylDrain.ubEnAlarmPrs=TRUE;
           }
           if(CylDrain.ucPressCnt>=CylDrain.usTimeDelay||CylDrain.ubAlarmPrs) //相对压力小于或等于0后，连续达到次数满足设定值 TMPry.usDrainPrsDelayPara//20240703之前使用宏定义draPRESSCNT
           {
//               Log_printf(TMPry.ubLogFun,"Discharge process done:%d | Setting:%d\r\n",CylDrain.ucPressCnt,CylDrain.usTimeDelay);
               CylDrain.ucPressCnt=0;
               CylDrain.ubDone=TRUE;
           }
       }
       else  if(TPSensor.fPress2 >0.0f || TPSensor.fPress2<=-2.0f)//只要相对压力大于零或断线即相对压力小于或等于-2  且不属于异常开罐警告 
       {
//               Log_printf(TMPry.ubLogFun,"连续相对压力小于零计数器及泄压流程完成标志被清零\r\n");
               CylDrain.ucPressCnt=0;
               if(!(CylDrain.ubErrPrs==FALSE && CylDrain.ubAlarmPrs==TRUE)) //如果不属于异常开罐警告
                CylDrain.ubDone=FALSE;

       }
       else
       {
           //只用于调试
//           Log_printf(TMPry.ubLogFun,"EmStop.ubErr:%d--AirPress.ubErr:%d--TPSensor.fPress2:%3.3f---TPSensor.fPress2SensorZero:%3.3f\r\n",EmStop.ubErr,AirPress.ubErr,TPSensor.fPress2,TPSensor.fPress2SensorZero);
       
       }

      
      
       /*******************************O-是否满足吹罐条件*******************************/
        //1-非急停:!EmStop.ubErr
        //2-低压气源:!AirPres.Err
        //3-低压气源电磁阀开:AirPress.ubValve
        //4-机器在初始位置:TMPry.OriginPosChk()
       if(!EmStop.ubErr&& !AirPress.ubErr&&AirPress.ubValve&&TMPry.OriginPosChk())
           TnkBlow.ubEnBlow=TRUE;
       else
           TnkBlow.ubEnBlow=FALSE;

       /*******************************P-是否满足打开低压气源条件*******************************/
        //1-非急停:!EmStop.ubErr       
       if(!EmStop.ubErr)
           AirPress.ubEnOn=TRUE;
       else
           AirPress.ubEnOn=FALSE;
       
       /*******************************Q-是否满足关低压气源条件*******************************/
       //1-急停：EmStop.ubErr 或2-泄压流程完成 或压力传感器超级权限
       if(EmStop.ubErr||CylDrain.ubDone||TPSensor.ubPSSuper)
           AirPress.ubEnOff=TRUE;
       else
           AirPress.ubEnOff=FALSE;

       /*******************************R-初始位置查询 ,用于主动上报*******************************/
       if(TMPry.OriginPosChk())
           TMPry.ubOriginPosPry=TRUE;
       else
           TMPry.ubOriginPosPry=FALSE;
       /*******************************S-能源平台查询 ，用于主动上报*******************************/
       if(TMPry.EnergyPlatChk())
           TMPry.ubEnergyPlatPry=TRUE;
       else
           TMPry.ubEnergyPlatPry=FALSE;
       
       
       //最后置0
       TMPry.ubUpdating=FALSE;
}

/*
    * @name   EnergyPlatChk
    * @brief  Energy Plateform Check 能源平台检测
    * @param  None 
    * @retval True->能源平台ok False->能源平台NG
*/
static ubool_t EnergyPlatChk(void)
{
    
    //1、急停按钮未被按下：!EmStop.ubErr
    //2、低压气源压力正常：!AirPres.Err
    //3、低压气源电磁阀开:AirPres.Valve
    //4、冷却水流量正常：!FlowSensor.ubErr
    //5、温度传感器正常:TPSensor.TSErr==FALSE
    //6、压力传感器正常:TPSensor.PSErr==FALSE
    //7、磁控管温度正常:TPSensor.TMagErr==FALSE
    //8、MCU温度正常:TPSensor.TMcuErr==FALSE
    //9、环境温度正常:THSensor.ubTempEntErr==FALSE
    //10、环境湿度正常:THSensor.ubHumEntErr==FALSE
    //11、压力传感器相对零点正常:TPSensor.PSZErr==FALSE
    if(
            (!EmStop.ubErr)
            &&(!AirPress.ubErr)
            &&(AirPress.ubValve)
            &&(!FlowSensor.ubErr)
            &&(!TPSensor.ubTempSensorErr)
            &&(!TPSensor.ubPressSensorErr)
            &&(!TPSensor.ubTempMagErr)
            &&(!TPSensor.ubTempMcuErr)
            &&(!THSensor.ubTempEntErr)
            &&(!THSensor.ubHumEntErr)
            &&(!TPSensor.ubPressSensorZeroErr)
        )
    {

//        Log_printf(TMPry.ubLogFun,"能源平台OK\r\n");
        return TRUE;
    }
    else
    {
//        Log_printf(TMPry.ubLogFun,"能源平台异常!(急停-气源传感器-冷却水-气源电磁阀)\r\n");
        return FALSE;
    }
}
/*
    * @name   OriginPosChk
    * @brief  Origin Position Check 初始位置检测
    * @param  None 
    * @retval True->机器位于初始位置 False->机器不在初始位置
*/
static ubool_t OriginPosChk(void)
{

    //1、旋转气缸正常且转开位置到达：CylRotate.ucErr==0&&CylRotate.ubOutOk
    //2、提升气缸正常且提升位置到达：CylLift.ucErr==0&&CylLift.ubOutOk
    //3、夹紧气缸正常且松开位置到达：CylClamp.ucErr==0&&CylClamp.ubInOk
    //4、上锁气缸正常且解锁位置到达：CylLock.ucErr==0&&CylLock.ubOutOk
    //5、泄压气缸正常：CylDrain.ucErr==0&&CylDrain.ubOpenOk                                //20250911初始位置增加泄压位置为开条件// 20240722修改为只检查是否故障 5、泄压气缸正常且保压位置到达：CylDrain.ucErr==0&&CylDrain.ubCloseOk
    //6、舱门气缸正常且开门位置到达：CylDoor.ucErr==0&&CylDoor.ubOutOk

    if(
        
            (CylRotate.ucErr==0&&CylRotate.ubOutOk) 
            &&(CylLift.ucErr==0&&CylLift.ubOutOk) 
            &&(CylClamp.ucErr==0&&CylClamp.ubInOk) 
            &&(CylLock.ucErr==0&&CylLock.ubOutOk) 
            &&(CylDrain.ucErr==0&&CylDrain.ubOpenOk)                                        //20250911初始位置增加泄压位置为开条件// 20240722修改为只检查是否故障 &&CylDrain.ubCloseOk
            &&(CylDoor.ucErr==0&&CylDoor.ubOutOk)

      )
    {
//       Log_printf(TMPry.ubLogFun,"在初始位置OK\r\n");
        return TRUE;
    }

    else
    {
//       Log_printf(TMPry.ubLogFun,"未在初始位置!(转开-提升-松开-解锁-保压-开舱-)\r\n");
       return FALSE;
    }

}

/*
    * @name   ClosePosChk
    * @brief  Close Position Check 闭合位置检测
    * @param  None 
    * @retval True->机器位于闭合位置 False->机器不在闭合位置
*/
static ubool_t ClosePosChk(void)
{
    //1、旋转气缸正常且归中位置到达：CylRotate.ucErr==0&&CylRotate.ubInOk
    //2、提升气缸正常且下降位置到达：CylLift.ucErr==0&&CylLift.ubInOk
    //3、夹紧气缸正常且夹紧位置到达：CylClamp.ucErr==0&&CylClamp.ubOutOk
    //4、上锁气缸正常且上锁位置到达：CylLock.ucErr==0&&CylLock.ubInOk
    //5、泄压气缸正常且保压位置到达：CylDrain.ucErr==0&&CylDrain.ubCloseOk
    //6、舱门气缸正常：CylDoor.ucErr==0 -----------------如果开门也允许加热，需要屏蔽这个条件：且关门位置到达 &&CylDoor.ubInOk
    if( 
            (CylRotate.ucErr==0&&CylRotate.ubInOk) 
             &&(CylLift.ucErr==0&&CylLift.ubInOk) 
             &&(CylClamp.ucErr==0&&CylClamp.ubOutOk) 
             &&(CylLock.ucErr==0&&CylLock.ubInOk) 
             &&(CylDrain.ucErr==0&&CylDrain.ubCloseOk)
             &&(CylDoor.ucErr==0)                           //&&CylDoor.ubInOk
    
      )
    {
//       Log_printf(TMPry.ubLogFun,"在闭合位置OK\r\n");
        return TRUE;
    }

    else
    {
//       Log_printf(TMPry.ubLogFun,"未在闭合位置!(气源-归中-下降-夹紧-上锁-保压)\r\n");
       return FALSE;
    }

}

/*
    * @name   ChgPosChk
    * @brief  Charge Position Check 加压位置检测
    * @param  None 
    * @retval True->允许加压 False->不允许加压
*/
static ubool_t ChgPosChk(void)
{
    //1、旋转气缸正常且归中位置到达：CylRotate.ucErr==0&&CylRotate.ubInOk
    //2、提升气缸正常且下降位置到达：CylLift.ucErr==0&&CylLift.ubInOk
    //3、夹紧气缸正常且夹紧位置到达：CylClamp.ucErr==0&&CylClamp.ubOutOk
    //4、上锁气缸正常且上锁位置到达：CylLock.ucErr==0&&CylLock.ubInOk
    //5、泄压气缸正常：CylDrain.ucErr==0-------------20240722取消泄压阀关闭条件，目的是为了实现清洗时，先打开泄压阀并保持一小段时间，再打开预加压阀 5、泄压气缸正常且保压位置到达：CylDrain.ucErr==0&&CylDrain.ubCloseOk
    //6、舱门气缸正常：CylDoor.ucErr==0 -----------------如果开门也允许预加压，需要屏蔽这个条件：且关门位置到达 &&CylDoor.ubInOk
    if( 
            (CylRotate.ucErr==0&&CylRotate.ubInOk) 
             &&(CylLift.ucErr==0&&CylLift.ubInOk) 
             &&(CylClamp.ucErr==0&&CylClamp.ubOutOk) 
             &&(CylLock.ucErr==0&&CylLock.ubInOk) 
             &&(CylDrain.ucErr==0)                      //&&CylDrain.ubCloseOk 20240722取消泄压阀关闭条件，目的是为了实现清洗时，先打开泄压阀并保持一小段时间，再打开预加压阀
             &&(CylDoor.ucErr==0)                       //&&CylDoor.ubInOk
    
      )
    {
//       Log_printf(TMPry.ubLogFun,"可以加压OK\r\n");
        return TRUE;
    }

    else
    {
       return FALSE;
    }

}

/*
    * @name   EnHeating
    * @brief  检测是否具备加热条件
    * @param  None 
    * @retval True->可以加热 False->不具备加热条件
*/
static ubool_t EnHeating(void)
{
    //1、能源平台OK EPChk()->TRUE (包括非急停)
    //2、机器位于闭合位置 CPChk()->TRUE
    //3、是否已经预加压：预加压完成标志

    if(TMPry.EnergyPlatChk()&&TMPry.ClosePosChk()&&CylPreChg.ubDone)
    {
//        Log_printf(TMPry.ubLogFun,"加热条件OK\r\n");
        return TRUE;
    }

    else
    {
//        Log_printf(TMPry.ubLogFun,"不具备加热条件！(能源-闭合-预加压)\r\n");
        return FALSE;
    
    }

}

/*
    * @name   SVChk
    * @brief  传感器-电磁阀检测
    * @param  None 
    * @retval None      
*/
static void SVChk(void)
{
    Log_printf(TMPry.ubLogFun,"----------------------Print Vavle Info.----------------------\r\n");

if (AirPress.ubValve)
    Log_printf(TMPry.ubLogFun,"MainSwitch-AP:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"MainSwitch-AP:Off\r\n");

if (CylLift.ubValveUp)
    Log_printf(TMPry.ubLogFun,"CylLift-Up:On  ");
else
    Log_printf(TMPry.ubLogFun,"CylLift-Up:Off  ");

if (CylLift.ubValveDown)
    Log_printf(TMPry.ubLogFun,"CylLift-Down:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"CylLift-Down:Off\r\n");

if (CylRotate.ubValveDiv)
    Log_printf(TMPry.ubLogFun,"CylRotate-Div:On  ");
else
    Log_printf(TMPry.ubLogFun,"CylRotate-Div:Off  ");

if (CylRotate.ubValveReg)
    Log_printf(TMPry.ubLogFun,"CylRotate-Reg:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"CylRotate-Reg:Off\r\n");


if (CylLock.ubValveUnlock)
    Log_printf(TMPry.ubLogFun,"CylLock-Unlock:On  ");
else
    Log_printf(TMPry.ubLogFun,"CylLock-Unlock:Off  ");

if (CylLock.ubValveLock)
    Log_printf(TMPry.ubLogFun,"CylLock-Lock:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"CylLock-Lock:Off\r\n");



if (CylClamp.ubValveRelease)
    Log_printf(TMPry.ubLogFun,"CylClamp-Release:On  ");
else
    Log_printf(TMPry.ubLogFun,"CylClamp-Release:Off  ");


if (CylClamp.ubValveClamp)
    Log_printf(TMPry.ubLogFun,"CylClamp-Clamp:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"CylClamp-Clamp:Off\r\n");

if (CylPreChg.ubValvePreOn)
    Log_printf(TMPry.ubLogFun,"PreChargeOn:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"PreChargeOn:Off\r\n");

if (CylDrain.ubValveDisOn)
    Log_printf(TMPry.ubLogFun,"DCylDrain-Dis:On  ");
else
    Log_printf(TMPry.ubLogFun,"CylDrain-Dis:Off  ");

if (CylDrain.ubValveDisOff)
    Log_printf(TMPry.ubLogFun,"CylDrain-Pre:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"CylDrain-Pre:Off\r\n");

if (CylDoor.ubValveOpen)
    Log_printf(TMPry.ubLogFun,"CylDoor-Open:On  ");
else
    Log_printf(TMPry.ubLogFun,"CylDoor-Open:Off  ");

if (CylDoor.ubValveClose)
    Log_printf(TMPry.ubLogFun,"CylDoor-Close:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"CylDoor-Close:Off\r\n");

if (TnkBlow.ubValve)
    Log_printf(TMPry.ubLogFun,"TnkBlow:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"TnkBlow:Off\r\n");

if (FanExhaust.ubValve)
    Log_printf(TMPry.ubLogFun,"FanExhaust:On\r\n");
else
    Log_printf(TMPry.ubLogFun,"FanExhaust:Off\r\n");

    Log_printf(TMPry.ubLogFun,"----------------------Print Sensor Info.----------------------\r\n");

if (!FlowSensor.ubErr)
    Log_printf(TMPry.ubLogFun,"Cooling:OK\r\n");
else
    Log_printf(TMPry.ubLogFun,"Cooling:NG\r\n");

if (CylLift.ubOutOk)
    Log_printf(TMPry.ubLogFun,"CylLift-Up:OK     ");
else
    Log_printf(TMPry.ubLogFun,"CylLift-Up:NG     ");

if (CylLift.ubInOk)
    Log_printf(TMPry.ubLogFun,"CylLift-Down:OK\r\n");
else
    Log_printf(TMPry.ubLogFun,"CylLift-Down:NG\r\n");


if (CylRotate.ubOutOk)
    Log_printf(TMPry.ubLogFun,"CylRotate-Div:OK     ");
else
    Log_printf(TMPry.ubLogFun,"CylRotate-Div:NG     ");

if (CylRotate.ubInOk)
    Log_printf(TMPry.ubLogFun,"CylRotate-Reg:OK \r\n");
else
    Log_printf(TMPry.ubLogFun,"CylRotate-Reg:NG \r\n");

if (CylLock.ubOutOk)
    Log_printf(TMPry.ubLogFun,"CylLock-Unlock:OK     ");
else
    Log_printf(TMPry.ubLogFun,"CylLock-Unlock:NG     ");

if (CylLock.ubInOk)
    Log_printf(TMPry.ubLogFun,"CylLock-Lock:OK \r\n");
else
    Log_printf(TMPry.ubLogFun,"CylLock-Lock:NG \r\n");

if (CylClamp.ubInOk)
    Log_printf(TMPry.ubLogFun,"CylClamp-Release:OK     ");
else
    Log_printf(TMPry.ubLogFun,"CylClamp-Release:NG     ");

if (CylClamp.ubOutOk)
    Log_printf(TMPry.ubLogFun,"CylClamp-Clamp:OK\r\n");
else
    Log_printf(TMPry.ubLogFun,"CylClamp-Clamp:NG\r\n");

if (CylDrain.ubCloseOk)
    Log_printf(TMPry.ubLogFun,"CylDrain-Close:OK     ");
else
    Log_printf(TMPry.ubLogFun,"CylDrain-Close:NG     ");

if (CylDrain.ubOpenOk)
    Log_printf(TMPry.ubLogFun,"CylDrain-Open:OK \r\n");
else
    Log_printf(TMPry.ubLogFun,"CylDrain-Open:NG \r\n");



if (CylDoor.ubOutOk)
    Log_printf(TMPry.ubLogFun,"CylDoor-Open:OK     ");
else
    Log_printf(TMPry.ubLogFun,"CylDoor-Open:NG     ");
if (CylDoor.ubInOk)
    Log_printf(TMPry.ubLogFun,"CylDoor-Close:OK\r\n");
else
    Log_printf(TMPry.ubLogFun,"CylDoor-Close:NG\r\n");

if (ISensor.ISensorChk())
    Log_printf(TMPry.ubLogFun,"InfraredDetect:OK\r\n");
else
    Log_printf(TMPry.ubLogFun,"InfraredDetect:NG\r\n");
if (!AirPress.ubErr)
    Log_printf(TMPry.ubLogFun,"AirPressure:OK\r\n");
else
    Log_printf(TMPry.ubLogFun,"AirPressure:NG\r\n");
    Log_printf(TMPry.ubLogFun,"----------------------Print TankMax Info.----------------------\r\n");

    Log_printf(TMPry.ubLogFun,"Temperature:%3.2f------%3.2f\r\n",Magnetron.fCurTemp,( (TPSensor.ucTemp_H<<8)| TPSensor.ucTemp_L )*0.01f );
    Log_printf(TMPry.ubLogFun,"Pressure:%3.2f------%3.2f\r\n",Magnetron.fCurPress,( (TPSensor.ucPress_H<<8)| TPSensor.ucPress_L )*0.01f );
    Log_printf(TMPry.ubLogFun,"MW-Supply Power:%3.2f------%3.2f\r\n",Magnetron.fMagPower,( (Magnetron.ucMagPower_HH<<24)| (Magnetron.ucMagPower_H<<16) | (Magnetron.ucMagPower_L<<8) |Magnetron.ucMagPower_LL   )*0.01f);
    Log_printf(TMPry.ubLogFun,"Magnetron Power:%3.2f\r\n",Magnetron.fMagPower);
    Log_printf(TMPry.ubLogFun,"Environment Humidity:%d\r\n",THSensor.ucHumEnt);                   
    Log_printf(TMPry.ubLogFun,"Temp of Magnetron:%3.2f------%3.2f\r\n",TPSensor.fTempMag,((TPSensor.ucTempMag_H<<8)| TPSensor.ucTempMag_L)*0.01f);
    Log_printf(TMPry.ubLogFun,"Environment Temperature:%3.2f------%3.2f\r\n",THSensor.fTempEnt,((THSensor.ucTempEnt_H<<8)| THSensor.ucTempEnt_L)*0.01f);

}



/*
    * @name   vGetStartTime
    * @brief  获取开始时间
    * @param  pulStartMs->为获取到的起始毫秒计数值 ; pulStartNsTicks->为获取到的起始定时器计数值
    * @retval None      
*/
static void vGetStartTime(uint32_t* pulStartMs, uint32_t* pulStartNsTicks)
{
      *pulStartMs = HAL_GetTick();
      *pulStartNsTicks = SysTick->VAL;
}

/*
    * @name   vGetStartTime
    * @brief  获取间隔时间
    * @param  ulStartMs->参数ulStartMs为起始毫秒计数值 ; ulStartNsTicks->为起始定时器计数值
    * @param  pul_IntervalMs->为当前时间相对于ulStartMs的毫秒时间间隔; pul_IntervalNsTicks->为当前时间相对于ulStartNsTicks的定时器计数间隔
    * @retval None      
*/
static void vGetIntervalTime(uint32_t ulStartMs, uint32_t ulStartNsTicks, uint32_t* pul_IntervalMs, uint32_t* pul_IntervalNsTicks)
{
    uint32_t ulCurMs = HAL_GetTick();
    uint32_t ulCurNsTicks = SysTick->VAL;
    uint32_t ulReloadValue = SysTick->LOAD;
    // STM32的定时器为倒数定时器。
    // 如果当前的定时器计数值比起始计数值要小，SysTick未发生相对起始时刻不足1ms的定时器中断，所以ms计数无需额外减1
    if(ulCurNsTicks <= ulStartNsTicks)
    {
        if(ulCurMs >= ulStartMs)
        {
          *pul_IntervalMs = ulCurMs - ulStartMs;
        }
        else
        {
          *pul_IntervalMs = ~(ulStartMs - ulCurMs) + 1;
        }
        *pul_IntervalNsTicks = ulStartNsTicks - ulCurNsTicks;
    }
    // 如果当前的定时器计数值比起始计数值要大，SysTick发生了相对起始时刻不足1ms的定时器中断，所以ms计数需要额外减1
    else
    {
        if(ulCurMs >= ulStartMs)
        {
          *pul_IntervalMs = ulCurMs - ulStartMs - 1;
        }
        else
        {
          *pul_IntervalMs = ~(ulStartMs - ulCurMs);
        }
        *pul_IntervalNsTicks = ulStartNsTicks + (ulReloadValue - ulCurNsTicks) + 1;
    }

}
/********************************************************
  End Of File
********************************************************/
