/* Header */
/**
  ******************************************************************************
  * @file           : flowsensor.c
  * @brief          : flowsensor
  ******************************************************************************
  * @info
  * @Version        :1.0
  * @Author         :George.Xie.
  * @Date           :2023.06
  * @note           :监控冷却液流量传感器
  ******************************************************************************
  */
  /* Header */

  /* Includes ------------------------------------------------------------------*/
#include "myapp.h"

/* Private define-------------------------------------------------------------*/
/* Private variables----------------------------------------------------------*/
static void Init(void);                  //初始化
static void FlowChk(void);               //测量PWM信息
/* Public variables-----------------------------------------------------------*/

FlowSensor_t  FlowSensor =
{
    FALSE,      //ubool_t ubDone;             //获取计数值成功的标志
    0,          //uint8_t ucFlowRateValue;    //流量中间数值
    0.0f,       //float fFlowRate;            //流量真实值
    0,          //uint8_t ucFlowRate;         //流量真实值*10后取整数部分
    9,          //uint8_t ucCoolingHL;        //冷却流量上限，单位除以10L/Min(初始值9，0.9L/Min)
    3,          //uint8_t ucCoolingLL;        //冷却流量下限，单位除以10L/Min(初始值3，0.3L/Min)
    TRUE,       //ubool_t ubErr;              //FALSE-无故障 TRUE-故障
    FALSE,      //ubool_t ubOverTreat;        //流量过大警告 需要处理
    FALSE,      //ubool_t ubLowTreat;         //流量不足故障 需要处理
    FALSE,      //ubool_t ubCoolingHLTreat;   //冷却流量上限设定指令 需要处理
    FALSE,      //ubool_t ubCoolingLLTreat;   //冷却流量下限设定指令 需要处理
    0,          //uint8_t ucNumLow;           //流量不足计数器,用于屏蔽信号干扰
    0,          //uint8_t ucNumOver;          //流量过大计数器,用于屏蔽信号干扰
    0,          //uint8_t ucNum2Low;          //流量不足计数器2，用于屏蔽连续多次报警
    0,          //uint8_t ucNum2Over;         //流量过大计数器2，用于屏蔽连续多次报警
    Init,       //void (*Init)(void);         //初始化
    FlowChk     //void (*FlowChk)(void);      //检测流量状态
};

/* Private function prototypes------------------------------------------------*/
/*
    * @name   Init
    * @brief  初始化
    * @param  None
    * @retval None
*/
static void Init(void)
{
    HAL_TIM_IC_Start(&htim2, TIM_CHANNEL_1);                 //开启通用定时器2通道1的输入捕获
}
/*
    * @name   FlowChk
    * @brief  检测流量是否在范围内
    * @param  None
    * @retval None
*/
static void FlowChk(void)
{
    //1.计数器清零
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    //2.时间延时开始
    FlowSensor.ubDone = FALSE;
    Timer6.usFlowSensor_Timer = 0;
    do
    {
        if(Timer6.usFlowSensor_Timer > TIMER_2s)
        {
            FlowSensor.ucFlowRateValue = __HAL_TIM_GET_COUNTER(&htim2);           //数到的脉冲数
            FlowSensor.fFlowRate = (float)((FlowSensor.ucFlowRateValue) / floFRC);  //转换成为流量数据L/Min
            FlowSensor.ucFlowRate = (uint8_t)(FlowSensor.fFlowRate * 10 + 0.5f);      //当前冷却液流量*10的数值,+0.5实现四舍五入
            FlowSensor.ubDone = TRUE;
            break;
        }
        osDelay(100);//把HAL_Delay(100)改成阻塞式延时osDelay(100)释放CPU
    } while(!FlowSensor.ubDone);
    //对流量进行检测
    if(FlowSensor.ucFlowRate < FlowSensor.ucCoolingLL)                                          //流量不足 floFSLL
    {
        //        Log_printf(TMPry.ubLogFun,"驱动侧水流量不足次数%d\r\n",FlowSensor.ucNumLow);
        FlowSensor.ucNumLow++;
        if(FlowSensor.ucNumLow > floNUM)                                                //持续超过floNUM次
        {
            //水流量不足
            FlowSensor.ubErr = TRUE;
            FlowSensor.ubLowTreat = TRUE;
            FlowSensor.ucNumLow = 0;
            //水流量过大 清零
            FlowSensor.ubOverTreat = FALSE;
            FlowSensor.ucNumOver = 0;
            FlowSensor.ucNum2Over = 0;
        }
    }
    else if(FlowSensor.ucFlowRate > FlowSensor.ucCoolingHL)                                      //流量过大 floFSHL
    {
        //        Log_printf(TMPry.ubLogFun,"水流量过大次数%d\r\n",FlowSensor.ucNumOver);
        FlowSensor.ucNumOver++;
        if(FlowSensor.ucNumOver > floNUM)                                                 //持续超过floNUM次
        {
            //水流量过大
            FlowSensor.ubErr = TRUE;
            FlowSensor.ubOverTreat = TRUE;
            FlowSensor.ucNumOver = 0;
            //水流量不足 清零
            FlowSensor.ubLowTreat = FALSE;
            FlowSensor.ucNumLow = 0;
            FlowSensor.ucNum2Low = 0;
        }
    }
    else                                                                              //流量OK
    {
        FlowSensor.ubErr = FALSE;
        FlowSensor.ubLowTreat = FALSE;
        FlowSensor.ubOverTreat = FALSE;
        FlowSensor.ucNumLow = 0;
        FlowSensor.ucNumOver = 0;
        FlowSensor.ucNum2Low = 0;
        FlowSensor.ucNum2Over = 0;
    }
}
/********************************************************
  End Of File
********************************************************/
