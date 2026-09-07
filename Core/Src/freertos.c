/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
  /* USER CODE END Header */

  /* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "myapp.h"                                                                      //添加头文件
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
//CPU运行时间-在freertos.c中，声明外部变量ulCPU_RunTime（如不需要注释以下一行）
//extern uint32_t ulCPU_RunTime;                    //main.c里面定义了CPU的运行时间变量

//定义事件组用于独立看门够监控每个任务 (HMI PRS这两个任务无法监控，因为时间太长)

#define BIT_EMSTOPTASK01_EVENT      (EventBits_t)(0x0001 << 0) //设置事件掩码位1
#define BIT_TPMTASK02_EVENT         (EventBits_t)(0x0001 << 1) //设置事件掩码位2
#define BIT_CHKTASK03_EVENT         (EventBits_t)(0x0001 << 2) //设置事件掩码位3
#define BIT_HEATTASK04_EVENT        (EventBits_t)(0x0001 << 3) //设置事件掩码位4
#define BIT_STATASK05_EVENT         (EventBits_t)(0x0001 << 4) //设置事件掩码位5
#define BIT_FTHTASK06_EVENT         (EventBits_t)(0x0001 << 5) //设置事件掩码位6
#define BIT_MOVETASK07_EVENT        (EventBits_t)(0x0001 << 6) //设置事件掩码位7
#define BIT_LED0TASK08_EVENT        (EventBits_t)(0x0001 << 7) //设置事件掩码位8
#define BIT_DEVTASK09_EVENT         (EventBits_t)(0x0001 << 8) //设置事件掩码位9
#define BIT_LIGHTTASK10_EVENT       (EventBits_t)(0x0001 << 9) //设置事件掩码位10
#define BIT_TASKALL_EVENT           (BIT_EMSTOPTASK01_EVENT | BIT_TPMTASK02_EVENT | BIT_CHKTASK03_EVENT | BIT_HEATTASK04_EVENT | BIT_STATASK05_EVENT | BIT_FTHTASK06_EVENT | BIT_MOVETASK07_EVENT | BIT_LED0TASK08_EVENT | BIT_DEVTASK09_EVENT | BIT_LIGHTTASK10_EVENT)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
//定义事件组，用于看门狗监控任务去监控其它任务
EventGroupHandle_t MyEvent01Handle = NULL;
/* USER CODE END Variables */
osThreadId LED0Handle;
osThreadId HMIHandle;
osThreadId CPUINFOHandle;
osThreadId TPMHandle;
osThreadId HEATHandle;
osThreadId STAHandle;
osThreadId LIGHTHandle;
osThreadId EMSTOPHandle;
osThreadId FTHHandle;
osThreadId MOVEHandle;
osThreadId DEVHandle;
osThreadId CHKHandle;
osThreadId PRSHandle;
osThreadId MYIWDGHandle;
osTimerId MyTimer_TPMHandle;
osTimerId MyTimer_FTHHandle;
osTimerId MyTimer_STAHandle;
osMutexId MutexSendArrHandle;
osSemaphoreId hmiBinarySemHandle;
osSemaphoreId tpmBinarySemHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void LED0_Task(void const* argument);   //LED心跳
void HMI_TASK(void const* argument);    //串口接收数据处理
void CPUINFO_TASK(void const* argument);//CPU运行时间
void TPM_TASK(void const* argument);    //测量温度和压力
void HEAT_TASK(void const* argument);
void STA_TASK(void const* argument);
void LIGHT_TASK(void const* argument);
void EMSTOP_TASK(void const* argument);
void FTH_TASK(void const* argument);
void MOVE_TASK(void const* argument);
void DEV_TASK(void const* argument);
void CHK_TASK(void const* argument);
void PRS_TASK(void const* argument);
void MYIWDG_TASK(void const* argument);
void vMyTimer_TPM_CallBack(void const* argument);
void vMyTimer_FTH_Callback(void const* argument);
void vMyTimer_STA_Callback(void const* argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory(StaticTask_t** ppxIdleTaskTCBBuffer, StackType_t** ppxIdleTaskStackBuffer, uint32_t* pulIdleTaskStackSize);

/* GetTimerTaskMemory prototype (linked to static allocation support) */
void vApplicationGetTimerTaskMemory(StaticTask_t** ppxTimerTaskTCBBuffer, StackType_t** ppxTimerTaskStackBuffer, uint32_t* pulTimerTaskStackSize);

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory(StaticTask_t** ppxIdleTaskTCBBuffer, StackType_t** ppxIdleTaskStackBuffer, uint32_t* pulIdleTaskStackSize)
{
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
    *ppxIdleTaskStackBuffer = &xIdleStack[0];
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
    /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/* USER CODE BEGIN GET_TIMER_TASK_MEMORY */
static StaticTask_t xTimerTaskTCBBuffer;
static StackType_t xTimerStack[configTIMER_TASK_STACK_DEPTH];

void vApplicationGetTimerTaskMemory(StaticTask_t** ppxTimerTaskTCBBuffer, StackType_t** ppxTimerTaskStackBuffer, uint32_t* pulTimerTaskStackSize)
{
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCBBuffer;
    *ppxTimerTaskStackBuffer = &xTimerStack[0];
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
    /* place for user code */
}
/* USER CODE END GET_TIMER_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
    /* USER CODE BEGIN Init */
    //创建事件组
    MyEvent01Handle = xEventGroupCreate();
    // if(MyEvent01Handle == NULL)
    //     Log_printf(TMPry.ubLogFun, "EventGroup have been created unsuccessfully\r\n\r\n");
    // else
    //     Log_printf(TMPry.ubLogFun, "EventGroup have been created successfully\r\n\r\n");
    /* USER CODE END Init */
    /* USER CODE BEGIN RTOS_MUTEX */
    osMutexDef(MutexSendArr);
    MutexSendArrHandle = osMutexCreate(osMutex(MutexSendArr));
    /* USER CODE END RTOS_MUTEX */
    /* definition and creation of hmiBinarySem */
    osSemaphoreDef(hmiBinarySem);
    hmiBinarySemHandle = osSemaphoreCreate(osSemaphore(hmiBinarySem), 1);
    /* definition and creation of tpmBinarySem */
    osSemaphoreDef(tpmBinarySem);
    tpmBinarySemHandle = osSemaphoreCreate(osSemaphore(tpmBinarySem), 1);
    /* USER CODE BEGIN RTOS_SEMAPHORES */
    /* add semaphores, ... */
      //STM32CubeMX生成的FreeRTOS代码创建的二值信号量时，默认为1，意思是创建成功后立即释放了一次二值信号量，这里赋值0，此处获取一次，避免误同步
    xSemaphoreTake(hmiBinarySemHandle, 0);
    xSemaphoreTake(tpmBinarySemHandle, 0);

    /* USER CODE END RTOS_SEMAPHORES */
    /* Create the timer(s) */
    /* definition and creation of MyTimer_TPM */
    osTimerDef(MyTimer_TPM, vMyTimer_TPM_CallBack);
    MyTimer_TPMHandle = osTimerCreate(osTimer(MyTimer_TPM), osTimerPeriodic, NULL);
    /* definition and creation of MyTimer_FTH */
    osTimerDef(MyTimer_FTH, vMyTimer_FTH_Callback);
    MyTimer_FTHHandle = osTimerCreate(osTimer(MyTimer_FTH), osTimerPeriodic, NULL);
    /* definition and creation of MyTimer_STA */
    osTimerDef(MyTimer_STA, vMyTimer_STA_Callback);
    MyTimer_STAHandle = osTimerCreate(osTimer(MyTimer_STA), osTimerPeriodic, NULL);
    /* USER CODE BEGIN RTOS_TIMERS */
      //1-启动TPM软件定时器，温度和压力测量
    if(MyTimer_TPMHandle != NULL)
    {
        xTimerChangePeriod(MyTimer_TPMHandle, 1000, 0);
        if(xTimerStart(MyTimer_TPMHandle, 0) == pdPASS)
        {
            Log_printf(TMPry.ubLogFun, "Timer of TPM start！\r\n");
        }
    }
    //1-启动FTH软件定时器，水流量和温湿度测量
    if(MyTimer_FTHHandle != NULL)
    {
        xTimerChangePeriod(MyTimer_FTHHandle, 3000, 0);
        if(xTimerStart(MyTimer_FTHHandle, 0) == pdPASS)
        {
            Log_printf(TMPry.ubLogFun, "Timer of FTH start！\r\n");
        }
    }
    //1-启动STA软件定时器，仪器状态刷新
    if(MyTimer_STAHandle != NULL)
    {
        xTimerChangePeriod(MyTimer_STAHandle, 1000, 0);
        if(xTimerStart(MyTimer_STAHandle, 0) == pdPASS)
        {
            Log_printf(TMPry.ubLogFun, "Timer of STA start！\r\n");
        }
    }
    /* USER CODE END RTOS_TIMERS */
    /* USER CODE BEGIN RTOS_QUEUES */

    /* USER CODE END RTOS_QUEUES */
    /* Create the thread(s) */
    /* definition and creation of LED0 */
    osThreadDef(LED0, LED0_Task, osPriorityLow, 0, 128);    //优先级-1  +3
    LED0Handle = osThreadCreate(osThread(LED0), NULL);
    /* definition and creation of HMI */
    osThreadDef(HMI, HMI_TASK, osPriorityHigh, 0, 256);             //优先级2  +3
    HMIHandle = osThreadCreate(osThread(HMI), NULL);
    /* definition and creation of CPUINFO */
    osThreadDef(CPUINFO, CPUINFO_TASK, osPriorityLow, 0, 512);    //优先级-1  +3
    CPUINFOHandle = osThreadCreate(osThread(CPUINFO), NULL);
    /* definition and creation of TPM */
    osThreadDef(TPM, TPM_TASK, osPriorityAboveNormal, 0, 384);//软件定时器控制      //优先级1  +3
    TPMHandle = osThreadCreate(osThread(TPM), NULL);
    /* definition and creation of HEAT */
    osThreadDef(HEAT, HEAT_TASK, osPriorityNormal, 0, 384);         //优先级0  +3
    HEATHandle = osThreadCreate(osThread(HEAT), NULL);
    /* definition and creation of STA */
    osThreadDef(STA, STA_TASK, osPriorityBelowNormal, 0, 256);//软件定时器控制           //优先级0  +3
    STAHandle = osThreadCreate(osThread(STA), NULL);
    /* definition and creation of LIGHT */
    osThreadDef(LIGHT, LIGHT_TASK, osPriorityBelowNormal, 0, 256);          //优先级-2  +3
    LIGHTHandle = osThreadCreate(osThread(LIGHT), NULL);
    /* definition and creation of EMSTOP */
    osThreadDef(EMSTOP, EMSTOP_TASK, osPriorityHigh, 0, 128);       //优先级2  +3
    EMSTOPHandle = osThreadCreate(osThread(EMSTOP), NULL);
    /* definition and creation of FTH */
    osThreadDef(FTH, FTH_TASK, osPriorityBelowNormal, 0, 256);//软件定时器控制           //优先级0  +3
    FTHHandle = osThreadCreate(osThread(FTH), NULL);
    /* definition and creation of MOVE */
    osThreadDef(MOVE, MOVE_TASK, osPriorityNormal, 0, 256);         //优先级0  +3
    MOVEHandle = osThreadCreate(osThread(MOVE), NULL);
    /* definition and creation of DEV */
    osThreadDef(DEV, DEV_TASK, osPriorityAboveNormal, 0, 256);      //优先级-1  +3
    DEVHandle = osThreadCreate(osThread(DEV), NULL);
    /* definition and creation of CHK */
    osThreadDef(CHK, CHK_TASK, osPriorityNormal, 0, 256);      //优先级1  +3
    CHKHandle = osThreadCreate(osThread(CHK), NULL);
    /* definition and creation of PRS */
    osThreadDef(PRS, PRS_TASK, osPriorityAboveNormal, 0, 256);               //优先级-2  +3
    PRSHandle = osThreadCreate(osThread(PRS), NULL);
    /* definition and creation of MYIWDG */
    osThreadDef(MYIWDG, MYIWDG_TASK, osPriorityRealtime, 0, 128);    //优先级3  +3
    MYIWDGHandle = osThreadCreate(osThread(MYIWDG), NULL);
    /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
    /* USER CODE END RTOS_THREADS */
}

/* USER CODE BEGIN Header_LED0_Task */
/* 统一封装HMI发送函数，自动管理互斥量，修复Take失败非法Give的BUG */
static void SendHmiMsg(uint16_t usBit, uint8_t ucCmd, uint16_t usData)
{
    BaseType_t xRet;
    xRet = osMutexWait(MutexSendArrHandle, portMAX_DELAY);
    if(xRet == osOK)
    {
        HMI.SendArr(usBit, ucCmd, usData);
        osMutexRelease(MutexSendArrHandle);
    }
}
/**
  * @brief  Function implementing the LED0 thread.
  * @param  argument: Not used
  * @retval None
  */
  /* USER CODE END Header_LED0_Task */
void LED0_Task(void const* argument)
{
    /* USER CODE BEGIN LED0_Task */
    /* Infinite loop */
    for(;;)
    {
        osDelay(1000);
        //翻转LED
        LED.Flip(LED0);
        //设置事件标志
        xEventGroupSetBits(MyEvent01Handle, BIT_LED0TASK08_EVENT);
    }
    /* USER CODE END LED0_Task */
}

/* USER CODE BEGIN Header_HMI_TASK */
/**
* @brief Function implementing the HMI thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_HMI_TASK */
void HMI_TASK(void const* argument)
{
    /* USER CODE BEGIN HMI_TASK */
    BaseType_t xResult;
    for(;;)
    {
        //获取二值信号量，无限等待
        xResult = xSemaphoreTake(hmiBinarySemHandle, portMAX_DELAY);
        if(xResult == pdTRUE)
        {
            HMI.Handler();
            //反置LED1,可通过指示灯观察
            LED.Flip(LED1);
        }
        osDelay(10);
        //设置事件标志（不能加，因为二值信号量长时间等待）
  //      xEventGroupSetBits(MyEvent01Handle,BIT_HMITASK01_EVENT);
    }
    /* USER CODE END HMI_TASK */
}

/* USER CODE BEGIN Header_CPUINFO_TASK */
/**
* @brief Function implementing the CPUINFO thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_CPUINFO_TASK */
void CPUINFO_TASK(void const* argument)
{
    /* USER CODE BEGIN CPUINFO_TASK */
      //6-CPU运行时间-创建数组（如不需要注释以下一行）
  //    uint8_t CPU_RunInfo[1000];  //保存任务运行时间信息
    /* Infinite loop */
    for(;;)
    {
        //6-CPU运行时间-打印结果（如不需要注释以下代码）
//        vTaskList((char*)&CPU_RunInfo);
//        Log_printf(TMPry.ubLogFun,"---------------------------------\r\n");
//        Log_printf(TMPry.ubLogFun,"TaskName               Status      Priority   RemainingStack       TaskId\r\n");
//        Log_printf(TMPry.ubLogFun,"%s",CPU_RunInfo);
//        Log_printf(TMPry.ubLogFun,"---------------------------------\r\n");
//        
//        vTaskGetRunTimeStats((char*)&CPU_RunInfo);
//        Log_printf(TMPry.ubLogFun,"---------------------------------\r\n");
//        Log_printf(TMPry.ubLogFun,"TaskName                 RunningCounting        UtilizationRate\r\n");
//        Log_printf(TMPry.ubLogFun,"%s",CPU_RunInfo);
//        Log_printf(TMPry.ubLogFun,"---------------------------------\r\n");
//        
//        osDelay(5000);
        osDelay(500);
    }
    /* USER CODE END CPUINFO_TASK */
}

/* USER CODE BEGIN Header_TPM_TASK */
/**
* @brief Function implementing the TPM thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_TPM_TASK */
void TPM_TASK(void const* argument) //测量温度和压力、各个故障检测
{
    /* USER CODE BEGIN TPM_TASK */
     //故障间隔上报计数器
    uint16_t usCntTempOver = 0;         //温度极限超限
    uint16_t usCntTempSensorErr = 0;    //温度传感器异常
    uint16_t usCntPressSensorErr = 0;   //压力传感器异常
    uint16_t usCntMagTempErr = 0;       //磁控管温度异常
    uint16_t usCntMcuTempErr = 0;       //MCU温度异常
    uint16_t usCntEntTempErr = 0;       //环境温度异常
    uint16_t usCntEntHumErr = 0;        //环境湿度异常
    uint16_t usCntEntTempAlarm = 0;     //环境温度警告
    uint16_t usCntEntHumAlarm = 0;      //环境湿度警告
    uint16_t usCntPressZeroErr = 0;     //压力零点异常

    /* Infinite loop */
    for(;;)
    {
        //等待软件定时器1000ms通知，1秒执行一次采集
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        TPSensor.Measure(); //测量温度和压力

        //主动上报机器参数
        if(TMPry.ubPost)
        {
            SendHmiMsg(hmiPOSTPARASBIT1, 0x1F, 0x0000);
        }

        //================【修复原BUG】普通任务禁止使用FromISR API================
        xSemaphoreGive(tpmBinarySemHandle);

        /********************************************1-预测压力计算********************************************/
        if(Magnetron.usTarTemp > TPSensor.usTempStartCalculate && (uint16_t)TPSensor.fTempLiq2 > TPSensor.usTempStartDetect)
        {
            //查理德定理 P1/T1=P2/T2 -> P2=P1*T2/T1(T1,T2均为热力学温度即实测温度+273)
            TPSensor.fPressLimCalculate = TPSensor.fPress2 * (Magnetron.usTarTemp - TMPry.ucTempOfAirDelta + 273)
                / (TPSensor.fTempLiq2 - TMPry.ucTempOfAirDelta + 273);

            //极限压力预警高低字节拆分
            uint16_t usCalPress = (uint16_t)(TPSensor.fPressLimCalculate * 100.0f);
            TPSensor.ucPressLimCal_H = (uint8_t)(usCalPress >> 8);
            TPSensor.ucPressLimCal_L = (uint8_t)(usCalPress & 0x00ff);

            if((uint16_t)TPSensor.fPressLimCalculate > TPSensor.usPressMaxLimitPara)
            {
                SldRelay.WavePowerOff();
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECCALPRESSOVER << 8 | hmiECFAULT0));
                Magnetron.ucMRun = 0;
                Magnetron.ubEnFlag = FALSE;
            }
        }

        /********************************************2-压力极限********************************************/
        if((uint16_t)(TPSensor.fPress2 * 10.0f) > (uint16_t)(TPSensor.usPressMaxLimitPara * 10.0f))
        {
            SldRelay.WavePowerOff();//1.停止微波电源
            CylPreChg.PreChargeOff();//2.关闭预加压阀
            SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRESSOVER << 8 | hmiECFAULT1));

            if(!CylDrain.DisChargeFoe())
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDISCHARGE << 8 | hmiECFAULT1));
            }
        }

        /********************************************3-温度极限********************************************/
        if((uint16_t)TPSensor.fTempLiq2 >= Magnetron.usTempMaxLimitPara)
        {
            SldRelay.WavePowerOff();//1.停止微波电源
            CylPreChg.PreChargeOff();//2.关闭预加压阀
            if(usCntTempOver == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECTEMPOVER << 8 | hmiECFAULT1));
            }
            usCntTempOver++;
            if(usCntTempOver >= 30)
                usCntTempOver = 0;
        }
        else
        {
            usCntTempOver = 0; //故障消失，计数器复位
        }

        /********************************************4-温度传感器异常(超范围)********************************************/
        if(TPSensor.ubTempSensorErr)
        {
            SldRelay.WavePowerOff();//1.停止微波电源
            CylPreChg.PreChargeOff();//2.关闭预加压阀
            if(usCntTempSensorErr == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECTEMPSENSORERR << 8 | hmiECFAULT1));
                TPSensor.ucNumTempSensorErr = 0;
            }
            usCntTempSensorErr++;
            if(usCntTempSensorErr >= 30)
                usCntTempSensorErr = 0;
        }
        else
        {
            usCntTempSensorErr = 0;
        }

        /********************************************5-水流量故障检测********************************************/
        if(FlowSensor.ubLowTreat)        //水流量不足
        {
            // Log_printf(TMPry.ubLogFun, "Cooling Low Counting：%d\r\n", FlowSensor.ucNum2Low);
            if(FlowSensor.ucNum2Low == 0)
            {
                // Log_printf(TMPry.ubLogFun, "Cooling Low Error!\r\n");
                SldRelay.WavePowerOff();//1.停止微波电源
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECCOOLRATELOW << 8 | hmiECFAULT0));
                FlowSensor.ucNumLow = 0;
            }
            FlowSensor.ucNum2Low++;
            if(FlowSensor.ucNum2Low >= 30)
                FlowSensor.ucNum2Low = 0;
            FlowSensor.ubLowTreat = FALSE;
        }
        else if(FlowSensor.ubOverTreat)   //水流量过大
        {
            if(FlowSensor.ucNum2Over == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECCOOLRATEOVER << 8 | hmiECFAULT1));
                FlowSensor.ucNumOver = 0;
            }
            FlowSensor.ucNum2Over++;
            if(FlowSensor.ucNum2Over >= 30)
                FlowSensor.ucNum2Over = 0;
            FlowSensor.ubOverTreat = FALSE;
        }

        /********************************************6-压力传感器异常(超范围)********************************************/
        if(TPSensor.ubPressSensorErr)
        {
            SldRelay.WavePowerOff();
            if(usCntPressSensorErr == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRESSSENSORERR << 8 | hmiECFAULT1));
                TPSensor.ucNumPressSensorErr = 0;
            }
            usCntPressSensorErr++;
            if(usCntPressSensorErr >= 30)
                usCntPressSensorErr = 0;
        }
        else
        {
            usCntPressSensorErr = 0;
        }

        /********************************************7-磁控管温度异常********************************************/
        if(TPSensor.ubTempMagErr)
        {
            SldRelay.WavePowerOff();
            if(usCntMagTempErr == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECMAGTEMPERR << 8 | hmiECFAULT1));
                TPSensor.ucNumTempMagErr = 0;
            }
            usCntMagTempErr++;
            if(usCntMagTempErr >= 60)
                usCntMagTempErr = 0;
        }
        else
        {
            usCntMagTempErr = 0;
        }

        /********************************************9-MCU温度异常********************************************/
        if(TPSensor.ubTempMcuErr)
        {
            SldRelay.WavePowerOff();
            if(usCntMcuTempErr == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECMCUTEMPERR << 8 | hmiECFAULT1));
                TPSensor.ucNumTempMcuErr = 0;
            }
            usCntMcuTempErr++;
            if(usCntMcuTempErr >= 60)
                usCntMcuTempErr = 0;
        }
        else
        {
            usCntMcuTempErr = 0;
        }

        /********************************************10-环境温度异常********************************************/
        if(THSensor.ubTempEntErr)
        {
            SldRelay.WavePowerOff();
            if(usCntEntTempErr == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECTEMPENTERR << 8 | hmiECFAULT1));
                THSensor.ucNumTempEntErr = 0;
            }
            usCntEntTempErr++;
            if(usCntEntTempErr >= 60)
                usCntEntTempErr = 0;
        }
        else
        {
            usCntEntTempErr = 0;
        }

        /********************************************11-环境湿度异常********************************************/
        if(THSensor.ubHumEntErr)
        {
            SldRelay.WavePowerOff();
            if(usCntEntHumErr == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECHUMENTERR << 8 | hmiECFAULT1));
                THSensor.ucNumHumEntErr = 0;
            }
            usCntEntHumErr++;
            if(usCntEntHumErr >= 60)
                usCntEntHumErr = 0;
        }
        else
        {
            usCntEntHumErr = 0;
        }

        /********************************************12-环境温度警告********************************************/
        if(THSensor.ubTempEntAlarm)
        {
            if(usCntEntTempAlarm == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECTEMPENTALARM << 8 | hmiECALARM4));
                THSensor.ucNumTempEntAlarm = 0;
            }
            usCntEntTempAlarm++;
            if(usCntEntTempAlarm >= 300)
                usCntEntTempAlarm = 0;
        }
        else
        {
            usCntEntTempAlarm = 0;
        }

        /********************************************13-环境湿度警告********************************************/
        if(THSensor.ubHumEntAlarm)
        {
            if(usCntEntHumAlarm == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECHUMENTALARM << 8 | hmiECALARM4));
                THSensor.ucNumHumEntAlarm = 0;
            }
            usCntEntHumAlarm++;
            if(usCntEntHumAlarm >= 300)
                usCntEntHumAlarm = 0;
        }
        else
        {
            usCntEntHumAlarm = 0;
        }

        /********************************************14-低压气源异常********************************************/
        if(AirPress.ubNGTreat && AirPress.ubErr)
        {
            SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRESSNG << 8 | hmiECFAULT0));
            AirPress.ubNGTreat = FALSE;
        }

        /********************************************15-风机异常********************************************/
        if(FanExhaust.ubExhaustErrTreat && FanExhaust.ubErr)
        {
            SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECFANERR << 8 | hmiECALARM4));
            FanExhaust.ExhaustOff();
            FanExhaust.ubExhaustErrTreat = FALSE;
        }

        /********************************************16-压力传感器相对零点异常********************************************/
        if(TPSensor.ubPressSensorZeroErr)
        {
            SldRelay.WavePowerOff();
            CylPreChg.PreChargeOff();
            if(usCntPressZeroErr == 0)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRESSSENSORZEROERR << 8 | hmiECFAULT0));
            }
            usCntPressZeroErr++;
            if(usCntPressZeroErr >= 30)
                usCntPressZeroErr = 0;
        }
        else
        {
            usCntPressZeroErr = 0;
        }

        //====================调试日志输出====================
        if(TMPry.ubLogFun)
        {
            Log_printf(TMPry.ubLogFun, "---------------------%d-------------------------%d\r\n", TMPry.ucAliveCnt, TMPry.ubAliveHeat);
            Log_printf(TMPry.ubLogFun, "Temperature : %3.2f | %3.2f | (%1.3f)\r\n", TPSensor.fTempLiq, TPSensor.fTempLiq2, TPSensor.fTempVolLiq);
            Log_printf(TMPry.ubLogFun, "Pressure : %2.2f | %2.2f(%1.3f) | %2.2f | %1.2f\r\n",
                TPSensor.fPress, TPSensor.fPress2, TPSensor.fPressVol, TPSensor.fPress3, TPSensor.fPress2SensorZero);
            Log_printf(TMPry.ubLogFun, "Cooling : %d(%1.2f)\r\n", FlowSensor.ucFlowRate, (float)(FlowSensor.ucFlowRateValue / floFRC));
            Log_printf(TMPry.ubLogFun, "T-Mag : %3.2f | (%1.3f)\r\n", TPSensor.fTempMag, TPSensor.fTempVolMag);
            Log_printf(TMPry.ubLogFun, "T-Ent : %3.2f \r\n", THSensor.fTempEnt);
            Log_printf(TMPry.ubLogFun, "H-Ent : %3d \r\n", THSensor.ucHumEnt);
            Log_printf(TMPry.ubLogFun, "Discharge process : Done---%d | CylDrain.ubErrPrs---%d | CylDrain.ubAlarmPrs---%d | CylDrain.ubEnAlarmPrs---%d\r\n",
                CylDrain.ubDone, CylDrain.ubErrPrs, CylDrain.ubAlarmPrs, CylDrain.ubEnAlarmPrs);
            Log_printf(TMPry.ubLogFun, "EnergyPlatform : !EmStop.ubErr---%d | !AirPress.ubErr---%d | AirPress.ubValve---%d | !FlowSensor.ubErr---%d \r\n",
                !EmStop.ubErr, !AirPress.ubErr, AirPress.ubValve, !FlowSensor.ubErr);
            Log_printf(TMPry.ubLogFun, "EnergyPlatform : !TPSensor.ubTempSensorErr---%d | !TPSensor.ubPressSensorErr---%d | !TPSensor.ubTempMagErr---%d | !TPSensor.ubTempMcuErr---%d \r\n",
                !TPSensor.ubTempSensorErr, !TPSensor.ubPressSensorErr, !TPSensor.ubTempMagErr, !TPSensor.ubTempMcuErr);
            Log_printf(TMPry.ubLogFun, "EnergyPlatform : !THSensor.ubTempEntErr---%d | !THSensor.ubHumEntErr---%d | !TPSensor.ubPressSensorZeroErr---%d\r\n",
                !THSensor.ubTempEntErr, !THSensor.ubHumEntErr, !TPSensor.ubPressSensorZeroErr);
            Log_printf(TMPry.ubLogFun, "ClosePosition : CylRotate_NoErr_InOk---%d | CylLift_NoErr_InOk---%d | CylClamp_NoErr_OutOk---%d | CylLock_NoErr_InOk---%d\r\n",
                (CylRotate.ucErr == 0 && CylRotate.ubInOk), (CylLift.ucErr == 0 && CylLift.ubInOk),
                (CylClamp.ucErr == 0 && CylClamp.ubOutOk), (CylLock.ucErr == 0 && CylLock.ubInOk));
            Log_printf(TMPry.ubLogFun, "ClosePosition : CylDrain_NoErr_CloseOk---%d | CylDoor_NoErr---%d\r\n",
                (CylDrain.ucErr == 0 && CylDrain.ubCloseOk), CylDoor.ucErr == 0);
            Log_printf(TMPry.ubLogFun, "PreCharge : Done---%d\r\n", CylPreChg.ubDone);
            Log_printf(TMPry.ubLogFun, "OriginPosition : CylRotate_NoErr_OutOk---%d | CylLift_NoErr_OutOk---%d | CylClamp_NoErr_InOk---%d | CylLock_NoErr_OutOk---%d\r\n",
                (CylRotate.ucErr == 0 && CylRotate.ubOutOk), (CylLift.ucErr == 0 && CylLift.ubOutOk),
                (CylClamp.ucErr == 0 && CylClamp.ubInOk), (CylLock.ucErr == 0 && CylLock.ubOutOk));
            Log_printf(TMPry.ubLogFun, "OriginPosition : CylDrain_NoErr---%d | CylDoor_NoErr_OutOk---%d\r\n",
                (CylDrain.ucErr == 0), (CylDoor.ucErr == 0 && CylDoor.ubOutOk));
            Log_printf(TMPry.ubLogFun, "ChgPosition : %d | CylRotate_NoErr_InOk---%d | CylLift_NoErr_InOk---%d | CylClamp_NoErr_OutOk---%d | CylLock_NoErr_InOk---%d\r\n",
                CylPreChg.ubEnChg, (CylRotate.ucErr == 0 && CylRotate.ubInOk), (CylLift.ucErr == 0 && CylLift.ubInOk),
                (CylClamp.ucErr == 0 && CylClamp.ubOutOk), (CylLock.ucErr == 0 && CylLock.ubInOk));
            Log_printf(TMPry.ubLogFun, "ChgPosition : %d | CylDrain_NoErr---%d | CylDoor_NoErr---%d\r\n",
                CylPreChg.ubEnChg, (CylDrain.ucErr == 0), (CylDoor.ucErr == 0));
            Log_printf(TMPry.ubLogFun, "InfraredSensor : !ISensor.ubErr---%d\r\n", !ISensor.ubErr);
            Log_printf(TMPry.ubLogFun, "PreCharge Valve : CylPreChg.ubOpenOk---%d | CylPreChg.ubCloseOk---%d\r\n", CylPreChg.ubOpenOk, CylPreChg.ubCloseOk);
        }
        osDelay(10);
        xEventGroupSetBits(MyEvent01Handle, BIT_TPMTASK02_EVENT);
    }
    /* USER CODE END TPM_TASK */
}

/* USER CODE BEGIN Header_HEAT_TASK */
/**
* @brief Function implementing the HEAT thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_HEAT_TASK */
void HEAT_TASK(void const* argument)
{
    /* USER CODE BEGIN HEAT_TASK */
    uint16_t usCntDoorAlarm = 0;    //加热过程舱门打开警告上报计数器
    BaseType_t xResult;

    /* Infinite loop */
    for(;;)
    {
        //等待温压采集完成信号量
        xResult = xSemaphoreTake(tpmBinarySemHandle, portMAX_DELAY);

        //同步最新温压数据
        CylPreChg.fCurPress = TPSensor.fPress2;//赋值当前压力
        Magnetron.fCurTemp = TPSensor.fTempLiq2;//赋值当前温度
        Magnetron.fCurPress = TPSensor.fPress2;//赋值当前压力

        if(xResult != pdTRUE || EmStop.ubErr)
        {
            osDelay(10);
            xEventGroupSetBits(MyEvent01Handle, BIT_HEATTASK04_EVENT);
            continue;
        }

        //===============根据加热模式分流处理===============
        switch(Magnetron.ucMRun)
        {
        case 1: //持续加热模式
        {
            //【单次执行】收到开始加热指令
            if(Magnetron.ubHeatOnTreat)
            {
                if(TMPry.EnHeating())   //如果具备加热条件
                {
                    SldRelay.WavePowerOn();//启动微波电源
                    //如果持续加热标志为FALSE（意思是首次发送加热指令，这里需要排除爬坡模式多段升温重复发送加热指令）
                    if(!Magnetron.ubEnFlag)
                    {
                        Timer6.ulPrs_Heat_Timer = 0;
                        // Log_printf(TMPry.ubLogFun, "Timer of heating time is reseted:%d\r\n", Timer6.ulPrs_Heat_Timer);
                    }
                    Magnetron.ubEnFlag = TRUE;//给持续加热标志置1
                    SendHmiMsg(hmiHEATONBIT1, 0x0B, 0x0000);
                    Magnetron.ubHeatOnTreat = FALSE;
                }
                else
                {
                    SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECHEATON << 8 | hmiECFAULT2));
                    Magnetron.ucMRun = 0;
                    Magnetron.ubEnFlag = FALSE;
                    Magnetron.ubHeatOnTreat = FALSE;
                    break;
                }
            }

            //持续加热主逻辑
            if(TMPry.EnHeating() && Magnetron.ubEnFlag && TMPry.ubAliveHeat)//持续加热条件：满足加热条件且可以持续加热,且上位机状态加热标志ok
            {
                if(TMPry.ucAliveCnt > 0)
                {
                    TMPry.ucAliveCnt--;
                }
                else
                {
                    TMPry.ubAliveHeat = FALSE;
                }
                Magnetron.HeatOn(); //开始PID调节
                // Log_printf(TMPry.ubLogFun, "Timer of heating:%d s ---Setting:%d s ---Times:%d\r\n", (uint16_t)(Timer6.ulPrs_Heat_Timer / TIMER_1s), Magnetron.usHeatTimeLimitPara * 60, Magnetron.usHTime);
            }
            else
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECHEATON << 8 | hmiECFAULT2));
                Magnetron.ucMRun = 0;
                Magnetron.ubEnFlag = FALSE;
                break;
            }

            //================故障检测组================
            //温升速率异常
            if(Magnetron.ubTempUpErr && Magnetron.ubHeatTempChkFun)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECHEATRATE << 8 | hmiECFAULT1));
                Magnetron.ucMRun = 0;//修改磁控管加热模式为：停止加热，不运行第二次
                Magnetron.ubEnFlag = FALSE;//持续加热标志0
                Magnetron.ubTempUpErr = FALSE;
                break;
            }

            //压力上升速率异常
            if(Magnetron.ubPressUpErr && Magnetron.ubPressChkFun)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRESSRATE << 8 | hmiECFAULT1));
                Magnetron.ucMRun = 0;//修改磁控管加热模式为：停止加热，不运行第二次
                Magnetron.ubEnFlag = FALSE; //持续加热标志0
                Magnetron.ubPressUpErr = FALSE;
                break;
            }

            //闭合位置异常
            if(!TMPry.ClosePosChk())
            {
                SldRelay.WavePowerOff();
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECCLOSEPOSCHKERR << 8 | hmiECFAULT1));
                Magnetron.ucMRun = 0;
                Magnetron.ubEnFlag = FALSE;
                break;
            }

            //舱门打开警告（间隔上报）
            if(!CylDoor.ubInOk)
            {
                if(usCntDoorAlarm == 0)
                {
                    SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDOOROPENED << 8 | hmiECALARM4));
                }
                usCntDoorAlarm++;
                if(usCntDoorAlarm >= 1800)//每隔1800次(大约半小时)，如果该情况继续存在，报相关故障
                    usCntDoorAlarm = 0;
            }
            else
            {
                usCntDoorAlarm = 0; //舱门恢复，计数器清零
            }

            //总加热时间超时
            if(Timer6.ulPrs_Heat_Timer >= Magnetron.usHeatTimeLimitPara * TIMER_1min)
            {
                SldRelay.WavePowerOff();
                // Log_printf(TMPry.ubLogFun, "Heatting time over---setting:%d---value:%d\r\n",
                // Magnetron.usHeatTimeLimitPara, (uint16_t)(Timer6.ulPrs_Heat_Timer / TIMER_1min));
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECHEATTIMEOVER << 8 | hmiECFAULT1));
                Magnetron.ucMRun = 0;
                Magnetron.ubEnFlag = FALSE;
                break;
            }
            break;
        }

        case 2: //暂停加热模式
            SldRelay.WavePowerOff();
            Magnetron.HeatPause();
            break;

        case 0: //停止加热模式
        default:
            SldRelay.WavePowerOff();
            Magnetron.HeatOff();
            //冷却速率异常检测
            if(Magnetron.ubTempDownErr && Magnetron.ubCoolTempChkFun)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECCOOLRATE << 8 | hmiECFAULT1));
                Magnetron.ubTempDownErr = FALSE;
                Magnetron.ubEnFlag = FALSE;
            }
            break;
        }

        osDelay(10);
        xEventGroupSetBits(MyEvent01Handle, BIT_HEATTASK04_EVENT);
    }
    /* USER CODE END HEAT_TASK */
}

/* USER CODE BEGIN Header_STA_TASK */
/**
* @brief Function implementing the STA thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_STA_TASK */
void STA_TASK(void const* argument)
{
    /* USER CODE BEGIN STA_TASK */
    for(;;)
    {
        //3-获取任务通知(间隔1000ms软件定时器MyTimer_STA会发送一次任务通知
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);//第一各参数设置为pdTRUE时，其作用与二值信号量是一样的
        TMPry.Update();                     //刷新
        osDelay(10);
        //设置事件标志
        xEventGroupSetBits(MyEvent01Handle, BIT_STATASK05_EVENT);
    }
    /* USER CODE END STA_TASK */
}

/* USER CODE BEGIN Header_LIGHT_TASK */
/**
* @brief Function implementing the LIGHT thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_LIGHT_TASK */
void LIGHT_TASK(void const* argument)
{
    /* USER CODE BEGIN LIGHT_TASK */
    /* Infinite loop */
    for(;;)
    {
        switch(LightLed.ucColor)
        {
        case 0:
            LightLed.RGB(255, 0, 0); //红色故障
            if(LightLed.ubRedTreat)
            {
                SendHmiMsg(hmiLEDREDBIT1, 0x0B, 0x0000);
                LightLed.ubRedTreat = FALSE;
            }
            break;
        case 1:
            LightLed.RGB(0, 128, 0);//绿色运行
            if(LightLed.ubGreenTreat)
            {
                SendHmiMsg(hmiLEDGREENBIT1, 0x0B, 0x0000);
                LightLed.ubGreenTreat = FALSE;
            }
            break;
        default:
            LightLed.RGB(0, 0, 255);//蓝色待机
            if(LightLed.ubBlueTreat)
            {
                SendHmiMsg(hmiLEDBLUEBIT1, 0x0B, 0x0000);
                LightLed.ubBlueTreat = FALSE;
            }
            break;
        }

        osDelay(3000);
        xEventGroupSetBits(MyEvent01Handle, BIT_LIGHTTASK10_EVENT);
    }
    /* USER CODE END LIGHT_TASK */
}
/* USER CODE BEGIN Header_EMSTOP_TASK */
/**
* @brief Function implementing the EMSTOP thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_EMSTOP_TASK */
void EMSTOP_TASK(void const* argument)
{
    /* USER CODE BEGIN EMSTOP_TASK */
        /* Infinite loop */
    for(;;)
    {
        if(EmStop.ubErr) //急停按钮按下
        {
            //关闭微波电源、低压气源
            SldRelay.WavePowerOff();
            AirPress.AirPressOff();

            if(EmStop.ubDownTreat)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECEMBTNDOWN << 8 | hmiECFAULT0));
                EmStop.ubDownTreat = FALSE;
            }
        }
        else //急停复位
        {
            if(EmStop.ubUpTreat)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECEMBTNUP << 8 | hmiECALARM4));
                EmStop.ubUpTreat = FALSE;
            }
        }

        osDelay(500);
        xEventGroupSetBits(MyEvent01Handle, BIT_EMSTOPTASK01_EVENT);
    }
    /* USER CODE END EMSTOP_TASK */
}

/* USER CODE BEGIN Header_FTH_TASK */
/**
* @brief Function implementing the FTH thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_FTH_TASK */
void FTH_TASK(void const* argument)//3S
{
    /* USER CODE BEGIN FTH_TASK */

    /* Infinite loop */
    for(;;)
    {
        //3-获取任务通知(间隔3000ms软件定时器MyTimer_FTH会发送一次任务通知即间隔3000ms测量一次冷却水流量及温湿度)
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);//第一各参数设置为pdTRUE时，其作用与二值信号量是一样的
        //3.水流量检测 
        FlowSensor.FlowChk();
        //4.环境温湿度检测
        THSensor.Measure_PeriodMode();
        osDelay(10);
        //设置事件标志
        xEventGroupSetBits(MyEvent01Handle, BIT_FTHTASK06_EVENT);
    }
    /* USER CODE END FTH_TASK */
}

/* USER CODE BEGIN Header_MOVE_TASK */
/**
* @brief Function implementing the MOVE thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_MOVE_TASK */
void MOVE_TASK(void const* argument)
{
    /* USER CODE BEGIN MOVE_TASK */
    uint16_t ucK;
    /* Infinite loop */
    for(;;)
    {
        //==================== 0x20 转开罐盖 ====================
        if(CylRotate.ubDivTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylRotate.Diversion())
            {
                if(CylRotate.ucErr == 0)
                    ucFlag = 1;
                else if(CylRotate.ucErr == 2)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiDIVERSIONBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDIVERSION << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDIVERSION << 8 | hmiECFAULT2)); break;
            }
            CylRotate.ubDivTreat = FALSE;
        }

        //==================== 0x21 归中罐盖 ====================
        if(CylRotate.ubRegTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylRotate.Regress())
            {
                if(CylRotate.ucErr == 0)
                    ucFlag = 1;
                else if(CylRotate.ucErr == 1)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiREGRESSBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECREGRESS << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECREGRESS << 8 | hmiECFAULT2)); break;
            }
            CylRotate.ubRegTreat = FALSE;
        }

        //==================== 0x22 提升罐盖 ====================
        if(CylLift.ubUpTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylLift.Up())
            {
                if(CylLift.ucErr == 0)
                    ucFlag = 1;
                else if(CylLift.ucErr == 2)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiLIFTUPBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECLIFTUP << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECLIFTUP << 8 | hmiECFAULT2)); break;
            }
            CylLift.ubUpTreat = FALSE;
        }

        //==================== 0x23 下降罐盖 ====================
        if(CylLift.ubDownTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylLift.Down())
            {
                if(CylLift.ucErr == 0)
                    ucFlag = 1;
                else if(CylLift.ucErr == 1)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiPUTDOWNBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPUTDOWN << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPUTDOWN << 8 | hmiECFAULT2)); break;
            }
            CylLift.ubDownTreat = FALSE;
        }

        //==================== 0x24 松开罐盖 ====================
        if(CylClamp.ubReleaseTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylClamp.Release())
            {
                if(CylClamp.ucErr == 0)
                    ucFlag = 1;
                else if(CylClamp.ucErr == 1)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiRELEASEBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECRELEASE << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECRELEASE << 8 | hmiECFAULT2)); break;
            }
            CylClamp.ubReleaseTreat = FALSE;
        }

        //==================== 0x25 夹紧罐盖 ====================
        if(CylClamp.ubClampTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylClamp.Clamp())
            {
                if(CylClamp.ucErr == 0)
                    ucFlag = 1;
                else if(CylClamp.ucErr == 2)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiCLAMPBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECCLAMP << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECCLAMP << 8 | hmiECFAULT2)); break;
            }
            CylClamp.ubClampTreat = FALSE;
        }

        //==================== 0x26 上锁 ====================
        if(CylLock.ubLockTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylLock.Lock())
            {
                if(CylLock.ucErr == 0)
                    ucFlag = 1;
                else if(CylLock.ucErr == 1)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiLOCKBIT1, 0x0B, 0x0000); break;//指令成功被执行
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECLOCK << 8 | hmiECFAULT1)); break;//上锁故障
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECLOCK << 8 | hmiECFAULT2)); break;//不具备解锁条件
            }
            CylLock.ubLockTreat = FALSE;
        }

        //==================== 0x27 解锁 ====================
        if(CylLock.ubUnlockTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylLock.Unlock())
            {
                if(CylLock.ucErr == 0)
                    ucFlag = 1;
                else if(CylLock.ucErr == 2)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiUNLOCKBIT1, 0x0B, 0x0000); break;//指令成功被执行
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECUNLOCK << 8 | hmiECFAULT1)); break;//解锁故障
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECUNLOCK << 8 | hmiECFAULT2)); break;//不具备解锁条件
            }
            CylLock.ubUnlockTreat = FALSE;
        }

        //==================== 0x28 开门 ====================
        if(CylDoor.ubOpenTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylDoor.Open())
            {
                if(CylDoor.ucErr == 0)
                    ucFlag = 1;
                else if(CylDoor.ucErr == 2)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiOPENBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDOOROPEN << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDOOROPEN << 8 | hmiECFAULT2)); break;
            }
            CylDoor.ubOpenTreat = FALSE;
        }

        //==================== 0x29 关门 ====================
        if(CylDoor.ubCloseTreat)
        {
            TMPry.Update();
            if(ISensor.ubErr)
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECINFRAREDDET << 8 | hmiECFAULT0));
            }

            uint8_t ucFlag = 0;
            if(CylDoor.Close())
            {
                if(CylDoor.ucErr == 0)
                    ucFlag = 1;
                else if(CylDoor.ucErr == 1)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiCLOSEBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDOORCLOSE << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDOORCLOSE << 8 | hmiECFAULT2)); break;
            }
            CylDoor.ubCloseTreat = FALSE;
        }

        //==================== 0x2A 打开取罐 ====================
        if(TnkBlow.ubBlowOnTreat)
        {
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(TnkBlow.BlowOn())
                ucFlag = 1;
            else
                ucFlag = 2;
            if(ucFlag == 1)
                SendHmiMsg(hmiBLOWONBIT1, 0x0B, 0x0000);
            else
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECBLOW << 8 | hmiECFAULT2));
            TnkBlow.ubBlowOnTreat = FALSE;
        }

        //==================== 0x2B 关闭取罐 ====================
        if(TnkBlow.ubBlowOffTreat)
        {
            TnkBlow.BlowOff();
            SendHmiMsg(hmiBLOWOFFBIT1, 0x0B, 0x0000);
            TnkBlow.ubBlowOffTreat = FALSE;
        }

        //==================== 0x2C 打开泄压阀 ====================
        if(CylDrain.ubDisChargeOnTreat)
        {
            // Log_printf(TMPry.ubLogFun, "a-In Openning DisCharge section.\r\n");
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylDrain.DisChargeOn())
            {
                if(CylDrain.ucErr == 0)
                {
                    // Log_printf(TMPry.ubLogFun, "b-Open DisCharge Successfully!\r\n");
                    ucFlag = 1;
                }
                else if(CylDrain.ucErr == 1)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiDISCHARGEONBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDISCHARGE << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDISCHARGE << 8 | hmiECFAULT2)); break;
            }
            CylDrain.ubDisChargeOnTreat = FALSE;
        }

        //==================== 0x2D 关闭泄压阀 ====================
        if(CylDrain.ubDisChargeOffTreat)
        {
            // Log_printf(TMPry.ubLogFun, "04-In Closing DisCharge section.\r\n");
            uint8_t ucFlag = 0;
            TMPry.Update();
            if(CylDrain.DisChargeOff())
            {
                if(CylDrain.ucErr == 0)
                {
                    // Log_printf(TMPry.ubLogFun, "05-Close DisCharge Successfully!\r\n");
                    ucFlag = 1;
                }
                else if(CylDrain.ucErr == 2)
                    ucFlag = 2;
            }
            else
            {
                ucFlag = 3;
            }
            switch(ucFlag)
            {
            case 1: SendHmiMsg(hmiDISCHARGEOFFBIT1, 0x0B, 0x0000); break;
            case 2: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRESERVE << 8 | hmiECFAULT1)); break;
            case 3: SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRESERVE << 8 | hmiECFAULT2)); break;
            }
            CylDrain.ubDisChargeOffTreat = FALSE;
        }

        //==================== 参数设置类指令（统一简化） ====================
        if(CylPreChg.ubPreChargePrsTimeOutTreat)//0x53 预加压超时时间设定
        {
            Log_printf(TMPry.ubLogFun, "PreCharge Timeout setting be changed:%d\r\n", CylPreChg.usTimeOut);
            AT24.Write_Multi_Bytes(pubPRECHARGETIMEOUT_ADDR, (uint32_t)CylPreChg.usTimeOut, 4);
            SendHmiMsg(hmiPRECHARGEPRSTIMEOUTBIT1, 0x0B, 0x0000);
            CylPreChg.ubPreChargePrsTimeOutTreat = FALSE;
        }

        if(CylPreChg.ubPreChargePrsTimeClearTreat)//0x54 预加压流程清洗时间参数设定
        {
            Log_printf(TMPry.ubLogFun, "PreCharge Process for Clean of Times setting be changed:%d\r\n", CylPreChg.ucTimeClear);
            AT24.Write_Multi_Bytes(pubPRECHARGEPRSTIMECLEAR_ADDR, (uint32_t)CylPreChg.ucTimeClear, 4);
            SendHmiMsg(hmiPRECHARGEPRSTIMECLEARBIT1, 0x0B, 0x0000);
            CylPreChg.ubPreChargePrsTimeClearTreat = FALSE;
        }

        if(FlowSensor.ubCoolingHLTreat)//0x55 冷却流量上限设定
        {
            Log_printf(TMPry.ubLogFun, "Cooling High Lever Limit be changed:%d\r\n", FlowSensor.ucCoolingHL);
            AT24.Write_Multi_Bytes(pubCOOLINGHL_ADDR, (uint32_t)FlowSensor.ucCoolingHL, 4);
            SendHmiMsg(hmiCOOLINGHLBIT1, 0x0B, 0x0000);
            FlowSensor.ubCoolingHLTreat = FALSE;
        }

        if(FlowSensor.ubCoolingLLTreat)//0x56 冷却流量下限设定
        {
            Log_printf(TMPry.ubLogFun, "Cooling Low Lever Limit be changed:%d\r\n", FlowSensor.ucCoolingLL);
            AT24.Write_Multi_Bytes(pubCOOLINGLL_ADDR, (uint32_t)FlowSensor.ucCoolingLL, 4);
            SendHmiMsg(hmiCOOLINGLLBIT1, 0x0B, 0x0000);
            FlowSensor.ubCoolingLLTreat = FALSE;
        }

        if(CylDrain.ubDisChargePrsTimeOutTreat)//0x57 泄压流程超时时间设定
        {
            Log_printf(TMPry.ubLogFun, "DisCharge Timeout setting be changed:%d\r\n", CylDrain.usTimeOut);
            AT24.Write_Multi_Bytes(pubDISCHARGETIMEOUT_ADDR, (uint32_t)CylDrain.usTimeOut, 4);
            SendHmiMsg(hmiDISCHARGEPRSTIMEOUTBIT1, 0x0B, 0x0000);
            CylDrain.ubDisChargePrsTimeOutTreat = FALSE;
        }

        if(CylDrain.ubDisChargePrsDelayTreat)// 0x58 泄压流程延时时间设定
        {
            Log_printf(TMPry.ubLogFun, "DisCharge Process delay setting be changed:%d\r\n", CylDrain.usTimeDelay);
            AT24.Write_Multi_Bytes(pubDISCHARGEPRSDELAY_ADDR, (uint32_t)CylDrain.usTimeDelay, 4);
            SendHmiMsg(hmiDISCHARGEPRSDELAYBIT1, 0x0B, 0x0000);
            CylDrain.ubDisChargePrsDelayTreat = FALSE;
        }

        if(TMPry.ubCrossChkOnTreat)//0x70 打开位置互锁指令
        {
            TMPry.ubCrossChkFun = TRUE;
            SendHmiMsg(hmiCROSSCHKONBIT1, 0x0B, 0x0000);
            TMPry.ubCrossChkOnTreat = FALSE;
        }

        if(TMPry.ubCrossChkOffTreat)//0x71 关闭位置互锁指令
        {
            TMPry.ubCrossChkFun = FALSE;
            SendHmiMsg(hmiCROSSCHKOFFBIT1, 0x0B, 0x0000);
            TMPry.ubCrossChkOffTreat = FALSE;
        }

        if(TMPry.ubDateSetTreat)//0x75 仪器日期时间设定
        {
            SendHmiMsg(hmiDATESETBIT1, 0x0B, 0x0000);
            TMPry.ubDateSetTreat = FALSE;
        }

        if(TMPry.ubPrintEEPRomTreat)//0x76 打印黑匣子日志
        {
            if(TMPry.ubLogFun)
            {
                Log_printf(TMPry.ubLogFun, "/*****************TankMax property parameter***********************/\r\n");
                Log_printf(TMPry.ubLogFun, "SN：\r\n");
                Log_printf(TMPry.ubLogFun, "Pressure origin:0x%08x\r\n", AT24.Read_Multi_Bytes(pubPRESSZERO_ADDR, 4));
                Log_printf(TMPry.ubLogFun, "PreCharge Timeout setting:0x%08x\r\n", AT24.Read_Multi_Bytes(pubPRECHARGETIMEOUT_ADDR, 4));
                Log_printf(TMPry.ubLogFun, "DisCharge Timeout setting:0x%08x\r\n", AT24.Read_Multi_Bytes(pubDISCHARGETIMEOUT_ADDR, 4));
                Log_printf(TMPry.ubLogFun, "Temperature Max Limit:0x%08x\r\n", AT24.Read_Multi_Bytes(pubTEMPMAXLIMIT_ADDR, 4));
                Log_printf(TMPry.ubLogFun, "Pressure Max Limit:0x%08x\r\n", AT24.Read_Multi_Bytes(pubPRESSMAXLIMIT_ADDR, 4));
                Log_printf(TMPry.ubLogFun, "Default Temperature of reset:0x%08x\r\n", AT24.Read_Multi_Bytes(pubDEFAULTTEMPOFRESET_ADDR, 4));
                Log_printf(TMPry.ubLogFun, "Temperature origin:0x%08x\r\n", AT24.Read_Multi_Bytes(pubTEMPZERO_ADDR, 4));
                Log_printf(TMPry.ubLogFun, "/*****************TankMax Black Box***********************/\r\n");
            }
            TMPry.ulTotalNumOfFaultPara = AT24.Read_Multi_Bytes(pubTOTALNUMOFFAULT_ADDR, 4);
            if(TMPry.ubLogFun)
            {
                Log_printf(TMPry.ubLogFun, "BlackBox record:%d\r\n", TMPry.ulTotalNumOfFaultPara);
                for(ucK = 0;ucK < TMPry.ulTotalNumOfFaultPara;ucK++)
                    Log_printf(TMPry.ubLogFun, "The %d record is %#010x-%04x\r\n", ucK + 1, AT24.Read_Multi_Bytes(pubFIRSTFAULT_ADDR + ucK * 6, 4) & 0xFFFFFFFF, AT24.Read_Multi_Bytes(pubFIRSTFAULT_ADDR + 4 + ucK * 6, 2) & 0xFFFF);
            }
            SendHmiMsg(hmiPRTEEPROMBIT1, 0x0B, 0x0000);
            TMPry.ubPrintEEPRomTreat = FALSE;
        }

        if(Magnetron.ubMagWorkCurTimeTreat)// 0x77 磁控管本次工作时间
        {
            Magnetron.ulMagWorkTotalTime = (uint32_t)AT24.Read_Multi_Bytes(pubTOTALTIMEOFMAG_ADDR, 4);
            Magnetron.ulMagWorkTotalTime = Magnetron.ulMagWorkTotalTime + Magnetron.ulMagWorkCurTime;
            AT24.Write_Multi_Bytes(pubTOTALTIMEOFMAG_ADDR, Magnetron.ulMagWorkTotalTime, 4);
            SendHmiMsg(hmiMAGWORKTIMEBIT1, 0x0B, 0x0000);
            Magnetron.ubMagWorkCurTimeTreat = FALSE;
        }

        if(Magnetron.ubMagWorkTotalTimeTreat)// 0x78 磁控管总工作时间
        {
            Magnetron.ulMagWorkTotalTime = (uint32_t)AT24.Read_Multi_Bytes(pubTOTALTIMEOFMAG_ADDR, 4);
            Magnetron.ucMagWorkTotalTime_HH = (uint8_t)((Magnetron.ulMagWorkTotalTime & 0xFF000000) >> 24);
            Magnetron.ucMagWorkTotalTime_H = (uint8_t)((Magnetron.ulMagWorkTotalTime & 0x00FF0000) >> 16);
            Magnetron.ucMagWorkTotalTime_L = (uint8_t)((Magnetron.ulMagWorkTotalTime & 0x0000FF00) >> 8);
            Magnetron.ucMagWorkTotalTime_LL = (uint8_t)(Magnetron.ulMagWorkTotalTime & 0x000000FF);
            SendHmiMsg(hmiMAGWORKTOTALTIMEBIT1, 0x0E, 0x0000);
            Magnetron.ubMagWorkTotalTimeTreat = FALSE;
        }

        if(Magnetron.ubTempMaxLimitTreat)// 0x79 最高温度限制
        {
            Log_printf(TMPry.ubLogFun, "Temperature Max Limit be changed:%d\r\n", Magnetron.usTempMaxLimitPara);
            if(Magnetron.usTempMaxLimitPara != 0)
            {
                AT24.Write_Multi_Bytes(pubTEMPMAXLIMIT_ADDR, (uint32_t)Magnetron.usTempMaxLimitPara, 4);
                TPSensor.ubPSSuper = FALSE;
            }
            else
            {
                TPSensor.ubPSSuper = TRUE;
            }
            SendHmiMsg(hmiTEMPMAXLIMITBIT1, 0x0B, 0x0000);
            Magnetron.ubTempMaxLimitTreat = FALSE;
        }

        if(TMPry.ubDefTempOfResetTreat)// 0x7A 默认复位开罐温度
        {
            Log_printf(TMPry.ubLogFun, "Default Temperature Of Reset be changed:%d\r\n", (uint8_t)TMPry.fDefTempOfResetPara);
            AT24.Write_Multi_Bytes(pubDEFAULTTEMPOFRESET_ADDR, (uint32_t)TMPry.fDefTempOfResetPara, 4);
            SendHmiMsg(hmiDEFTEMPOFRESETBIT1, 0x0B, 0x0000);
            TMPry.ubDefTempOfResetTreat = FALSE;
        }

        if(Magnetron.ubHeatTimeLimitTreat)// 0x7B 单次加热时间限制设定
        {
            Log_printf(TMPry.ubLogFun, "Single Heatingtime Limit be changed:%d\r\n", Magnetron.usHeatTimeLimitPara);
            AT24.Write_Multi_Bytes(pubHEATTIMELIMIT_ADDR, (uint32_t)Magnetron.usHeatTimeLimitPara, 4);
            SendHmiMsg(hmiHEATTIMELIMITBIT1, 0x0B, 0x0000);
            Magnetron.ubHeatTimeLimitTreat = FALSE;
        }

        if(TPSensor.ubPressSensorZeroParaTreat)//0x7C 压力传感器零点参数设定
        {
            Log_printf(TMPry.ubLogFun, "Pressure Sensor Zero Parameter be changed:%2.2f\r\n", TPSensor.fPressSensorZeroPara);
            AT24.Write_Multi_Bytes(pubPRESSSENSORZEROPARA_ADDR, (uint32_t)(TPSensor.fPressSensorZeroPara * 100), 4);
            SendHmiMsg(hmiPRESSSENSORZEROPARABIT1, 0x0B, 0x0000);
            TPSensor.ubPressSensorZeroParaTreat = FALSE;
        }

        if(TMPry.ubLogFunTreat)//0x7F 打印日志功能设置
        {
            Log_printf(TMPry.ubLogFun, "Log Function Setting be changed:%d\r\n", TMPry.ubLogFun);
            AT24.Write_Multi_Bytes(pubLOGFUN_ADDR, (uint32_t)(TMPry.ubLogFun), 4);
            SendHmiMsg(hmiLOGFUNBIT1, 0x0B, 0x0000);
            TMPry.ubLogFunTreat = FALSE;
        }

        if(Magnetron.ubHeatTempChkFunTreat)//0x15 升温检测功能设置及参数设定
        {
            Log_printf(TMPry.ubLogFun, "Heating Temp Check Function and Parameter be changed:%d---%d\r\n", Magnetron.ubHeatTempChkFun, Magnetron.ucHeatUpRate);
            AT24.Write_Multi_Bytes(pubHEATUPCHKFUN_ADDR, (uint32_t)(Magnetron.ubHeatTempChkFun), 4);
            AT24.Write_Multi_Bytes(pubHEATUPCHKPARA_ADDR, (uint32_t)(Magnetron.ucHeatUpRate), 4);
            SendHmiMsg(hmiHUCHKFUNBIT1, 0x0B, 0x0000);
            Magnetron.ubHeatTempChkFunTreat = FALSE;
        }

        if(Magnetron.ubPressChkFunTreat)//0x16 压力检测功能设置及参数设定
        {
            Log_printf(TMPry.ubLogFun, "Pressure Check Function and Parameter be changed:%d---%d---%d\r\n", Magnetron.ubPressChkFun, Magnetron.ucPressChkHeatUpPara, Magnetron.ucPressChkHeatKeepPara);
            AT24.Write_Multi_Bytes(pubPRESSCHKFUN_ADDR, (uint32_t)(Magnetron.ubPressChkFun), 4);
            AT24.Write_Multi_Bytes(pubPRESSCHKHEATUPPARA_ADDR, (uint32_t)(Magnetron.ucPressChkHeatUpPara), 4);
            AT24.Write_Multi_Bytes(pubPRESSCHKHEATKEEPPARA_ADDR, (uint32_t)(Magnetron.ucPressChkHeatKeepPara), 4);
            SendHmiMsg(hmiPCHKFUNBIT1, 0x0B, 0x0000);
            Magnetron.ubPressChkFunTreat = FALSE;
        }

        if(Magnetron.ubCoolTempChkFunTreat)//0x17 冷却检测功能设置及参数设定
        {
            Log_printf(TMPry.ubLogFun, "Cooling Temp Check Function and Parameter be changed:%d---%d\r\n", Magnetron.ubCoolTempChkFun, Magnetron.ucCoolDownRate);
            AT24.Write_Multi_Bytes(pubCOOLDOWNCHKFUN_ADDR, (uint32_t)(Magnetron.ubCoolTempChkFun), 4);
            AT24.Write_Multi_Bytes(pubCOOLDOWNCHKPARA_ADDR, (uint32_t)(Magnetron.ucCoolDownRate), 4);
            SendHmiMsg(hmiCDCHKFUNBIT1, 0x0B, 0x0000);
            Magnetron.ubCoolTempChkFunTreat = FALSE;
        }

        //==================== 0x01 BL模式开启（带重启逻辑，特殊逻辑保留完整） ====================
        if(STMFLASH.ubBLONTreat)
        {
            // STMFLASH.Data[0] = (uint16_t)flaSTARTUP_BL;
            // STMFLASH.Data[1] = (uint16_t)flaSTARTUP_BL;
            // if(TMPry.EnergyPlatChk() && TMPry.OriginPosChk())
            // {
            //     TMPry.ubPost = FALSE;//关闭主动上报
            //     if(STMFLASH.Write(flaPARSEC_ADDR, STMFLASH.Data, 2))
            //     {
            //         SendHmiMsg(hmiBLONBIT1, 0x0B, 0x0000);
            //         Log_printf(TMPry.ubLogFun, "******************BL MODE IS ON **********************\r\n");
            //         HAL_Delay(20);
            //         STMFLASH.Restart();
            //     }
            //     else
            //     {
            //         SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECBLON << 8 | hmiECFAULT1));
            //     }
            // }
            // else
            // {
            //     SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECBLON << 8 | hmiECFAULT2));
            // }
            STMFLASH.ubBLONTreat = FALSE;
        }

        //==================== 0x02 进入IAP升级模式 ====================
        if(STMFLASH.ubBLOFFTreat)
        {
            if(STMFLASH.IAP_set(0))
            {
                SendHmiMsg(hmiBLOFFBIT1, 0x0B, 0x0000);
                HAL_Delay(20);
                STMFLASH.Restart();
            }
            else
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECBLOFF << 8 | hmiECALARM4));//0x0204
            }
            STMFLASH.ubBLOFFTreat = FALSE;
        }

        osDelay(10);
        xEventGroupSetBits(MyEvent01Handle, BIT_MOVETASK07_EVENT);
    }
    /* USER CODE END MOVE_TASK */
}

/* USER CODE BEGIN Header_DEV_TASK */
/**
* @brief Function implementing the DEV thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_DEV_TASK */
void DEV_TASK(void const* argument)
{
    /* USER CODE BEGIN DEV_TASK */
    ubool_t ubOneClose = FALSE;          //预加压前关闭泄压阀单次触发标志
    ubool_t ubOneOpen = FALSE;          //预加压特殊功能打开泄压阀单次触发标志
    /* Infinite loop */
    for(;;)
    {
        //==================== 0x40 打开低压气源 ====================
        if(AirPress.ubAirPressOnTreat)
        {
            TPSensor.ubPSSuper = FALSE;
            TMPry.Update();
            if(AirPress.AirPressOn())
            {
                SendHmiMsg(hmiAIRPRESSONBIT1, 0x0B, 0x0000);
            }
            else
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECAIRPRESSON << 8 | hmiECFAULT2));
            }
            AirPress.ubAirPressOnTreat = FALSE;
        }

        //==================== 0x41 关闭低压气源 ====================
        if(AirPress.ubAirPressOffTreat)
        {
            TMPry.Update();
            if(AirPress.AirPressOff())
            {
                SendHmiMsg(hmiAIRPRESSOFFBIT1, 0x0B, 0x0000);
            }
            else
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECAIRPRESSOFF << 8 | hmiECFAULT2));
            }
            AirPress.ubAirPressOffTreat = FALSE;
        }

        //==================== 0x42 打开排气风扇 ====================
        if(FanExhaust.ubExhaustOnTreat)
        {
            FanExhaust.ExhaustOn();
            SendHmiMsg(hmiFANONBIT1, 0x0B, 0x0000);
            FanExhaust.ubExhaustOnTreat = FALSE;
        }

        //==================== 0x43 关闭排气风扇 ====================
        if(FanExhaust.ubExhaustOffTreat)
        {
            FanExhaust.ExhaustOff();
            SendHmiMsg(hmiFANOFFBIT1, 0x0B, 0x0000);
            FanExhaust.ubExhaustOffTreat = FALSE;
        }

        //==================== 0x44 打开预加压阀 ====================
        if(CylPreChg.ubPreChargeOnTreat)//打开预加压阀指令 需要处理
        {
            if(!CylPreChg.ubEnChg)//如果不具备预加压条件，直接反馈给上位机，并返回
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRECHARGEON << 8 | hmiECFAULT2));
                ubOneClose = FALSE;
                CylPreChg.ubPreChargeOnTreat = FALSE;
            }
            else
            {
                if(!ubOneClose)
                {
                    CylDrain.ubDisChargeOffTreat = TRUE;//如果过程中有故障，上位机会报故障并停止运行（关掉预加压阀）
                    ubOneClose = TRUE;
                    Timer6.usPre_ChgTreat_Timer = 0;
                }

                //泄压阀关闭成功，执行预加压打开
                if(CylDrain.ubCloseOk)
                {
                    ubOneClose = FALSE;
                    TPSensor.ubPSSuper = FALSE;//打开预加压阀需要把压力传感器检测超级权限失能
                    TMPry.Update();
                    if(CylPreChg.PreChargeOn())
                    {
                        if(CylPreChg.ucErr == 0)
                        {
                            SendHmiMsg(hmiPRECHARGEONBIT1, 0x0B, 0x0000);
                        }
                        else
                        {
                            SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRECHARGEON << 8 | hmiECFAULT1));
                        }
                    }
                    else
                    {
                        SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRECHARGEON << 8 | hmiECFAULT2));
                    }
                    CylPreChg.ubPreChargeOnTreat = FALSE;
                }

                //8s超时判定
                if(Timer6.usPre_ChgTreat_Timer > TIMER_1s * 8)
                {
                    ubOneClose = FALSE;//重新置位为下一次做准备
                    SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRECHARGEON << 8 | hmiECFAULT2));
                    CylPreChg.ubPreChargeOnTreat = FALSE;
                }
            }
        }

        //==================== 0x45 关闭预加压阀 ====================
        if(CylPreChg.ubPreChargeOffTreat)
        {
            if(CylPreChg.PreChargeOff())
            {
                SendHmiMsg(hmiPRECHARGEOFFBIT1, 0x0B, 0x0000);
            }
            else
            {
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRECHARGEOFF << 8 | hmiECFAULT1));
            }
            CylPreChg.ubPreChargeOffTreat = FALSE;
        }

        //==================== 0x46 打开微波电源 ====================
        if(SldRelay.ubWavePowerOnTreat)
        {
            SldRelay.WavePowerOn();
            SendHmiMsg(hmiWAVEPOWERONBIT1, 0x0B, 0x0000);
            SldRelay.ubWavePowerOnTreat = FALSE;
        }

        //==================== 0x47 关闭微波电源 ====================
        if(SldRelay.ubWavePowerOffTreat)
        {
            SldRelay.WavePowerOff();
            SendHmiMsg(hmiWAVEPOWEROFFBIT1, 0x0B, 0x0000);
            SldRelay.ubWavePowerOffTreat = FALSE;
        }

        //==================== 0x48 打开罐盖冷却电机 ====================
        if(FanCooling.ubCoolingOnTreat)
        {
            FanCooling.CoolingOn();
            SendHmiMsg(hmiFANCOOLINGONBIT1, 0x0B, 0x0000);
            FanCooling.ubCoolingOnTreat = FALSE;
        }

        //==================== 0x49 关闭罐盖冷却电机 ====================
        if(FanCooling.ubCoolingOffTreat)
        {
            FanCooling.CoolingOff();
            SendHmiMsg(hmiFANCOOLINGOFFBIT1, 0x0B, 0x0000);
            FanCooling.ubCoolingOffTreat = FALSE;
        }

        //==================== 预加压特殊清洗功能 ====================
        if(CylPreChg.ubSpFun)
        {
            if(!ubOneOpen)
            {
                CylDrain.ubDisChargeOnTreat = TRUE;     //打开泄压阀
                ubOneOpen = TRUE;
                Timer6.usPre_ChgTreat2_Timer = 0;
            }

            //预加压阀打开到位，执行泄压阀延时清洗
            if(CylPreChg.ubValvePreOn && CylPreChg.ChkOpenOk())
            {
                ubOneOpen = FALSE;
                // Log_printf(TMPry.ubLogFun, "01-PreCharge Value have been openned!\r\n");
                Timer6.usPrs_Clean_Timer = 0;

                //【重要警告】此处阻塞延时会卡住整个DEV_TASK，建议后续改造非阻塞状态机
                do
                {
                    osDelay(1000);//1000不合适，可以改成100精度更好
                    // Log_printf(TMPry.ubLogFun, "02-PreCharge Value have been openned! times increasing...\r\n");
                } while(Timer6.usPrs_Clean_Timer < CylPreChg.ucTimeClear * TIMER_1s);

                // Log_printf(TMPry.ubLogFun, "03-PreCharge Value have been openned! TimeClear arrived-%d...\r\n", CylPreChg.ucTimeClear);
                CylDrain.ubDisChargeOffTreat = TRUE;//关闭泄压阀
                CylPreChg.ubSpFun = FALSE;
            }

            //8s超时
            if(Timer6.usPre_ChgTreat2_Timer > TIMER_1s * 8)
            {
                ubOneOpen = FALSE;
                CylPreChg.ubSpFun = FALSE;
            }
        }

        osDelay(10);
        xEventGroupSetBits(MyEvent01Handle, BIT_DEVTASK09_EVENT);
    }
    /* USER CODE END DEV_TASK */
}

/* USER CODE BEGIN Header_CHK_TASK */
/**
* @brief Function implementing the CHK thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_CHK_TASK */
void CHK_TASK(void const* argument)
{
    /* USER CODE BEGIN CHK_TASK */
    for(;;)
    {
        //==================== 0x00 握手指令 ====================
        if(TMPry.ubHandShakeTreat)
        {
            SendHmiMsg(hmiHANDSHAKEBIT1, 0x0B, 0x0000);
            TMPry.ubHandShakeTreat = FALSE;
        }

        //==================== 0x11 暂停加热 ====================
        if(Magnetron.ubHeatPauseTreat)
        {
            SldRelay.WavePowerOff();
            SendHmiMsg(hmiHEATPAUSEBIT1, 0x0B, 0x0000);
            Magnetron.ubHeatPauseTreat = FALSE;
        }

        //==================== 0x12 停止加热 ====================
        if(Magnetron.ubHeatOffTreat)
        {
            SldRelay.WavePowerOff();
            Magnetron.HeatOff();
            SendHmiMsg(hmiHEATOFFBIT1, 0x0B, 0x0000);
            Magnetron.ubHeatOffTreat = FALSE;
        }

        //==================== 0x60 查询初始位置 ====================
        if(TMPry.ubOriginPosTreat)
        {
            if(TMPry.OriginPosChk())
                SendHmiMsg(hmiORIGINPOSCHKBIT1, 0x0B, 0x0000);
            else
                SendHmiMsg(hmiORIGINPOSCHKBIT1, 0x0B, 0x0100);
            TMPry.ubOriginPosTreat = FALSE;
        }

        //==================== 0x61 查询能源平台状态 ====================
        if(TMPry.ubEnergyPlatTreat)
        {
            if(TMPry.EnergyPlatChk())
                SendHmiMsg(hmiENERGYPLATCHKBIT1, 0x0B, 0x0000);
            else
                SendHmiMsg(hmiENERGYPLATCHKBIT1, 0x0B, 0x0100);
            TMPry.ubEnergyPlatTreat = FALSE;
        }

        //==================== 0x62 查询电磁阀/传感器状态 ====================
        if(TMPry.ubSVTreat)
        {
            SendHmiMsg(hmiSVCHKBIT1, 0x3E, 0x0000);
            TMPry.ubSVTreat = FALSE;
        }

        //==================== 0x63 查询序列号 ====================
        if(TMPry.ubSNTreat)
        {
            SendHmiMsg(hmiREADSERIALBIT1, 0x16, 0x0000);
            TMPry.ubSNTreat = FALSE;
        }

        //==================== 0x64 查询固件版本 ====================
        if(TMPry.ubVerTreat)
        {
            SendHmiMsg(hmiREADVERBIT1, 0x26, 0x0000);
            TMPry.ubVerTreat = FALSE;
        }

        //==================== 0x66 查询罐盖闭合位置 ====================
        if(TMPry.ubClosePosChkTreat)
        {
            if(TMPry.ClosePosChk())
                SendHmiMsg(hmiCLOSEPOSCHKBIT1, 0x0B, 0x0000);
            else
                SendHmiMsg(hmiCLOSEPOSCHKBIT1, 0x0B, 0x0100);
            TMPry.ubClosePosChkTreat = FALSE;
        }

        //==================== 0x67 查询急停状态 ====================
        if(TMPry.ubEmBtnChkTreat)
        {
            if(EmStop.ubErr)
                SendHmiMsg(hmiEMBTNCHKBIT1, 0x0B, 0x0000);
            else
                SendHmiMsg(hmiEMBTNCHKBIT1, 0x0B, 0x0100);
            TMPry.ubEmBtnChkTreat = FALSE;
        }

        osDelay(10);
        xEventGroupSetBits(MyEvent01Handle, BIT_CHKTASK03_EVENT);
    }
    /* USER CODE END CHK_TASK */
}

/* USER CODE BEGIN Header_PRS_TASK */
/**
* @brief Function implementing the PRS thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_PRS_TASK */
void PRS_TASK(void const* argument)
{
    /* USER CODE BEGIN PRS_TASK */
    uint8_t ucTmp1 = 2, ucTmp2 = 0, ucTmp3 = 0;
    /* Infinite loop */
    for(;;)
    {
        //==================== 0x50 预加压控制流程 ====================
        if(CylPreChg.ubPreChargePrsTreat && CylDrain.ubOpenOk)
        {
            uint8_t ucMsgFlag = 0;
            TMPry.Update();

            if(CylPreChg.PreChargePrs())
            {
                if(CylPreChg.ubErrPrs == FALSE)
                    ucMsgFlag = 1;    //预加压正常完成
                else
                    ucMsgFlag = 2;    //预加压流程故障
            }
            else
            {
                ucMsgFlag = 3;        //不具备预备加压条件
            }

            switch(ucMsgFlag)
            {
            case 1:
                SendHmiMsg(hmiPRECHARGEPRSBIT1, 0x0B, 0x0000);
                break;
            case 2:
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRECHARGEPRS << 8 | hmiECFAULT0));
                break;
            case 3:
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECPRECHARGEPRS << 8 | hmiECFAULT2));
                break;
            }

            CylPreChg.usTarPress = 0;
            CylPreChg.ubPreChargePrsTreat = FALSE;
        }

        //==================== 0x51 泄压控制流程 ====================
        if(CylDrain.ubDisChargePrsTreat)
        {
            TMPry.Update();

            if(CylDrain.DisChargePrs())
            {
                if(CylDrain.ubErrPrs == FALSE && CylDrain.ubAlarmPrs == FALSE)
                {
                    //1 正常泄压完成
                    SendHmiMsg(hmiDISCHARGEPRSBIT1, 0x0B, 0x0000);
                }
                else if(CylDrain.ubErrPrs == FALSE && CylDrain.ubAlarmPrs == TRUE)
                {
                    //2 异常开罐警告
                    SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDISCHARGEPRS << 8 | hmiECALARM3));
                }
                else if(CylDrain.ubErrPrs == TRUE && CylDrain.ubAlarmPrs == FALSE)
                {
                    //3 泄压阀打开故障
                    SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDISCHARGE << 8 | hmiECFAULT1));
                }
                else if(CylDrain.ubErrPrs == TRUE && CylDrain.ubAlarmPrs == TRUE)
                {
                    //4 泄压超时故障
                    SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDISCHARGEPRS << 8 | hmiECFAULT1));
                }
            }
            else
            {
                //5 不具备流程泄压条件
                SendHmiMsg(hmiPOSTALARMBIT1, 0x0C, (uint16_t)(hmiECDISCHARGEPRS << 8 | hmiECFAULT2));
            }

            CylDrain.ubDisChargePrsTreat = FALSE;
        }

        //==================== 0x72 压力传感器调零 ====================
        if(TPSensor.ubPressSensorZeroTreat)
        {
            // Log_printf(TMPry.ubLogFun, "PressSensorZero ing....0\r\n");
            if(TMPry.OriginPosChk() && TPSensor.PressSensorZero())
            {
                // Log_printf(TMPry.ubLogFun, "PressSensorZero ing....2\r\n");
                //写入EEPROM 符号、整数、两位小数
                if(TPSensor.fPress2SensorZero < 0.0f)
                {
                    float fAbsVal = 0.0f - TPSensor.fPress2SensorZero;
                    uint16_t usData = (uint16_t)(fAbsVal * 100.0f);
                    AT24.Write_Byte(pubPRESSZERO_ADDR, 0x01);
                    AT24.Write_Byte(pubPRESSZERO_ADDR + 1, (uint8_t)(usData >> 8));
                    AT24.Write_Byte(pubPRESSZERO_ADDR + 2, (uint8_t)(usData & 0xFF));
                }
                else
                {
                    uint16_t usData = (uint16_t)(TPSensor.fPress2SensorZero * 100.0f);
                    AT24.Write_Byte(pubPRESSZERO_ADDR, 0x00);
                    AT24.Write_Byte(pubPRESSZERO_ADDR + 1, (uint8_t)(usData >> 8));
                    AT24.Write_Byte(pubPRESSZERO_ADDR + 2, (uint8_t)(usData & 0xFF));
                }

                //重新读取零点刷新内存变量
                ucTmp1 = AT24.Read_Byte(pubPRESSZERO_ADDR);
                ucTmp2 = AT24.Read_Byte(pubPRESSZERO_ADDR + 1);
                ucTmp3 = AT24.Read_Byte(pubPRESSZERO_ADDR + 2);
                if(ucTmp1 == 0)
                {
                    TPSensor.fPress2SensorZero = (float)(((uint16_t)ucTmp2 << 8 | ucTmp3) / 100.0f);
                }
                else if(ucTmp1 == 1)
                {
                    TPSensor.fPress2SensorZero = 0.0f - (float)(((uint16_t)ucTmp2 << 8 | ucTmp3) / 100.0f);
                }

                SendHmiMsg(hmiPRESSSENSORZEROBIT1, 0x0B, 0x0000);
            }
            else
            {
                //不在原位 / 调零失败
                SendHmiMsg(hmiPRESSSENSORZEROBIT1, 0x0B, 0x0100);
            }

            TPSensor.ubPressSensorZeroTreat = FALSE;
        }

        osDelay(10);
        //注释保留：流程运行时间较长，禁止设置事件标志
        //xEventGroupSetBits(MyEvent01Handle,BIT_PRSTASK13_EVENT);
    }
    /* USER CODE END PRS_TASK */
}

/* USER CODE BEGIN Header_MYIWDG_TASK */
/**
* @brief Function implementing the MYIWDG thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_MYIWDG_TASK */
void MYIWDG_TASK(void const* argument)
{
    /* USER CODE BEGIN MYIWDG_TASK */
    EventBits_t xEvent;
    const TickType_t xTicksToWait = 12000 / portTICK_PERIOD_MS; //设置等待时间为12s

    /* Infinite loop */
    for(;;)
    {
        xEvent = xEventGroupWaitBits(
            MyEvent01Handle,   //事件句柄
            BIT_TASKALL_EVENT, //事件
            pdTRUE,            //退出时清除事件位
            pdTRUE,            //"逻辑与" - 满足所有事件
            xTicksToWait       //等待时间
        );
        if((xEvent & (BIT_TASKALL_EVENT)) == (BIT_TASKALL_EVENT))
        {
            // Log_printf(TMPry.ubLogFun, "IWDG-ALLTASK-RUNNING...\r\n");
            MyIWDG.FeedDog();
        }
        else
        {
        }
    }
    /* USER CODE END MYIWDG_TASK */
}

/* vMyTimer_TPM_CallBack function */
void vMyTimer_TPM_CallBack(void const* argument)
{
    /* USER CODE BEGIN vMyTimer_TPM_CallBack */
      //2-编写软件定时器回调函数
      //校验形参
    configASSERT(argument);
    //发送任务通知，开始温度及压力测量
    xTaskNotifyGive(TPMHandle);
    /* USER CODE END vMyTimer_TPM_CallBack */
}

/* vMyTimer_FTH_Callback function */
void vMyTimer_FTH_Callback(void const* argument)
{
    /* USER CODE BEGIN vMyTimer_FTH_Callback */
      //2-编写软件定时器回调函数
      //校验形参
    configASSERT(argument);
    //发送任务通知，开始冷却水流量及温湿度测量
    xTaskNotifyGive(FTHHandle);
    /* USER CODE END vMyTimer_FTH_Callback */
}

/* vMyTimer_STA_Callback function */
void vMyTimer_STA_Callback(void const* argument)
{
    /* USER CODE BEGIN vMyTimer_STA_Callback */
      //2-编写软件定时器回调函数
      //校验形参
    configASSERT(argument);
    //发送任务通知，开始仪器状态刷新
    xTaskNotifyGive(STAHandle);
    /* USER CODE END vMyTimer_STA_Callback */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

