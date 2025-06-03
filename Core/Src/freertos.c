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
//启用CPU运行时间的统计需要以下步骤
//0-配置定时器7，在CubeMX中设置Active，Prescaler:72000000/1000000-1 ,Counter Mode:Up,Counter Period:1000000/20000-1,auto-reload reload:Enable，在NVIC Settings中打开定时器7的全局中断
//0-启用运行时间及任务状态获取功能，在CubeMX中->Middleware->FREERTOS->Config parameters-> Run time and task stats gathering related definitions中的GENERATE_RUN_TIME_STATS/USE_TRACE_FACILITY / USE_STATS_FORMATTING_CUNCTIONS 这样三项设置为Enable
//1-启用定时器7，在myinit.c中启动定时器7：HAL_TIM_Base_Start_IT(&htim7)；
//2-定义变量ulCPU_RunTime,在main.c中定义这个变量
//3-在main.c中定时器回调函数HAL_TIM_PeriodElapsedCallback中，对变量ulCPU_RunTime进行++
//4-在freertos.c中，声明外部变量ulCPU_RunTime
//5-在freertos.c中，在系统函数__weak void configureTimerForRunTimeStats中，对变量进行置零ulCPU_RunTime=0，在系统函数__weak unsigned long getRunTimeCounterValue中，返回ulCPU_RunTime数值
//6-在freertos.c中，创建打印任务，并且创建相关数组打印输出结果


//4-CPU运行时间-在freertos.c中，声明外部变量ulCPU_RunTime（如不需要注释以下一行）
//extern uint32_t ulCPU_RunTime;                                                            //main.c里面定义了CPU的运行时间变量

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

void LED0_Task(void const * argument);
void HMI_TASK(void const * argument);
void CPUINFO_TASK(void const * argument);
void TPM_TASK(void const * argument);
void HEAT_TASK(void const * argument);
void STA_TASK(void const * argument);
void LIGHT_TASK(void const * argument);
void EMSTOP_TASK(void const * argument);
void FTH_TASK(void const * argument);
void MOVE_TASK(void const * argument);
void DEV_TASK(void const * argument);
void CHK_TASK(void const * argument);
void PRS_TASK(void const * argument);
void MYIWDG_TASK(void const * argument);
void vMyTimer_TPM_CallBack(void const * argument);
void vMyTimer_FTH_Callback(void const * argument);
void vMyTimer_STA_Callback(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* GetTimerTaskMemory prototype (linked to static allocation support) */
void vApplicationGetTimerTaskMemory( StaticTask_t **ppxTimerTaskTCBBuffer, StackType_t **ppxTimerTaskStackBuffer, uint32_t *pulTimerTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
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

void vApplicationGetTimerTaskMemory( StaticTask_t **ppxTimerTaskTCBBuffer, StackType_t **ppxTimerTaskStackBuffer, uint32_t *pulTimerTaskStackSize )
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
    if(MyEvent01Handle == NULL)
        Log_printf(TMPry.ubLogFun,"EventGroup have been created unsuccessfully\r\n\r\n");
    else
        Log_printf(TMPry.ubLogFun,"EventGroup have been created successfully\r\n\r\n");
  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* definition and creation of MutexSendArr */
  osMutexDef(MutexSendArr);
  MutexSendArrHandle = osMutexCreate(osMutex(MutexSendArr));

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */

  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* definition and creation of hmiBinarySem */
  osSemaphoreDef(hmiBinarySem);
  hmiBinarySemHandle = osSemaphoreCreate(osSemaphore(hmiBinarySem), 1);

  /* definition and creation of tpmBinarySem */
  osSemaphoreDef(tpmBinarySem);
  tpmBinarySemHandle = osSemaphoreCreate(osSemaphore(tpmBinarySem), 1);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
    //STM32CubeMX生成的FreeRTOS代码创建的二值信号量时，默认为1，意思是创建成功后立即释放了一次二值信号量，这里赋值0，此处获取一次，避免误同步
    xSemaphoreTake(hmiBinarySemHandle,0);
    xSemaphoreTake(tpmBinarySemHandle,0);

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
  /* start timers, add new ones, ... */
    //1-启动TPM软件定时器
    if(MyTimer_TPMHandle!=NULL)
    {
        Log_printf(TMPry.ubLogFun,"Timer of TPM have been created successfully，Cycle:1000ms\r\n");
      xTimerChangePeriod(MyTimer_TPMHandle,1000,0);
      if(xTimerStart(MyTimer_TPMHandle,0)==pdPASS)
      {
          Log_printf(TMPry.ubLogFun,"Timer of TPM start！\r\n");
      }
    }
    //1-启动FTH软件定时器
    if(MyTimer_FTHHandle!=NULL)
    {
      Log_printf(TMPry.ubLogFun,"Timer of FTH have been created successfully，Cycle:3000ms\r\n");
      xTimerChangePeriod(MyTimer_FTHHandle,3000,0);
      if(xTimerStart(MyTimer_FTHHandle,0)==pdPASS)
      {
          Log_printf(TMPry.ubLogFun,"Timer of FTH start！\r\n");
      }
    }
    
    //1-启动STA软件定时器
    if(MyTimer_STAHandle!=NULL)
    {
      Log_printf(TMPry.ubLogFun,"Timer of STA have been created successfully，Cycle:1000ms\r\n");
      xTimerChangePeriod(MyTimer_STAHandle,1000,0);
      if(xTimerStart(MyTimer_STAHandle,0)==pdPASS)
      {
          Log_printf(TMPry.ubLogFun,"Timer of STA start！\r\n");
      }
    }
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of LED0 */
  osThreadDef(LED0, LED0_Task, osPriorityBelowNormal, 0, 128);
  LED0Handle = osThreadCreate(osThread(LED0), NULL);

  /* definition and creation of HMI */
  osThreadDef(HMI, HMI_TASK, osPriorityHigh, 0, 256);
  HMIHandle = osThreadCreate(osThread(HMI), NULL);

  /* definition and creation of CPUINFO */
  osThreadDef(CPUINFO, CPUINFO_TASK, osPriorityBelowNormal, 0, 512);
  CPUINFOHandle = osThreadCreate(osThread(CPUINFO), NULL);

  /* definition and creation of TPM */
  osThreadDef(TPM, TPM_TASK, osPriorityAboveNormal, 0, 384);
  TPMHandle = osThreadCreate(osThread(TPM), NULL);

  /* definition and creation of HEAT */
  osThreadDef(HEAT, HEAT_TASK, osPriorityNormal, 0, 384);
  HEATHandle = osThreadCreate(osThread(HEAT), NULL);

  /* definition and creation of STA */
  osThreadDef(STA, STA_TASK, osPriorityNormal, 0, 256);
  STAHandle = osThreadCreate(osThread(STA), NULL);

  /* definition and creation of LIGHT */
  osThreadDef(LIGHT, LIGHT_TASK, osPriorityLow, 0, 256);
  LIGHTHandle = osThreadCreate(osThread(LIGHT), NULL);

  /* definition and creation of EMSTOP */
  osThreadDef(EMSTOP, EMSTOP_TASK, osPriorityHigh, 0, 128);
  EMSTOPHandle = osThreadCreate(osThread(EMSTOP), NULL);

  /* definition and creation of FTH */
  osThreadDef(FTH, FTH_TASK, osPriorityNormal, 0, 256);
  FTHHandle = osThreadCreate(osThread(FTH), NULL);

  /* definition and creation of MOVE */
  osThreadDef(MOVE, MOVE_TASK, osPriorityNormal, 0, 256);
  MOVEHandle = osThreadCreate(osThread(MOVE), NULL);

  /* definition and creation of DEV */
  osThreadDef(DEV, DEV_TASK, osPriorityBelowNormal, 0, 256);
  DEVHandle = osThreadCreate(osThread(DEV), NULL);

  /* definition and creation of CHK */
  osThreadDef(CHK, CHK_TASK, osPriorityAboveNormal, 0, 256);
  CHKHandle = osThreadCreate(osThread(CHK), NULL);

  /* definition and creation of PRS */
  osThreadDef(PRS, PRS_TASK, osPriorityLow, 0, 256);
  PRSHandle = osThreadCreate(osThread(PRS), NULL);

  /* definition and creation of MYIWDG */
  osThreadDef(MYIWDG, MYIWDG_TASK, osPriorityRealtime, 0, 128);
  MYIWDGHandle = osThreadCreate(osThread(MYIWDG), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_LED0_Task */
/**
  * @brief  Function implementing the LED0 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_LED0_Task */
void LED0_Task(void const * argument)
{
  /* USER CODE BEGIN LED0_Task */
  /* Infinite loop */
  for(;;)
  {

    osDelay(1000);
    //翻转LED
    LED.Flip(LED0);
    //设置事件标志
    xEventGroupSetBits(MyEvent01Handle,BIT_LED0TASK08_EVENT);
     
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
void HMI_TASK(void const * argument)
{
  /* USER CODE BEGIN HMI_TASK */
    BaseType_t xResult;
//    uint32_t ulStartMs, ul_IntervalMs;
//    uint32_t ulStartNsTicks, ul_IntervalNsTicks;
//    float l_fUs;  // 微秒时间
  /* Infinite loop */
  for(;;)
  {

      //获取二值信号量，无限等待
      xResult=xSemaphoreTake(hmiBinarySemHandle,portMAX_DELAY);
     
      if(xResult==pdTRUE)
      {
          
//          TMPry.vGetStartTime(&ulStartMs, &ulStartNsTicks);
//          串口通讯数据处理
            HMI.Handler();
//          HAL_Delay(1000);
//          TMPry.vGetIntervalTime(ulStartMs, ulStartNsTicks, &ul_IntervalMs, &ul_IntervalNsTicks);
//          l_fUs = ul_IntervalMs * 1000.0f + ul_IntervalNsTicks * pubNS_PER_SYS_TICK / 1000.0f;
//          Log_printf(TMPry.ubLogFun,"本次处理二维数组使用时间%f 微秒\r\n",l_fUs);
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
void CPUINFO_TASK(void const * argument)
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
      osDelay(10);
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
void TPM_TASK(void const * argument)
{
  /* USER CODE BEGIN TPM_TASK */
    BaseType_t xHigherPriorityTaskWoken=pdFAIL,xResult2;
    uint16_t usJ=0,usK=0,usM=0,usN=0,usP=0,usQ=0,usR=0,usS=0,usT=0,usU=0; //取消使用usI=0(极限压力),usL=0(水流量过大),usO=0(水流量不足),
    
  /* Infinite loop */  
  for(;;)
  {
//       Log_printf(TMPry.ubLogFun,"\r\n------------TPM_TASK----------\r\n");
      //3-获取任务通知(间隔1000ms软件定时器MyTimer_TPM会发送一次任务通知即间隔1000ms测量一次温度和压力)
      ulTaskNotifyTake(pdTRUE,portMAX_DELAY);//第一各参数设置为pdTRUE时，其作用与二值信号量是一样的
      TPSensor.Measure();

      //主动上报机器参数
      if(TMPry.ubPost)
      {
           
           
           //获取互斥信号量，无限等待
           xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
           if(xResult2==pdTRUE)
               HMI.SendArr(hmiPOSTPARASBIT1,0x1F,0x0000);          //SIZE 31（0x1F）个字节
           //释放互斥信号量
           xResult2=xSemaphoreGive(MutexSendArrHandle);
           
           
      }
      
      
    //释放二值信号量给加热任务
     xSemaphoreGiveFromISR(tpmBinarySemHandle,&xHigherPriorityTaskWoken);
    //如果有高优先级任务就绪，执行一次任务切换
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
      
      
      /********************************************1-预测压力计算********************************************/
      if( Magnetron.usTarTemp > TPSensor.usTempStartCalculate && (uint16_t)TPSensor.fTempLiq2 > TPSensor.usTempStartDetect) //当加热目标温度大于0( TPSensor.usTempStartCalculate) 且实际载荷液测量温度大于0(TPSensor.usTempStartDetect)
      {
              //查理德定理 P1/T1=P2/T2 -> P2=P1*T2/T1(T1,T2均为热力学温度即实测温度+273)
              TPSensor.fPressLimCalculate=(float)(TPSensor.fPress2*(Magnetron.usTarTemp-TMPry.ucTempOfAirDelta+273)/(TPSensor.fTempLiq2-TMPry.ucTempOfAirDelta+273)) ;
              //极限压力预警计算值*100 后提取高字节数据
              TPSensor.ucPressLimCal_H=(uint8_t)((uint16_t)(TPSensor.fPressLimCalculate*100) >>8 );
              //极限压力预警计算值*100 后提取低字节数据
              TPSensor.ucPressLimCal_L=(uint8_t)((uint16_t)(TPSensor.fPressLimCalculate*100) &0x00ff );
              
              if((uint16_t)TPSensor.fPressLimCalculate > TPSensor.usPressMaxLimitPara )
              {
                  //1.停止微波电源
                  SldRelay.WavePowerOff();
                  
                  //2.报故障停止加热
                  //0x00故障，停止运行跳转复位，弹窗（不会执行第二次）
                  
                  //获取互斥信号量，无限等待
                  xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                  if(xResult2==pdTRUE)
                      HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECCALPRESSOVER<<8 | hmiECFAULT0)   );
                  //释放互斥信号量
                  xResult2=xSemaphoreGive(MutexSendArrHandle);
                  
                  //修改磁控管加热模式为：停止加热，不运行第二次
                  Magnetron.ucMRun=0;
                  //持续加热标志0，用于多段加热的时候给 加热时间限制 清零的标志
                  Magnetron.ubEnFlag=FALSE;
              }
          
          }
      /********************************************2-压力极限********************************************/
      
      if((uint16_t)(TPSensor.fPress2*10)>(uint16_t)(TPSensor.usPressMaxLimitPara*10))                           //相对压力超过20MPa,放大10倍比较
      {
//          Log_printf(TMPry.ubLogFun,"Pressure Over Limit...\r\n");
          //1.停止微波电源
          SldRelay.WavePowerOff();
          //2.关闭预加压阀
          CylPreChg.PreChargeOff();
          //3.报压力超限故障，每秒报一次，只要强制泄压到压力小于极限压力，就不再报故障
          //取消间隙报，改成每秒报一次，直到故障解除（解决在间隙中强制泄压启动了，压力故障条件已经不存在，进而不报故障）
//          if(usI==0)
//          {

               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRESSOVER<<8 | hmiECFAULT1)   );    //极限压力超限
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
//          }
               
          //4.启动超压泄压流程
          if(!CylDrain.DisChargeFoe())      //启动强制泄压，如果打开泄压阀失败
          {
                //打开泄压阀故障
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDISCHARGE<<8 | hmiECFAULT1)   );    
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
          
          
          }
          //取消间隙报，改成每秒报一次，直到故障解除（解决在间隙中强制泄压启动了，压力故障条件已经不存在，进而不报故障）
//          usI++;
//          if(usI>=30) //间隔30次(约半分钟)，如果温度仍然超限，继续报故障
//              usI=0;

      }
      /********************************************3-温度极限********************************************/
      
      if((uint16_t)TPSensor.fTempLiq2>=Magnetron.usTempMaxLimitPara)           //温度超限制（最大温度极限）
      {
          //1.停止微波电源
          SldRelay.WavePowerOff();
          //2.关闭预加压阀
          CylPreChg.PreChargeOff();
          //3.报故障
          if(usJ==0)
          {
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECTEMPOVER<<8 | hmiECFAULT1)   );    //极限温度超限
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
               
          }
          usJ++;
          if(usJ>=30) //间隔30次(约半分钟)，如果温度仍然超限，继续报故障
              usJ=0;
      }
      /********************************************4-温度传感器异常(超范围)********************************************/
      
      if(TPSensor.ubTempSensorErr)//温度传感器异常：不在测量范围
      {
//        Log_printf(TMPry.ubLogFun,"温度传感器异常TPSensor.ubTempSensorErr:%d-%d\r\n",TPSensor.ubTempSensorErr,!TPSensor.ubTempSensorErr);
          //1.停止微波电源
          SldRelay.WavePowerOff();
          //2.关闭预加压阀
          CylPreChg.PreChargeOff();
          //3.报故障
           if(usK==0)
           {
               
               //Log_printf(TMPry.ubLogFun,"温度传感器异常,报了一次故障\r\n");
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECTEMPSENSORERR<<8 | hmiECFAULT1)   ); 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
               
               //对温度传感器的驱动次数统计清零
               TPSensor.ucNumTempSensorErr=0;
               
           }
          usK++;
          if(usK>=30)//每隔30次(大约半分钟，驱动侧每1秒数字增加1次，30秒)，如果该情况继续存在，报相关故障
              usK=0;
          
          //清空标志 驱动侧统计的次数达到后，这部分只执行一次(需要注释掉这里，传感器的好坏有驱动进行确认，否则影响能源平台的判断)
          //TPSensor.ubTempSensorErr=FALSE;
      }
      
      /********************************************5-水流量故障检测********************************************/
      //取消使用临时变量usO
      if(FlowSensor.ubLowTreat)        //水流量不足
      {
          Log_printf(TMPry.ubLogFun,"Cooling Low Counting：%d\r\n",FlowSensor.ucNum2Low);
          if(FlowSensor.ucNum2Low==0)   //如果为流量正常后的第一次故障
          {
              Log_printf(TMPry.ubLogFun,"Cooling Low Error!\r\n");
              //1.停止微波电源
              SldRelay.WavePowerOff();
              //2.报故障
              
              //0x00故障，停止运行跳转复位（不会执行第二次）
              //获取互斥信号量，无限等待
              xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
              if(xResult2==pdTRUE)
                  HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECCOOLRATELOW<<8 | hmiECFAULT0)   );
              //释放互斥信号量
              xResult2=xSemaphoreGive(MutexSendArrHandle);
              

              //对流量过小次数统计清零
              FlowSensor.ucNumLow=0;
          }
          //每隔30次(大约15分钟，驱动那边每3秒数字增加1次，共10次即30秒报一次；30*30=900秒)，如果该情况继续存在，报相关故障
          FlowSensor.ucNum2Low++;
          if(FlowSensor.ucNum2Low>=30)
              FlowSensor.ucNum2Low=0;
          //清空标志  驱动侧统计的次数达到后，这部分只执行一次
          FlowSensor.ubLowTreat=FALSE;

          
      }
      //取消使用临时变量usL
      else if(FlowSensor.ubOverTreat)   //水流量过大
      {
//              Log_printf(TMPry.ubLogFun,"Cooling Over Alarm:%d\r\n",usL);
          if(FlowSensor.ucNum2Over==0)
          {
              //0x04警告，不弹窗，不停止运行(会重复执行,使用临时变量usL来做间断处理)

              //获取互斥信号量，无限等待
              xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
              if(xResult2==pdTRUE)
                  HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECCOOLRATEOVER<<8 | hmiECFAULT1)   ); //警告0x04改成故障0x01 20240710
              //释放互斥信号量
              xResult2=xSemaphoreGive(MutexSendArrHandle);
              
              
              
              //对流量过大次数统计清零
              FlowSensor.ucNumOver=0;
          }
          //每隔30次(大约15分钟，驱动那边每3秒数字增加1次，共30次即30秒报一次；30*30=900秒)，如果该情况继续存在，报相关故障
          FlowSensor.ucNum2Over++;
          if(FlowSensor.ucNum2Over>=30)
              FlowSensor.ucNum2Over=0;
          
          //清空标志  驱动侧统计的次数达到后，这部分只执行一次
          FlowSensor.ubOverTreat=FALSE;
      }
      /********************************************6-压力传感器异常(超范围)********************************************/
      
      if(TPSensor.ubPressSensorErr)//压力传感器异常：不在测量范围
      {
//          Log_printf(TMPry.ubLogFun,"OS压力测量值不在范围次数:%d \r\n",usM);
          //1.停止微波电源
          SldRelay.WavePowerOff();
          //2.报故障
           if(usM==0)
           {
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRESSSENSORERR<<8 | hmiECFAULT1)   ); 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
               
               //对故障统计次数清零
               TPSensor.ucNumPressSensorErr=0;
               
               
           }
          usM++;
          if(usM>=30) //每隔30次(大约半分钟，驱动侧每1秒数字增加1次，30秒)，如果该情况继续存在，报相关故障
              usM=0;
          //清空标志  驱动侧统计的次数达到后，这部分只执行一次(需要注释掉这里，传感器的好坏有驱动进行确认，否则影响能源平台的判断)
          //TPSensor.ubPressSensorErr=FALSE;
      }
      
       /********************************************7-磁控管温度异常********************************************/
      
        if(TPSensor.ubTempMagErr)//磁控管温度异常：不在测量范围
        {
          //1.停止微波电源
          SldRelay.WavePowerOff();
          //2.报故障

            if(usN==0)
            {
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECMAGTEMPERR<<8 | hmiECFAULT1)   ); 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
               
               //对统计次数清零
               TPSensor.ucNumTempMagErr=0;
               
               
            }
            usN++;
            if(usN>=60) //每隔60次(大约1分钟，驱动侧每1秒数字增加1次，共4次即4秒报一次，60秒)，如果该情况继续存在，报相关故障
                usN=0;
            
            //清空标志  驱动侧统计的次数达到后，这部分只执行一次(需要注释掉这里，传感器的好坏有驱动进行确认，否则影响能源平台的判断)
            //TPSensor.ubTempMagErr=FALSE;
        }
        /********************************************8-预留位置，临时变量usO暂未使用****************************/
        //usO给水流量不足 使用了

        /********************************************9-MCU温度异常********************************************/
        
        if(TPSensor.ubTempMcuErr)//MCU温度异常：不在测量范围
        {
          //1.停止微波电源
          SldRelay.WavePowerOff();
          //2.报故障
            if(usP==0)
            {
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECMCUTEMPERR<<8 | hmiECFAULT1)   ); 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
               //对统计次数清零
               TPSensor.ucNumTempMcuErr=0;
            }
            usP++;
            if(usP>=60)  //每隔60次(大约1分钟，驱动侧每1秒数字增加1次，共4次即4秒报一次，60秒)，如果该情况继续存在，报相关故障
                usP=0;
            
            
            //清空标志  驱动侧统计的次数达到后，这部分只执行一次(需要注释掉这里，传感器的好坏有驱动进行确认，否则影响能源平台的判断)
            //TPSensor.ubTempMcuErr=FALSE;
        }
        
        /********************************************10-环境温度异常********************************************/
        
        if(THSensor.ubTempEntErr)//环境温度异常
        {
          //1.停止微波电源
          SldRelay.WavePowerOff();
          //2.报故障
            if(usQ==0)
            {
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECTEMPENTERR<<8 | hmiECFAULT1)   ); 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
                  //对故障统计次数清零
                  THSensor.ucNumTempEntErr=0;
              }
              //每隔60次(大约1分钟)，如果该情况继续存在，报相关故障
              usQ++;
              if(usQ>=60)
                  usQ=0;
              //清空标志  驱动侧统计的次数达到后，这部分只执行一次(需要注释掉这里，传感器的好坏有驱动进行确认，否则影响能源平台的判断)
              //THSensor.ubTempEntErr=FALSE;
        }
        
        /********************************************11-环境湿度异常********************************************/
        
        if(THSensor.ubHumEntErr)//环境湿度异常
        {
          //1.停止微波电源
          SldRelay.WavePowerOff();
          //2.报故障
            if(usR==0)
            {
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECHUMENTERR<<8 | hmiECFAULT1)   ); 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
               
                  //对故障统计次数清零
                  THSensor.ucNumHumEntErr=0;
              }
              //每隔60次(大约1分钟)，如果该情况继续存在，报相关故障
              usR++;
              if(usR>=60)
                  usR=0;
              //清空标志  驱动侧统计的次数达到后，这部分只执行一次(需要注释掉这里，传感器的好坏有驱动进行确认，否则影响能源平台的判断)
              //THSensor.ubHumEntErr=FALSE;
        }
        
        /********************************************12-环境温度警告********************************************/
        
        if(THSensor.ubTempEntAlarm)//环境温度警告
        {
            if(usS==0)
            {
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECTEMPENTALARM<<8 | hmiECALARM4)   ); 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
                  //对故障统计次数清零
                  THSensor.ucNumTempEntAlarm=0;
              }
              //每隔300次(大约5分钟)，如果该情况继续存在，报相关故障
              usS++;
              if(usS>=300)
                  usS=0;
              //清空标志  驱动侧统计的次数达到后，这部分只执行一次(需要注释掉这里，传感器的好坏有驱动进行确认，否则影响能源平台的判断)
              //THSensor.ubTempEntAlarm=FALSE;
        }
        
        /********************************************13-环境湿度警告********************************************/
        
        if(THSensor.ubHumEntAlarm)//环境湿度警告
        {
            if(usT==0)
            {
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECHUMENTALARM<<8 | hmiECALARM4)   ); 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
               
                  //对故障统计次数清零
                  THSensor.ucNumHumEntAlarm=0;
              }
              //每隔300次(大约5分钟)，如果该情况继续存在，报相关故障
              usT++;
              if(usT>=300)
                  usT=0;
              //清空标志  驱动侧统计的次数达到后，这部分只执行一次(需要注释掉这里，传感器的好坏有驱动进行确认，否则影响能源平台的判断)
              //THSensor.ubHumEntAlarm=FALSE;
        }
        /********************************************14-低压气源异常********************************************/
        
        if(AirPress.ubNGTreat&&AirPress.ubErr )//外部中断有一次异常触发加上AirPresChk确认确实异常
        {
            //NGTreat只在外部中断里面置TRUE了一次，故这里报故障只报一次
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C, (uint16_t)(hmiECPRESSNG<<8 | hmiECFAULT0)  );    //低压气源异常 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
               
            AirPress.ubNGTreat=FALSE;
        }
        
        
        /********************************************15-风机异常********************************************/
        
        if(FanExhaust.ubExhaustErrTreat&&FanExhaust.ubErr )//外部中断有一次异常触发加上FanExhaustChk确认确实异常
        {
            //FEErrTreat只在外部中断里面置TRUE了一次，故这里报故障只报一次
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C, (uint16_t)(hmiECFANERR<<8 | hmiECALARM4)  );    //风机异常 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);


                  
               //需要增加 关闭风扇电源 2024.03.08 ，关掉风机后不会再重复报故障，故不需要报多次
               FanExhaust.ExhaustOff();
               FanExhaust.ubExhaustErrTreat=FALSE;
               
        }
        /********************************************16-压力传感器相对零点异常********************************************/
        
        if(TPSensor.ubPressSensorZeroErr)
        {
          //1.停止微波电源
          SldRelay.WavePowerOff();
          //2.关闭预加压阀
            CylPreChg.PreChargeOff();
          //3.报故障
            if(usU==0)
            {
               
               
               //获取互斥信号量，无限等待
               xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
               if(xResult2==pdTRUE)
                   HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRESSSENSORZEROERR<<8 | hmiECFAULT0)   ); 
               //释放互斥信号量
               xResult2=xSemaphoreGive(MutexSendArrHandle);
               
               
            }
            usU++;
            if(usU>=30) //间隔30次（半分钟），如果仍然异常，继续报故障
                usU=0;
        }
        


        /**************************************************************************************************************/
        //打印debug信息
        Log_printf(TMPry.ubLogFun,"---------------------%d-------------------------%d\r\n",TMPry.ucAliveCnt,TMPry.ubAliveHeat);
        Log_printf(TMPry.ubLogFun,"Temperature : %3.2f | %3.2f | (%1.3f)\r\n",TPSensor.fTempLiq,TPSensor.fTempLiq2,TPSensor.fTempVolLiq);
        Log_printf(TMPry.ubLogFun,"Pressure : %2.2f | %2.2f(%1.3f) | %2.2f | %1.2f\r\n",\
                TPSensor.fPress,TPSensor.fPress2,TPSensor.fPressVol,TPSensor.fPress3,TPSensor.fPress2SensorZero);
        Log_printf(TMPry.ubLogFun,"Cooling : %d(%1.2f)\r\n",FlowSensor.ucFlowRate,(float)(FlowSensor.ucFlowRateValue/floFRC));
        Log_printf(TMPry.ubLogFun,"T-Mag : %3.2f | (%1.3f)\r\n",TPSensor.fTempMag,TPSensor.fTempVolMag);
        Log_printf(TMPry.ubLogFun,"T-Ent : %3.2f \r\n",THSensor.fTempEnt);
        Log_printf(TMPry.ubLogFun,"H-Ent : %3d \r\n",THSensor.ucHumEnt);
        Log_printf(TMPry.ubLogFun,"Discharge process : Done---%d | CylDrain.ubErrPrs---%d | CylDrain.ubAlarmPrs---%d | CylDrain.ubEnAlarmPrs---%d\r\n",\
                CylDrain.ubDone,CylDrain.ubErrPrs,CylDrain.ubAlarmPrs,CylDrain.ubEnAlarmPrs);
        //增加能源平台的状态输出 20240427
        Log_printf(TMPry.ubLogFun,"EnergyPlatform : !EmStop.ubErr---%d | !AirPress.ubErr---%d | AirPress.ubValve---%d | !FlowSensor.ubErr---%d \r\n",\
                    !EmStop.ubErr,!AirPress.ubErr,AirPress.ubValve,!FlowSensor.ubErr);
        Log_printf(TMPry.ubLogFun,"EnergyPlatform : !TPSensor.ubTempSensorErr---%d | !TPSensor.ubPressSensorErr---%d | !TPSensor.ubTempMagErr---%d | !TPSensor.ubTempMcuErr---%d \r\n",\
                    !TPSensor.ubTempSensorErr,!TPSensor.ubPressSensorErr,!TPSensor.ubTempMagErr,!TPSensor.ubTempMcuErr);
        Log_printf(TMPry.ubLogFun,"EnergyPlatform : !THSensor.ubTempEntErr---%d | !THSensor.ubHumEntErr---%d | !TPSensor.ubPressSensorZeroErr---%d\r\n",\
                    !THSensor.ubTempEntErr,!THSensor.ubHumEntErr,!TPSensor.ubPressSensorZeroErr);


        //增加闭合位置的状态输出20240427
        Log_printf(TMPry.ubLogFun,"ClosePosition : CylRotate_NoErr_InOk---%d | CylLift_NoErr_InOk---%d | CylClamp_NoErr_OutOk---%d | CylLock_NoErr_InOk---%d\r\n",\
            (CylRotate.ucErr==0&&CylRotate.ubInOk),(CylLift.ucErr==0&&CylLift.ubInOk),(CylClamp.ucErr==0&&CylClamp.ubOutOk),(CylLock.ucErr==0&&CylLock.ubInOk));
        Log_printf(TMPry.ubLogFun,"ClosePosition : CylDrain_NoErr_CloseOk---%d | CylDoor_NoErr---%d\r\n",\
            (CylDrain.ucErr==0&&CylDrain.ubCloseOk),CylDoor.ucErr==0);


        //增加预加压是否完成状态输出 20240722
        Log_printf(TMPry.ubLogFun,"PreCharge : Done---%d\r\n",CylPreChg.ubDone);

        //增加初始位置的状态输出20240722
        Log_printf(TMPry.ubLogFun,"OriginPosition : CylRotate_NoErr_OutOk---%d | CylLift_NoErr_OutOk---%d | CylClamp_NoErr_InOk---%d | CylLock_NoErr_OutOk---%d\r\n",\
            (CylRotate.ucErr==0&&CylRotate.ubOutOk),(CylLift.ucErr==0&&CylLift.ubOutOk),(CylClamp.ucErr==0&&CylClamp.ubInOk),(CylLock.ucErr==0&&CylLock.ubOutOk));
        Log_printf(TMPry.ubLogFun,"OriginPosition : CylDrain_NoErr---%d | CylDoor_NoErr_OutOk---%d\r\n",\
            (CylDrain.ucErr==0),(CylDoor.ucErr==0&&CylDoor.ubOutOk));


        //增加可加压位置的状态输出20240722
        Log_printf(TMPry.ubLogFun,"ChgPosition : %d | CylRotate_NoErr_InOk---%d | CylLift_NoErr_InOk---%d | CylClamp_NoErr_OutOk---%d | CylLock_NoErr_InOk---%d\r\n",\
            CylPreChg.ubEnChg,(CylRotate.ucErr==0&&CylRotate.ubInOk),(CylLift.ucErr==0&&CylLift.ubInOk),(CylClamp.ucErr==0&&CylClamp.ubOutOk),(CylLock.ucErr==0&&CylLock.ubInOk));
        Log_printf(TMPry.ubLogFun,"ChgPosition : %d | CylDrain_NoErr---%d | CylDoor_NoErr---%d\r\n",\
            CylPreChg.ubEnChg,(CylDrain.ucErr==0),(CylDoor.ucErr==0));




        //增加关门区域异物检查
        Log_printf(TMPry.ubLogFun,"InfraredSensor : !ISensor.ubErr---%d\r\n",!ISensor.ubErr);
        //预加压阀状态
        Log_printf(TMPry.ubLogFun,"PreCharge Valve : CylPreChg.ubOpenOk---%d | CylPreChg.ubCloseOk---%d\r\n",CylPreChg.ubOpenOk,CylPreChg.ubCloseOk);
        osDelay(10); 
        //设置事件标志
        xEventGroupSetBits(MyEvent01Handle,BIT_TPMTASK02_EVENT);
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
void HEAT_TASK(void const * argument)
{
  /* USER CODE BEGIN HEAT_TASK */
    uint16_t usV=0;//用于报加热过程中舱门被打开
    //可持续加热标志,用于多段加热的时候给 加热时间限制 清零的标志
//    ubool_t ucTmpHeating=FALSE;
//     统一初始化
//    //磁控管初始化
//    Magnetron.Init();
    

        BaseType_t xResult,xResult2;
      /* Infinite loop */
      for(;;)
      {

          //获取采集温压数据信号量，无限等待
          xResult=xSemaphoreTake(tpmBinarySemHandle,portMAX_DELAY);
          //赋值当前压力
          CylPreChg.fCurPress=TPSensor.fPress2;
          //赋值给当前加热流程
          Magnetron.fCurTemp=TPSensor.fTempLiq2;
          Magnetron.fCurPress=TPSensor.fPress2;
          
         
          if(xResult==pdTRUE&&Magnetron.ucMRun==1&&!EmStop.ubErr)        //获取信号量且磁控管加热模式为：加热（需要检查温升速率）
          {
              /*****************************************1-接收到开始加热指令：这部分代码只执行一次******************************************************/
              if(Magnetron.ubHeatOnTreat)
              {
                  
                  if(TMPry.EnHeating())   //如果具备加热条件
                  {
                      //启动微波电源
                      SldRelay.WavePowerOn();                                                           //开始加热之前先打开微波电源
                      //如果持续加热标志为FALSE（意思是首次发送加热指令，这里需要排除爬坡模式多段升温重复发送加热指令）
                      if(!Magnetron.ubEnFlag)
                      {
                        Timer6.ulPrs_Heat_Timer=0;                                                        //开始加热之前对定时器进行清零
                        Log_printf(TMPry.ubLogFun,"Timer of heating time is reseted:%d\r\n",Timer6.ulPrs_Heat_Timer);
                      }
                      //给持续加热标志置1
                      Magnetron.ubEnFlag=TRUE;
                      
                      
                      //获取互斥信号量，无限等待
                      xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                      if(xResult2==pdTRUE)
                          HMI.SendArr(hmiHEATONBIT1,0x0B,0x0000);                                           //开始加热执行成功
                      //释放互斥信号量
                      xResult2=xSemaphoreGive(MutexSendArrHandle);
                      
                      
                      Magnetron.ubHeatOnTreat=FALSE;
                  }
                  else //如果不具备加热条件
                  {
                    
                      
                      //获取互斥信号量，无限等待
                      xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                      if(xResult2==pdTRUE)
                          HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECHEATON<<8 | hmiECFAULT2)   );   //不具备加热条件
                      //释放互斥信号量
                      xResult2=xSemaphoreGive(MutexSendArrHandle);
                      
                      
                      //修改磁控管加热模式为：停止加热
                      Magnetron.ucMRun=0;
                      //持续加热标志0，用于多段加热的时候给 加热时间限制 清零的标志
                      Magnetron.ubEnFlag=FALSE;
                      
                      Magnetron.ubHeatOnTreat=FALSE;
                      continue;                                                                         //终止本次循环
                  }
                  

              }
              /*****************************************1-接收到开始加热指令后对标志进行置位：这部分代码只执行一次******************/
              
              /*****************************************2-持续加热PID，不断的运行，进行PID调节**************************************/

              if((TMPry.EnHeating()&&Magnetron.ubEnFlag)&&TMPry.ubAliveHeat) //持续加热条件：满足加热条件且可以持续加热,且上位机状态加热标志ok(20250327增加上位机喂狗功能)
              {
                  
                  //****************************20250327增加上位机喂狗功能*****************************************
                  if(TMPry.ucAliveCnt>0)
                  {
                      TMPry.ucAliveCnt--;       //上位机状态计数器大于零,进行减一操作
//                      Log_printf(TMPry.ubLogFun,"-------%d-------%d\r\n",TMPry.ucAliveCnt,TMPry.ubAliveHeat);
                  }
                  else
                  {
                      TMPry.ubAliveHeat=FALSE;  //上位机状态加热标志清零
                  }

                  //****************************20250327增加上位机喂狗功能*****************************************
                  
                  
                  
                  Magnetron.HeatOn();
                  Log_printf(TMPry.ubLogFun,"Timer of heating:%d s ---Setting:%d s ---Times:%d\r\n",(uint16_t)(Timer6.ulPrs_Heat_Timer/TIMER_1s),Magnetron.usHeatTimeLimitPara*60,Magnetron.usHTime);
              }
              else
              {
                      //获取互斥信号量，无限等待
                      xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                      if(xResult2==pdTRUE)
                          HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECHEATON<<8 | hmiECFAULT2)   );   //不具备加热条件
                      //释放互斥信号量
                      xResult2=xSemaphoreGive(MutexSendArrHandle);
                      
                      //修改磁控管加热模式为：停止加热，不运行第二次
                      Magnetron.ucMRun=0;
                      //持续加热标志0，用于多段加热的时候给 加热时间限制 清零的标志
                      Magnetron.ubEnFlag=FALSE;
                      
                      
              }
              /********************************************a-如果存在温升速率异常 且 启用升温检测  功能，报故障********************************************/
              
              if(Magnetron.ubTempUpErr && Magnetron.ubHeatTempChkFun)
              {
                  
                  //获取互斥信号量，无限等待
                  xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                  if(xResult2==pdTRUE)
                      HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECHEATRATE<<8 | hmiECFAULT1)   );
                  //释放互斥信号量
                  xResult2=xSemaphoreGive(MutexSendArrHandle);
                      //修改磁控管加热模式为：停止加热，不运行第二次
                      Magnetron.ucMRun=0;
                      //持续加热标志0
                      Magnetron.ubEnFlag=FALSE;
                  //清空标志
                  Magnetron.ubTempUpErr=FALSE;
              }
              /********************************************b-如果存在压力异常 且 启用压力检测  功能，报故障********************************************/
              
              if(Magnetron.ubPressUpErr && Magnetron.ubPressChkFun)
              {
                  
                  //获取互斥信号量，无限等待
                  xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                  if(xResult2==pdTRUE)
                      HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRESSRATE<<8 | hmiECFAULT1)   );
                      //释放互斥信号量
                  xResult2=xSemaphoreGive(MutexSendArrHandle);
                      //修改磁控管加热模式为：停止加热，不运行第二次
                      Magnetron.ucMRun=0;
                      //持续加热标志0
                      Magnetron.ubEnFlag=FALSE;

                  Magnetron.ubPressUpErr=FALSE;
              }
              
              /********************************************c-加热过程中，如果闭合位置检测FALSE********************************************/
              
              if(!TMPry.ClosePosChk())
              {
                      //1.停止微波电源
                      SldRelay.WavePowerOff();
                      //2.报故障
                  
                      //0x01故障，停止运行跳转复位（不会执行第二次）
                      //获取互斥信号量，无限等待
                      xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                      if(xResult2==pdTRUE)
                          HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECCLOSEPOSCHKERR<<8 | hmiECFAULT1)   );
                      //释放互斥信号量
                      xResult2=xSemaphoreGive(MutexSendArrHandle);
                      
                      //修改磁控管加热模式为：停止加热，不运行第二次
                      Magnetron.ucMRun=0;
                      //持续加热标志0，用于多段加热的时候给 加热时间限制 清零的标志
                      Magnetron.ubEnFlag=FALSE;
              }
              

            /********************************************e-加热过程中舱门是否被打开********************************************/
              
              if(!CylDoor.ubInOk)              //关门位置传感器FALSE
              {
                  if(usV==0)
                  {
                      //0x04警告，不弹窗，不停止运行（会重复执行，使用临时变量k来做间断处理）
                      
                      //获取互斥信号量，无限等待
                      xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                      if(xResult2==pdTRUE)
                          HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDOOROPENED<<8 | hmiECALARM4)   );
                      //释放互斥信号量
                      xResult2=xSemaphoreGive(MutexSendArrHandle);
 
                  }
                      //每隔1800次(大约半小时)，如果该情况继续存在，报相关故障
                  usV++;
                  if(usV>=1800)
                      usV=0;
              }
              
              
            /********************************************f-加热过程中判断总加热时间是否超时********************************************/
              if(Timer6.ulPrs_Heat_Timer >= Magnetron.usHeatTimeLimitPara*TIMER_1min) //当加热定时器时间超过限定值(限定值单位为分钟)
              {
                      //1.停止微波电源
                      SldRelay.WavePowerOff();
                      
                      //2.报故障停止加热
                      //0x01故障，停止运行跳转复位,不弹窗（不会执行第二次）
                      Log_printf(TMPry.ubLogFun,"Heatting time over---setting:%d---value:%d\r\n",Magnetron.usHeatTimeLimitPara,(uint16_t)(Timer6.ulPrs_Heat_Timer/TIMER_1min));
                      //获取互斥信号量，无限等待
                      xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                      if(xResult2==pdTRUE)
                          HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECHEATTIMEOVER<<8 | hmiECFAULT1)   ); 
                      //释放互斥信号量
                      xResult2=xSemaphoreGive(MutexSendArrHandle);
              
                      //修改磁控管加热模式为：停止加热，不运行第二次
                      Magnetron.ucMRun=0;
                      //持续加热标志0，用于多段加热的时候给 加热时间限制 清零的标志
                      Magnetron.ubEnFlag=FALSE;
              }
             /*****************************************2-持续加热PID，不断的运行，进行PID调节**************************************/

          }
          else if(xResult==pdTRUE&&Magnetron.ucMRun==2&&!EmStop.ubErr)  //获取信号量且磁控管可加热模式为：暂停加热
          {
              //停止微波电源
              SldRelay.WavePowerOff();
              //暂停加热
               Magnetron.HeatPause();

          }
          else if(xResult==pdTRUE&&Magnetron.ucMRun==0&&!EmStop.ubErr)  //获取信号量且磁控管可加热模式为：停止加热（需要检查冷却速率）
          {
              //停止微波电源
              SldRelay.WavePowerOff();
              //关闭加热
              Magnetron.HeatOff();
              //停止加热，就是上位机的冷却流程
              
              
              
              //如果存在冷却速率异常 且 启用冷却检测 功能，报故障
              if(Magnetron.ubTempDownErr && Magnetron.ubCoolTempChkFun)
              {

                  //获取互斥信号量，无限等待
                  xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                  if(xResult2==pdTRUE)
                      HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECCOOLRATE<<8 | hmiECFAULT1)   );    //冷却速率异常
                  //释放互斥信号量
                  xResult2=xSemaphoreGive(MutexSendArrHandle);
                  
                  
                  //清空标志
                  Magnetron.ubTempDownErr=FALSE;
                  //持续加热标志0，用于多段加热的时候给 加热时间限制 清零的标志
                  Magnetron.ubEnFlag=FALSE;
              }

          }

          osDelay(10);
          //设置事件标志
          xEventGroupSetBits(MyEvent01Handle,BIT_HEATTASK04_EVENT);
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
void STA_TASK(void const * argument)
{
  /* USER CODE BEGIN STA_TASK */
//   BaseType_t xResult2;
//    uint16_t usL=0,usO=0;
  /* Infinite loop */
  for(;;)
  {

//   //3-获取任务通知(间隔1000ms软件定时器MyTimer_STA会发送一次任务通知
    ulTaskNotifyTake(pdTRUE,portMAX_DELAY);//第一各参数设置为pdTRUE时，其作用与二值信号量是一样的
    TMPry.Update();                     //刷新
    osDelay(10);
    //设置事件标志
    xEventGroupSetBits(MyEvent01Handle,BIT_STATASK05_EVENT);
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
void LIGHT_TASK(void const * argument)
{
  /* USER CODE BEGIN LIGHT_TASK */
    
    BaseType_t xResult2;
  /* Infinite loop */
  for(;;)
  {

        switch(LightLed.ucColor)
        {
            case 0:
                   
                   LightLed.RGB(255,0,0); //红色故障
                   if(LightLed.ubRedTreat)
                   {
                       //获取互斥信号量，无限等待
                       xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                       if(xResult2==pdTRUE)
                           HMI.SendArr(hmiLEDREDBIT1,0x0B,0x0000);    //SIZE 11（0x0B）个字节,DATA 0x00 成功
                       //释放互斥信号量
                       xResult2=xSemaphoreGive(MutexSendArrHandle);
                       
                       
                       LightLed.ubRedTreat=FALSE;
                   }

            break;
            case 1:
                   
                   LightLed.RGB(0,128,0);//绿色运行
                   if(LightLed.ubGreenTreat)
                   {
                       

                       //获取互斥信号量，无限等待
                       xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                       if(xResult2==pdTRUE)
                           HMI.SendArr(hmiLEDGREENBIT1,0x0B,0x0000);    //SIZE 11（0x0B）个字节,DATA 0x00 成功
                       //释放互斥信号量
                       xResult2=xSemaphoreGive(MutexSendArrHandle);

                       LightLed.ubGreenTreat=FALSE;
                   }

            break;

            default:
                   
                   LightLed.RGB(0,0,255);//蓝色待机

                   if(LightLed.ubBlueTreat)
                   {

                       //获取互斥信号量，无限等待
                       xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                       if(xResult2==pdTRUE)
                           HMI.SendArr(hmiLEDBLUEBIT1,0x0B,0x0000);    //SIZE 11（0x0B）个字节,DATA 0x00 成功
                       //释放互斥信号量
                       xResult2=xSemaphoreGive(MutexSendArrHandle);
                       
                       
                       LightLed.ubBlueTreat=FALSE;
                   }

            break;
                   
        }

        osDelay(3000);
        //设置事件标志
        xEventGroupSetBits(MyEvent01Handle,BIT_LIGHTTASK10_EVENT);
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
void EMSTOP_TASK(void const * argument)
{
  /* USER CODE BEGIN EMSTOP_TASK */
    BaseType_t xResult2;
  /* Infinite loop */
  for(;;)
  { 

      if(EmStop.ubErr)            //急停开关被按下
      {
          //1-急停按钮被按下后需要关闭微波电源
          SldRelay.WavePowerOff();
          //2-急停按钮被按下后需要关闭低压气源
          AirPress.AirPressOff();
          //3-报故障
          if(EmStop.ubDownTreat)  //急停开关被按下的消息待处理(只在外部中断里置位一次)
          {
              //通知上位机
              
              
              //获取互斥信号量，无限等待
              xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
              if(xResult2==pdTRUE)
                  HMI.SendArr(hmiPOSTALARMBIT1,0x0C, (uint16_t)(hmiECEMBTNDOWN<<8 | hmiECFAULT0)  );    //急停按钮被按下故障
              //释放互斥信号量
              xResult2=xSemaphoreGive(MutexSendArrHandle);
              
              
              //标记数据已被处理
              EmStop.ubDownTreat=FALSE;
          }
      }
      else                      //急停开关被恢复且消息待处理(只在外部中断里置位一次)
      {

          if(EmStop.ubUpTreat)   //急停开关被恢复的消息待处理(只在外部中断里置位一次)
          {
              //通知上位机
              
              
              //获取互斥信号量，无限等待
              xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
              if(xResult2==pdTRUE)
                  HMI.SendArr(hmiPOSTALARMBIT1,0x0C, (uint16_t)(hmiECEMBTNUP<<8 | hmiECALARM4)  );    //急停按钮被恢复警告
              //释放互斥信号量
              xResult2=xSemaphoreGive(MutexSendArrHandle);
              
              
              //标记数据已被处理
              EmStop.ubUpTreat=FALSE;
          }
      }
      
    osDelay(500);
    //设置事件标志
    xEventGroupSetBits(MyEvent01Handle,BIT_EMSTOPTASK01_EVENT);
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
void FTH_TASK(void const * argument)
{
  /* USER CODE BEGIN FTH_TASK */
    
  /* Infinite loop */
  for(;;)
  {

    //3-获取任务通知(间隔3000ms软件定时器MyTimer_FTH会发送一次任务通知即间隔3000ms测量一次冷却水流量及温湿度)
    ulTaskNotifyTake(pdTRUE,portMAX_DELAY);//第一各参数设置为pdTRUE时，其作用与二值信号量是一样的
    //3.水流量检测 
    FlowSensor.FlowChk();

    //4.环境温湿度检测
    THSensor.Measure_PeriodMode();
    //打印传感器-电磁阀信息
   // TMPry.SVChk();
    osDelay(10);
    //设置事件标志
    xEventGroupSetBits(MyEvent01Handle,BIT_FTHTASK06_EVENT);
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
void MOVE_TASK(void const * argument)
{
  /* USER CODE BEGIN MOVE_TASK */
    uint16_t ucK;
   BaseType_t xResult2;
  /* Infinite loop */
  for(;;)
  {

        //0x20 转开罐盖
        if(CylRotate.ubDivTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylRotate.Diversion())
            {
                if(CylRotate.ucErr==0)
                {
                    //转开指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiDIVERSIONBIT1,0x0B,0x0000);
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylRotate.ucErr==2)
                {
                    //转开罐盖故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDIVERSION<<8 | hmiECFAULT1)   );
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备转开罐盖条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDIVERSION<<8 | hmiECFAULT2)   );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }

            
            CylRotate.ubDivTreat=FALSE;

        }

          
        //0x21 归中罐盖 
        if(CylRotate.ubRegTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylRotate.Regress())
            {
                if(CylRotate.ucErr==0)
                {
                    //归中指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiREGRESSBIT1,0x0B,0x0000);
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylRotate.ucErr==1)
                {
                    //归中罐盖故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECREGRESS<<8 | hmiECFAULT1)   );
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备归中罐盖条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECREGRESS<<8 | hmiECFAULT2)   );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            CylRotate.ubRegTreat=FALSE;
        }

                
                
        //0x22 提升罐盖
        if(CylLift.ubUpTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylLift.Up())
            {
                if(CylLift.ucErr==0)
                {
                    //提升指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiLIFTUPBIT1,0x0B,0x0000);
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylLift.ucErr==2)
                {
                    //提升罐盖故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECLIFTUP<<8 | hmiECFAULT1)   );
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备提升罐盖条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECLIFTUP<<8 | hmiECFAULT2)   );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }


            CylLift.ubUpTreat=FALSE;
        }
          
                
                
        //0x23下降罐盖
        if(CylLift.ubDownTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylLift.Down())
            {
                if(CylLift.ucErr==0)
                {
                    //下降指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPUTDOWNBIT1,0x0B,0x0000);
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylLift.ucErr==1)
                {
                    //下降罐盖故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPUTDOWN<<8 | hmiECFAULT1)   );
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备下降罐盖条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPUTDOWN<<8 | hmiECFAULT2)   );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            
            CylLift.ubDownTreat=FALSE;
        }
                
        //0x24 松开罐盖
        if(CylClamp.ubReleaseTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylClamp.Release())                           //指令成功被执行
            {
                if(CylClamp.ucErr==0)
                {
                    //松开指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiRELEASEBIT1,0x0B,0x0000);
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }
                else if(CylClamp.ucErr==1)
                {
                    //松开罐盖故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECRELEASE<<8 | hmiECFAULT1)   ); 
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备松开罐盖条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECRELEASE<<8 | hmiECFAULT2)   );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            CylClamp.ubReleaseTreat=FALSE;
        }

                
        //0x25 夹紧罐盖
        if(CylClamp.ubClampTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylClamp.Clamp())
            {
                if(CylClamp.ucErr==0)
                {
                    //夹紧指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiCLAMPBIT1,0x0B,0x0000);
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylClamp.ucErr==2)
                {
                    //夹紧罐盖故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECCLAMP<<8 | hmiECFAULT1)   );
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备夹紧罐盖条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECCLAMP<<8 | hmiECFAULT2)   );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            
            CylClamp.ubClampTreat=FALSE;
        }

                
        //0x26 上锁
        if(CylLock.ubLockTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylLock.Lock())                              //指令成功被执行
            {
                if(CylLock.ucErr==0)
                {
                    //指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiLOCKBIT1,0x0B,0x0000);
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }
                else if(CylLock.ucErr==1)
                {
                    //上锁故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECLOCK<<8 | hmiECFAULT1)   );
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备上锁条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECLOCK<<8 | hmiECFAULT2)   );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            CylLock.ubLockTreat=FALSE;
        }

                
        //0x27 解锁
        if(CylLock.ubUnlockTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylLock.Unlock())
            {
                if(CylLock.ucErr==0)
                {
                    //指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiUNLOCKBIT1,0x0B,0x0000);    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylLock.ucErr==2)
                {
                    //解锁故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECUNLOCK<<8 | hmiECFAULT1)   );    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备解锁条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECUNLOCK<<8 | hmiECFAULT2)   );    
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            
            CylLock.ubUnlockTreat=FALSE;
        }

                
        //0x28 开门
        if(CylDoor.ubOpenTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylDoor.Open())                              //指令成功被执行
            {
                if(CylDoor.ucErr==0)
                {
                    //指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiOPENBIT1,0x0B,0x0000);    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylDoor.ucErr==2)
                {
                    //开门故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDOOROPEN<<8 | hmiECFAULT1)   );    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备开门条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDOOROPEN<<8 | hmiECFAULT2)   );    
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            
            CylDoor.ubOpenTreat=FALSE;
        }

                
        //0x29 关门
        if(CylDoor.ubCloseTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            
            //1-判断检测区域是否有异物
            if(ISensor.ubErr)
            {
                //通知上位机:舱门检测区域有异物
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C, (uint16_t)(hmiECINFRAREDDET<<8 | hmiECFAULT0)  );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            //2-执行关舱门指令
            if(CylDoor.Close())                              //指令成功被执行
            {
                if(CylDoor.ucErr==0)
                {
                    //指令成功被执行
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiCLOSEBIT1,0x0B,0x0000);    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylDoor.ucErr==1)
                {
                    //关门故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDOORCLOSE<<8 | hmiECFAULT1)   );    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备关门条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDOORCLOSE<<8 | hmiECFAULT2)   );    
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            //执行了关舱门指令时会检查
            CylDoor.ubCloseTreat=FALSE;
        }

                
        //0x2A   打开取罐
        if(TnkBlow.ubBlowOnTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            
            if(TnkBlow.BlowOn())
            {
                //指令成功被执行
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiBLOWONBIT1,0x0B,0x0000);    
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            else
            {
                //不具备取罐条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECBLOW<<8 | hmiECFAULT2)   );    
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            
            TnkBlow.ubBlowOnTreat=FALSE;
        }
          
                
        //0x2B  关闭取罐
        if(TnkBlow.ubBlowOffTreat)
        {
            //随时都可以关闭取罐，故不需要刷新
             TnkBlow.BlowOff();
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiBLOWOFFBIT1,0x0B,0x0000);    
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TnkBlow.ubBlowOffTreat=FALSE;
        }
          
                
        //0x2C 打开泄压阀
        if(CylDrain.ubDisChargeOnTreat)
        {
            Log_printf(TMPry.ubLogFun,"a-In Openning DisCharge section.\r\n");
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            
            if(CylDrain.DisChargeOn())
            {
                if(CylDrain.ucErr==0)
                {
                    //指令成功被执行
                    Log_printf(TMPry.ubLogFun,"b-Open DisCharge Successfully!\r\n");
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiDISCHARGEONBIT1,0x0B,0x0000);    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylDrain.ucErr==1)
                {
                    //打开泄压阀故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDISCHARGE<<8 | hmiECFAULT1)   );    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                //不具备泄压条件
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDISCHARGE<<8 | hmiECFAULT2)   );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }


         CylDrain.ubDisChargeOnTreat=FALSE;                                  //打开泄压阀指令 已经被处理过了
        }
          
                
        //0x2D 关闭泄压阀
                
        if(CylDrain.ubDisChargeOffTreat)
        {
            Log_printf(TMPry.ubLogFun,"04-In Closing DisCharge section.\r\n");
            //每次指令执行之前刷新一下状态
            TMPry.Update();
          
            if(CylDrain.DisChargeOff())
            {
                if(CylDrain.ucErr==0)
                {
                    //指令成功被执行
                    Log_printf(TMPry.ubLogFun,"05-Close DisCharge Successfully!\r\n");
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiDISCHARGEOFFBIT1,0x0B,0x0000);    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

                else if(CylDrain.ucErr==2)
                {
                    //关闭泄压阀故障
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRESERVE<<8 | hmiECFAULT1)   );    
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            
            }
            else
            {
                //不具备保压条件
                    
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRESERVE<<8 | hmiECFAULT2)   );
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }


          CylDrain.ubDisChargeOffTreat=FALSE;                                //关闭泄压阀指令 已经被执行过了

        }
        
        //0x53 预加压超时时间设定
        if(CylPreChg.ubPreChargePrsTimeOutTreat)              //预加压流程超时时间设定指令 需要处理
        {
            Log_printf(TMPry.ubLogFun,"PreCharge Timeout setting be changed:%d\r\n",CylPreChg.usTimeOut);
            /*********以下需要添加EEPROM存储的代码**************/
            AT24.Write_Multi_Bytes(pubPRECHARGETIMEOUT_ADDR,(uint32_t)CylPreChg.usTimeOut,4);
          
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiPRECHARGEPRSTIMEOUTBIT1,0x0B,0x0000);
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            CylPreChg.ubPreChargePrsTimeOutTreat=FALSE;       //预加压流程超时时间设定指令 已经处理过了

        }
        
        //0x54 预加压流程清洗时间参数设定
        if(CylPreChg.ubPreChargePrsTimeClearTreat)
        {
            Log_printf(TMPry.ubLogFun,"PreCharge Process for Clean of Times setting be changed:%d\r\n",CylPreChg.ucTimeClear);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubPRECHARGEPRSTIMECLEAR_ADDR,(uint32_t)CylPreChg.ucTimeClear,4);
              
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiPRECHARGEPRSTIMECLEARBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            CylPreChg.ubPreChargePrsTimeClearTreat=FALSE;                //预加压流程清洗参数设定  已经被处理过了

        }

        //0x55 冷却流量上限设定
        if(FlowSensor.ubCoolingHLTreat)
        {
            Log_printf(TMPry.ubLogFun,"Cooling High Lever Limit be changed:%d\r\n",FlowSensor.ucCoolingHL);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubCOOLINGHL_ADDR,(uint32_t)FlowSensor.ucCoolingHL,4);
              
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiCOOLINGHLBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            FlowSensor.ubCoolingHLTreat=FALSE;                //冷却流量上限设定  已经被处理过了

        }
        
        
        //0x56 冷却流量下限设定
        if(FlowSensor.ubCoolingLLTreat)
        {
            Log_printf(TMPry.ubLogFun,"Cooling Low Lever Limit be changed:%d\r\n",FlowSensor.ucCoolingLL);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubCOOLINGLL_ADDR,(uint32_t)FlowSensor.ucCoolingLL,4);
              
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiCOOLINGLLBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            FlowSensor.ubCoolingLLTreat=FALSE;                //冷却流量下限设定  已经被处理过了

        }
        
        //0x57 泄压流程超时时间设定
        if(CylDrain.ubDisChargePrsTimeOutTreat)
        {
            Log_printf(TMPry.ubLogFun,"DisCharge Timeout setting be changed:%d\r\n",CylDrain.usTimeOut);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubDISCHARGETIMEOUT_ADDR,(uint32_t)CylDrain.usTimeOut,4);
              
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiDISCHARGEPRSTIMEOUTBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            
         CylDrain.ubDisChargePrsTimeOutTreat=FALSE;                //泄压流程超时时间设置指令  已经被处理过了

        }
        
        // 0x58 泄压流程延时时间设定
        if(CylDrain.ubDisChargePrsDelayTreat)
        {
            Log_printf(TMPry.ubLogFun,"DisCharge Process delay setting be changed:%d\r\n",CylDrain.usTimeDelay);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubDISCHARGEPRSDELAY_ADDR,(uint32_t)CylDrain.usTimeDelay,4);
              
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiDISCHARGEPRSDELAYBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            CylDrain.ubDisChargePrsDelayTreat=FALSE;                //泄压流程延时时间设定  已经被处理过了

        }
        
        
        //0x71 打开位置互锁指令
        if(TMPry.ubCrossChkOnTreat)
        {
            //开启CrossCheckFunction
            TMPry.ubCrossChkFun=TRUE;
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiCROSSCHKONBIT1,0x0B,0x0000);
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TMPry.ubCrossChkOnTreat=FALSE;
        
        }
        
        //0x72 关闭位置互锁指令
        if(TMPry.ubCrossChkOffTreat)
        {
            //关闭CrossCheckFunction
            TMPry.ubCrossChkFun=FALSE;
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiCROSSCHKOFFBIT1,0x0B,0x0000);
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TMPry.ubCrossChkOffTreat=FALSE;
        }
        
                


              

        //0x75 仪器日期时间设定
        if(TMPry.ubDateSetTreat)
        {
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiDATESETBIT1,0x0B,0x0000);         //日期设定成功
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TMPry.ubDateSetTreat=FALSE;
        }
        
        //0x76 打印黑匣子日志
        if(TMPry.ubPrintEEPRomTreat)
        {
        
            Log_printf(TMPry.ubLogFun,"/*****************TankMax property parameter***********************/\r\n");
            Log_printf(TMPry.ubLogFun,"SN：\r\n");
            Log_printf(TMPry.ubLogFun,"Pressure origin:0x%08x\r\n",AT24.Read_Multi_Bytes(pubPRESSZERO_ADDR,4));
            Log_printf(TMPry.ubLogFun,"PreCharge Timeout setting:0x%08x\r\n",AT24.Read_Multi_Bytes(pubPRECHARGETIMEOUT_ADDR,4));
            Log_printf(TMPry.ubLogFun,"DisCharge Timeout setting:0x%08x\r\n",AT24.Read_Multi_Bytes(pubDISCHARGETIMEOUT_ADDR,4));
            Log_printf(TMPry.ubLogFun,"Temperature Max Limit:0x%08x\r\n",AT24.Read_Multi_Bytes(pubTEMPMAXLIMIT_ADDR,4));
            Log_printf(TMPry.ubLogFun,"Pressure Max Limit:0x%08x\r\n",AT24.Read_Multi_Bytes(pubPRESSMAXLIMIT_ADDR,4));
            Log_printf(TMPry.ubLogFun,"Default Temperature of reset:0x%08x\r\n",AT24.Read_Multi_Bytes(pubDEFAULTTEMPOFRESET_ADDR,4));
            Log_printf(TMPry.ubLogFun,"Temperature origin:0x%08x\r\n",AT24.Read_Multi_Bytes(pubTEMPZERO_ADDR,4));
            Log_printf(TMPry.ubLogFun,"/*****************TankMax Black Box***********************/\r\n");
            TMPry.ulTotalNumOfFaultPara=AT24.Read_Multi_Bytes(pubTOTALNUMOFFAULT_ADDR,4);
            Log_printf(TMPry.ubLogFun,"BlackBox record:%d\r\n",TMPry.ulTotalNumOfFaultPara);
            for(ucK=0;ucK<TMPry.ulTotalNumOfFaultPara;ucK++)
                Log_printf(TMPry.ubLogFun,"The %d record is %#010x-%04x\r\n",ucK+1,AT24.Read_Multi_Bytes(pubFIRSTFAULT_ADDR+ucK*6,4)&0xFFFFFFFF,AT24.Read_Multi_Bytes(pubFIRSTFAULT_ADDR+4+ucK*6,2)&0xFFFF);
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiPRTEEPROMBIT1,0x0B,0x0000);         //打印成功
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TMPry.ubPrintEEPRomTreat=FALSE;
        }
        
        // 0x77 磁控管本次工作时间
        if(Magnetron.ubMagWorkCurTimeTreat)
        {
           //先从AT24-EEPROM中读取磁控管过去总工作时间
           Magnetron.ulMagWorkTotalTime=(uint32_t)AT24.Read_Multi_Bytes(pubTOTALTIMEOFMAG_ADDR,4);
           //在把本次磁控管工作时间加上去
           Magnetron.ulMagWorkTotalTime=(uint32_t)(Magnetron.ulMagWorkTotalTime+Magnetron.ulMagWorkCurTime);
           //再把最新的磁控总工作时间写进AT24-EEPROM中取
           AT24.Write_Multi_Bytes(pubTOTALTIMEOFMAG_ADDR,Magnetron.ulMagWorkTotalTime,4);
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiMAGWORKTIMEBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            Magnetron.ubMagWorkCurTimeTreat=FALSE;
        }

              
        // 0x78 磁控管总工作时间
        if(Magnetron.ubMagWorkTotalTimeTreat)
        {
           //先从AT24-EEPROM中读取磁控管总工作时间
           Magnetron.ulMagWorkTotalTime=(uint32_t)AT24.Read_Multi_Bytes(pubTOTALTIMEOFMAG_ADDR,4);
           //提取数据
           Magnetron.ucMagWorkTotalTime_HH=(uint8_t)(   (  Magnetron.ulMagWorkTotalTime &0xFF000000  )>>24  );
           Magnetron.ucMagWorkTotalTime_H= (uint8_t)(   (  Magnetron.ulMagWorkTotalTime &0x00FF0000  )>>16  );
           Magnetron.ucMagWorkTotalTime_L= (uint8_t)(   (  Magnetron.ulMagWorkTotalTime &0x0000FF00  )>>8   );
           Magnetron.ucMagWorkTotalTime_LL=(uint8_t)    (  Magnetron.ulMagWorkTotalTime &0x000000FF  )       ;
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiMAGWORKTOTALTIMEBIT1,0x0E,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            

           Magnetron.ubMagWorkTotalTimeTreat=FALSE;
        }

              
        // 0x79 最高温度限制
        if(Magnetron.ubTempMaxLimitTreat)
        {
            Log_printf(TMPry.ubLogFun,"Temperature Max Limit be changed:%d\r\n",Magnetron.usTempMaxLimitPara);
            /******************隐藏功能：屏蔽相对压力检测*******/
            if(Magnetron.usTempMaxLimitPara==0)
            {
                //激活压力传感器超级权限
                TPSensor.ubPSSuper=TRUE;
                //重新设定最高极限温度为默认温度
                //TMPry.usTempMaxLimitPara=300;
            
            }
            else
            {
          
                /*********以下需要添加EEPROM存储的代码**************/
                  AT24.Write_Multi_Bytes(pubTEMPMAXLIMIT_ADDR,(uint32_t)Magnetron.usTempMaxLimitPara,4);
                  
                /*********以上需要添加EEPROM存储的代码**************/
            }
                
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiTEMPMAXLIMITBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);

            
         Magnetron.ubTempMaxLimitTreat=FALSE;                //最高温度限制设置指令  已经被处理过了

        }

        // 0x7A 默认复位开罐温度
        if(TMPry.ubDefTempOfResetTreat)
        {
            Log_printf(TMPry.ubLogFun,"Default Temperature Of Reset be changed:%d\r\n",(uint8_t)TMPry.fDefTempOfResetPara);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubDEFAULTTEMPOFRESET_ADDR,(uint32_t)TMPry.fDefTempOfResetPara,4);
              
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiDEFTEMPOFRESETBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TMPry.ubDefTempOfResetTreat=FALSE;                //默认复位开罐温度设置指令  已经被处理过了

        }

        // 0x7B 单次加热时间限制设定
        if(Magnetron.ubHeatTimeLimitTreat)
        {
            Log_printf(TMPry.ubLogFun,"Single Heatingtime Limit be changed:%d\r\n",Magnetron.usHeatTimeLimitPara);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubHEATTIMELIMIT_ADDR,(uint32_t)Magnetron.usHeatTimeLimitPara,4);
              
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiHEATTIMELIMITBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            Magnetron.ubHeatTimeLimitTreat=FALSE;                //单次加热时间限制设定  已经被处理过了

        }


        //0x7C 压力传感器零点参数设定
        if(TPSensor.ubPressSensorZeroParaTreat)
        {
            
            Log_printf(TMPry.ubLogFun,"Pressure Sensor Zero Parameter be changed:%2.2f\r\n",TPSensor.fPressSensorZeroPara);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubPRESSSENSORZEROPARA_ADDR,(uint32_t)(TPSensor.fPressSensorZeroPara*100),4);
              
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiPRESSSENSORZEROPARABIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TPSensor.ubPressSensorZeroParaTreat=FALSE;
        
        }

        //0x7F 打印日志功能设置
        if(TMPry.ubLogFunTreat)
        {
            
            Log_printf(TMPry.ubLogFun,"Log Function Setting be changed:%d\r\n",TMPry.ubLogFun);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubLOGFUN_ADDR,(uint32_t)(TMPry.ubLogFun),4);
              
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiLOGFUNBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TMPry.ubLogFunTreat=FALSE;
        
        }
        
        //0x15 升温检测功能设置及参数设定
        if(Magnetron.ubHeatTempChkFunTreat)
        {
            Log_printf(TMPry.ubLogFun,"Heating Temp Check Function and Parameter be changed:%d---%d\r\n",Magnetron.ubHeatTempChkFun,Magnetron.ucHeatUpRate);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubHEATUPCHKFUN_ADDR,(uint32_t)(Magnetron.ubHeatTempChkFun),4);
              AT24.Write_Multi_Bytes(pubHEATUPCHKPARA_ADDR,(uint32_t)(Magnetron.ucHeatUpRate),4);
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiHUCHKFUNBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            Magnetron.ubHeatTempChkFunTreat=FALSE;
        }
        
        //0x16 压力检测功能设置及参数设定
        if(Magnetron.ubPressChkFunTreat)
        {
            Log_printf(TMPry.ubLogFun,"Pressure Check Function and Parameter be changed:%d---%d---%d\r\n",Magnetron.ubPressChkFun,Magnetron.ucPressChkHeatUpPara,Magnetron.ucPressChkHeatKeepPara);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubPRESSCHKFUN_ADDR,(uint32_t)(Magnetron.ubPressChkFun),4);
              AT24.Write_Multi_Bytes(pubPRESSCHKHEATUPPARA_ADDR,(uint32_t)(Magnetron.ucPressChkHeatUpPara),4);
              AT24.Write_Multi_Bytes(pubPRESSCHKHEATKEEPPARA_ADDR,(uint32_t)(Magnetron.ucPressChkHeatKeepPara),4);
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiPCHKFUNBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            Magnetron.ubPressChkFunTreat=FALSE;
        }
        
        //0x17 冷却检测功能设置及参数设定
        if(Magnetron.ubCoolTempChkFunTreat)
        {
            Log_printf(TMPry.ubLogFun,"Cooling Temp Check Function and Parameter be changed:%d---%d\r\n",Magnetron.ubCoolTempChkFun,Magnetron.ucCoolDownRate);
            /*********以下需要添加EEPROM存储的代码**************/
              AT24.Write_Multi_Bytes(pubCOOLDOWNCHKFUN_ADDR,(uint32_t)(Magnetron.ubCoolTempChkFun),4);
              AT24.Write_Multi_Bytes(pubCOOLDOWNCHKPARA_ADDR,(uint32_t)(Magnetron.ucCoolDownRate),4);
            /*********以上需要添加EEPROM存储的代码**************/
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiCDCHKFUNBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            Magnetron.ubCoolTempChkFunTreat=FALSE;
        }
        // 0x01 打开BL模式，重启进入BL
        if(STMFLASH.ubBLONTreat)
        {

            //准备数据
             STMFLASH.Data[0]=(uint16_t)flaSTARTUP_BL;
             STMFLASH.Data[1]=(uint16_t)flaSTARTUP_BL;
            //如果能源平台OK且在初始位置 TMPry.EnergyPlatChk()&&TMPry.OriginPosChk()
            if(TMPry.EnergyPlatChk()&&TMPry.OriginPosChk()) //
            {
                //关闭主动上报
                TMPry.ubPost=FALSE;
                //向FALSH-PAR分区写入数据
                if(STMFLASH.Write(flaPARSEC_ADDR,STMFLASH.Data,2))
                {
                    //如果写入输入成功
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiBLONBIT1,0x0B,0x0000);    //指令成功被执行
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                    Log_printf(TMPry.ubLogFun,"******************BL MODE IS ON **********************\r\n");
                    //延迟20毫秒再重启
                    HAL_Delay(20);
                    //重启下位机
                    STMFLASH.Restart();
                }
                else
                {
                    //如果写入输入失败
                      //获取互斥信号量，无限等待
                      xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                      if(xResult2==pdTRUE)
                          HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECBLON<<8 | hmiECFAULT1)   );    //执行指令异常
                      //释放互斥信号量
                      xResult2=xSemaphoreGive(MutexSendArrHandle);

                }
                

            }
            else
            {
                  //获取互斥信号量，无限等待
                  xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                  if(xResult2==pdTRUE)
                      HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECBLON<<8 | hmiECFAULT2)   );    //不具备执行条件
                  //释放互斥信号量
                  xResult2=xSemaphoreGive(MutexSendArrHandle);

            }
            
            STMFLASH.ubBLONTreat=FALSE;                //指令 已经被处理过了

        }
        
        
        // 0x02 关闭BL模式，重启跳转APP
        if(STMFLASH.ubBLOFFTreat)
        {


            //准备数据
            STMFLASH.Data[0]=(uint16_t)flaSTARTUP_APP;
            STMFLASH.Data[1]=(uint16_t)flaSTARTUP_APP;
            //如果能源平台OK且在初始位置 TMPry.EnergyPlatChk()&&TMPry.OriginPosChk()
            if(TMPry.EnergyPlatChk()&&TMPry.OriginPosChk()) //
            {
                //打开主动上报
                TMPry.ubPost=TRUE;
                //向FALSH-PAR分区写入数据
                if(STMFLASH.Write(flaPARSEC_ADDR,STMFLASH.Data,2))
                {
                    //如果写入输入成功
                    
                    
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiBLOFFBIT1,0x0B,0x0000);    //指令成功被执行
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    Log_printf(TMPry.ubLogFun,"******************BL MODE IS OFF **********************\r\n");
                    //延迟20毫秒再重启
                    HAL_Delay(20);
                    
                    //重启下位机
                    STMFLASH.Restart();
                }
                else
                {
                    //如果写入输入失败
                      //获取互斥信号量，无限等待
                      xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                      if(xResult2==pdTRUE)
                          HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECBLOFF<<8 | hmiECFAULT1)   );    //执行指令异常
                      //释放互斥信号量
                      xResult2=xSemaphoreGive(MutexSendArrHandle);

                }
            }
            else
            {
                  //获取互斥信号量，无限等待
                  xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                  if(xResult2==pdTRUE)
                      HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECBLOFF<<8 | hmiECFAULT2)   );    //不具备执行条件
                  //释放互斥信号量
                  xResult2=xSemaphoreGive(MutexSendArrHandle);

            }
            
            STMFLASH.ubBLOFFTreat=FALSE;                //指令 已经被处理过了

        }

    osDelay(10);
    //设置事件标志
    xEventGroupSetBits(MyEvent01Handle,BIT_MOVETASK07_EVENT);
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
void DEV_TASK(void const * argument)
{
  /* USER CODE BEGIN DEV_TASK */
    ubool_t ubOneClose=FALSE;          //建立一个临时变量，用于关闭泄压阀指令只需要执行一次
    ubool_t ubOneOpen=FALSE;           //建立一个临时变量，用于打开泄压阀指令只需要执行一次
    BaseType_t xResult2;
  /* Infinite loop */
  for(;;)
  {

        // 0x40 打开低压气源
        if(AirPress.ubAirPressOnTreat)
        {
            //打开低压气源是复位流程中的第一个动作，在此需要把压力传感器检测超级权限失能
            TPSensor.ubPSSuper=FALSE;
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(AirPress.AirPressOn())
            {
              
              
              //获取互斥信号量，无限等待
              xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
              if(xResult2==pdTRUE)
                  HMI.SendArr(hmiAIRPRESSONBIT1,0x0B,0x0000);    //指令成功被执行
              //释放互斥信号量
              xResult2=xSemaphoreGive(MutexSendArrHandle);
              
              
            }
            else
            {
              
              
              //获取互斥信号量，无限等待
              xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
              if(xResult2==pdTRUE)
                  HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECAIRPRESSON<<8 | hmiECFAULT2)   );    //不具备执行条件
              //释放互斥信号量
              xResult2=xSemaphoreGive(MutexSendArrHandle);
              
              
            }
            
            AirPress.ubAirPressOnTreat=FALSE;

        }

            
        // 0x41 关闭低压气源
        if(AirPress.ubAirPressOffTreat)
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(AirPress.AirPressOff())
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiAIRPRESSOFFBIT1,0x0B,0x0000);    //指令成功被执行
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            else
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECAIRPRESSOFF<<8 | hmiECFAULT2)   );    //不具备执行条件
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
              
              
            }
            AirPress.ubAirPressOffTreat=FALSE;

        }

            
        // 0x42 打开风扇成功
        if(FanExhaust.ubExhaustOnTreat)
        {

            FanExhaust.ExhaustOn();
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiFANONBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            FanExhaust.ubExhaustOnTreat=FALSE;

        }

            
        // 0x43 关闭风扇成功
        if(FanExhaust.ubExhaustOffTreat)
        {
            
            FanExhaust.ExhaustOff();
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiFANOFFBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            FanExhaust.ubExhaustOffTreat=FALSE;
        
        }

            
        // 0x44 打开预加压阀
        if(CylPreChg.ubPreChargeOnTreat)                  //打开预加压阀指令 需要处理
        {
            
            //如果不具备预加压条件，直接反馈给上位机，并返回
            if(!CylPreChg.ubEnChg)
            {

                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRECHARGEON<<8 | hmiECFAULT2)   );    //不具备打开预加压阀条件
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
                //重置为下一次准备
                ubOneClose=FALSE;
                CylPreChg.ubPreChargeOnTreat=FALSE;            //打开预加压阀指令 已经处理过了
            
            }
            else                                            //打开预加压阀：具备执行条件
            {
                if(!ubOneClose)
                {
                    //打开预备加压阀之前需要执行关闭泄压阀指令
                    CylDrain.ubDisChargeOffTreat=TRUE; //如果过程中有故障，上位机会报故障并停止运行（关掉预加压阀）
                    ubOneClose=TRUE;
                    //对预加压阀指令定时器进行清零
                    Timer6.usPre_ChgTreat_Timer=0;
                }

                //如果泄压阀是关闭成功，可以继续执行后续的预加压动作
                if(CylDrain.ubCloseOk)
                {
                    //重新置位为下一次做准备
                    ubOneClose=FALSE;
                    
                    //打开预加压阀需要把压力传感器检测超级权限失能
                    TPSensor.ubPSSuper=FALSE;
                    //每次指令执行之前刷新一下状态
                    TMPry.Update();
                    if(CylPreChg.PreChargeOn()) 
                    {
                        // 1.成功 CylPreChg.ucErr==0 
                        if(CylPreChg.ucErr==0)
                        {
                            //获取互斥信号量，无限等待
                            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                            if(xResult2==pdTRUE)
                                HMI.SendArr(hmiPRECHARGEONBIT1,0x0B,0x0000);    //打开预加压阀成功
                            //释放互斥信号量
                            xResult2=xSemaphoreGive(MutexSendArrHandle);
                        }
                        //2.打开异常 CylPreChg.ucErr==1
                        else
                        {
                            //获取互斥信号量，无限等待
                            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                            if(xResult2==pdTRUE)
                                HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRECHARGEON<<8 | hmiECFAULT1)   );    //打开预加压阀异常
                            //释放互斥信号量
                            xResult2=xSemaphoreGive(MutexSendArrHandle);
                        }
                     }
                     else
                     {
                        
                        
                        //获取互斥信号量，无限等待
                        xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                        if(xResult2==pdTRUE)
                            HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRECHARGEON<<8 | hmiECFAULT2)   );    //不具备打开预加压阀条件
                        //释放互斥信号量
                        xResult2=xSemaphoreGive(MutexSendArrHandle);
                        
                        
                     }

                     CylPreChg.ubPreChargeOnTreat=FALSE;            //打开预加压阀指令 已经处理过了
                }
                
                //8s超时机制
                if(Timer6.usPre_ChgTreat_Timer>TIMER_1s*8)
                {
//                    Log_printf(TMPry.ubLogFun,"出发了超时机制\r\n");
                    
                    //重新置位为下一次做准备
                    ubOneClose=FALSE;
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRECHARGEON<<8 | hmiECFAULT2)   );    //不具备打开预加压阀条件
                        //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                    
                    CylPreChg.ubPreChargeOnTreat=FALSE;            //打开预加压阀指令 已经处理过了
                }
            }


        }

            
        // 0x45 关闭预加压
        if(CylPreChg.ubPreChargeOffTreat)         //关闭预加压阀指令 需要处理
        {
            //直接强制关闭预加压
            if(CylPreChg.PreChargeOff()) //如果成功
            {
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPRECHARGEOFFBIT1,0x0B,0x0000);    //指令成功被执行
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
            }
            else                        //如果失败
            {
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRECHARGEOFF<<8 | hmiECFAULT1)   );    //关闭预加压阀异常
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
            }

            
            
            //            Log_printf(TMPry.ubLogFun,"2-成功执行0x45指令\r\n");
            CylPreChg.ubPreChargeOffTreat=FALSE;    //关闭预加压阀指令 已经被处理过了

        }
            
        // 0x46 打开微波电源成功
        if(SldRelay.ubWavePowerOnTreat)
        {
            SldRelay.WavePowerOn();
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiWAVEPOWERONBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            SldRelay.ubWavePowerOnTreat=FALSE;

        }
            
        // 0x47 关闭微波电源成功
        if(SldRelay.ubWavePowerOffTreat)
        {
            SldRelay.WavePowerOff();
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiWAVEPOWEROFFBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            SldRelay.ubWavePowerOffTreat=FALSE;

        }
        // 0x48 打开罐盖冷却电机成功
        if(FanCooling.ubCoolingOnTreat)
        {

            FanCooling.CoolingOn();
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiFANCOOLINGONBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            FanCooling.ubCoolingOnTreat=FALSE;

        }

            
        // 0x49 关闭罐盖冷却电机成功
        if(FanCooling.ubCoolingOffTreat)
        {
            
            FanCooling.CoolingOff();
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiFANCOOLINGOFFBIT1,0x0B,0x0000);    //指令成功被执行
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            FanCooling.ubCoolingOffTreat=FALSE;
        
        }


        // 0x??预加压特殊功能
        //支持预加压之前打开泄压阀一小段时间,例如2秒
        if(CylPreChg.ubSpFun)
        {
            if(!ubOneOpen)
            {
                
                //执行打开泄压阀指令，如果过程中有故障，上位机会报故障并停止运行（关掉预加压阀）
                CylDrain.ubDisChargeOnTreat=TRUE;
                ubOneOpen=TRUE;
                //对打开预加压阀指令定时器2清零
                Timer6.usPre_ChgTreat2_Timer=0;
            
            }

            
            //如果预加压阀是打开了，启用打开泄压阀延时2秒定时器
            if(CylPreChg.ubValvePreOn&&CylPreChg.ChkOpenOk()) //电磁阀及传感器均为打开状态
            {
                //重新置位为下一次做准备
                ubOneOpen=FALSE;
                
                Log_printf(TMPry.ubLogFun,"01-PreCharge Value have been openned!\r\n");
                
                //清洗流程定时器清零
                Timer6.usPrs_Clean_Timer=0;
                do
                {
                    osDelay(1000);//把HAL_Delay(1000)改成阻塞式延时osDelay(1000)释放CPU
                    Log_printf(TMPry.ubLogFun,"02-PreCharge Value have been openned! times increasing...\r\n");
                
                }
                while(Timer6.usPrs_Clean_Timer < CylPreChg.ucTimeClear*TIMER_1s); //打开泄压阀2秒(此处时间改由上位机设定-预加压流程清洗时间参数设定)
                Log_printf(TMPry.ubLogFun,"03-PreCharge Value have been openned! TimeClear arrived-%d...\r\n",CylPreChg.ucTimeClear);

                //执行关闭泄压阀指令，如果过程中有故障，上位机会报故障并停止运行（关掉预加压阀）
                CylDrain.ubDisChargeOffTreat=TRUE;
                //Log_printf(TMPry.ubLogFun,"04-PreCharge Value have been openned! Close DisCharge Value will be closed...\r\n");
                CylPreChg.ubSpFun=FALSE;
            }
            
            //8s超时机制
            if(Timer6.usPre_ChgTreat2_Timer>TIMER_1s*8)
            {
                //重新置位为下一次做准备
                ubOneOpen=FALSE;
                
                
                CylPreChg.ubSpFun=FALSE;
            }

        }


        osDelay(10);
        //设置事件标志
        xEventGroupSetBits(MyEvent01Handle,BIT_DEVTASK09_EVENT);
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
void CHK_TASK(void const * argument)
{
  /* USER CODE BEGIN CHK_TASK */
    
    BaseType_t xResult2;
  /* Infinite loop */
  for(;;)
  {

        // 0x00 握手指令需要处理
        if(TMPry.ubHandShakeTreat)
        {
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiHANDSHAKEBIT1,0x0B,0x0000);    //MCU反馈给HMI ,DATA 0x00 握手成功
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
          TMPry.ubHandShakeTreat=FALSE;
        }
        // 0x11 暂停加热指令需要处理
        if(Magnetron.ubHeatPauseTreat)
        {
            SldRelay.WavePowerOff();                    //暂停加热之前先关闭微波电源
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiHEATPAUSEBIT1,0x0B,0x0000);  //暂停加热成功
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            Magnetron.ubHeatPauseTreat=FALSE;
        }
        
        
        // 0x12 停止加热指令需要处理
        if(Magnetron.ubHeatOffTreat)
        {
            SldRelay.WavePowerOff();                    //停止加热之前关闭微波电源
            Magnetron.HeatOff();                        //停止加热
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiHEATOFFBIT1,0x0B,0x0000);    //停止加热成功
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            Magnetron.ubHeatOffTreat=FALSE;
        }
        
        
        // 0x60 查询初始位置
        if(TMPry.ubOriginPosTreat)                   //如果该指令需要处理
        {
            if(TMPry.OriginPosChk())
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiORIGINPOSCHKBIT1,0x0B,0x0000);      //SIZE 11（0x0B）个字节 ，Data 0x00 在初始位置
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            else
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiORIGINPOSCHKBIT1,0x0B,0x0100);      //SIZE 11（0x0B）个字节，Data 0x01 不在初始位置
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }

            TMPry.ubOriginPosTreat=FALSE;            //标记该指令已经被处理过了
        }


        // 0x61 机器能源平台状态
        if(TMPry.ubEnergyPlatTreat)                   //如果该指令需要处理
        {
            if(TMPry.EnergyPlatChk())
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiENERGYPLATCHKBIT1,0x0B,0x0000);      //SIZE 11（0x0B）个字节 ，DATA 0x00 能源平台正常
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            else
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiENERGYPLATCHKBIT1,0x0B,0x0100);      //SIZE 11（0x0B）个字节，DATA 0x01  能源平台异常
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }

            TMPry.ubEnergyPlatTreat=FALSE;            //标记该指令已经被处理过了

        }

            
        // 0x62 查询传感器及电磁阀状态
        if(TMPry.ubSVTreat)                   //如果该指令需要处理
        {
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiSVCHKBIT1,0x3E,0x0000);    //SIZE 62（0x3E）个字节，DATA 0x00 需要在函数内自己准备(20241007由59-3B修改为62-3E)
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TMPry.ubSVTreat=FALSE;            //标记该指令已经被处理过了
        }
         
        // 0x63 查询序列号
        if(TMPry.ubSNTreat)                   //如果该指令需要处理
        {
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiREADSERIALBIT1,0x16,0x0000);    //SIZE 22（0x16）个字节,DATA 0x00 需要在函数内自己准备
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TMPry.ubSNTreat=FALSE;            //标记该指令已经被处理过了
        }
         
         
        // 0x64 查询固件版本
        if(TMPry.ubVerTreat)                   //如果该指令需要处理
        {
            
            
            //获取互斥信号量，无限等待
            xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
            if(xResult2==pdTRUE)
                HMI.SendArr(hmiREADVERBIT1,0x26,0x0000);    //SIZE 38（0x26）个字节,DATA 0x00 需要在函数内自己准备
            //释放互斥信号量
            xResult2=xSemaphoreGive(MutexSendArrHandle);
            
            
            TMPry.ubVerTreat=FALSE;            //标记该指令已经被处理过了
        }
        
        // 0x66 查询罐盖是否在闭合位置
        if(TMPry.ubClosePosChkTreat)                   //如果该指令需要处理
        {
            if(TMPry.ClosePosChk())
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiCLOSEPOSCHKBIT1,0x0B,0x0000);
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            else
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiCLOSEPOSCHKBIT1,0x0B,0x0100);
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            TMPry.ubClosePosChkTreat=FALSE;            //标记该指令已经被处理过了
        }
        
        // 0x67 查询急停按钮是否被按下
        if(TMPry.ubEmBtnChkTreat)                   //如果该指令需要处理
        {
            if(EmStop.ubErr)//如果急停按钮被按下
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiEMBTNCHKBIT1,0x0B,0x0000);
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            else
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiEMBTNCHKBIT1,0x0B,0x0100);
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }
            TMPry.ubEmBtnChkTreat=FALSE;            //标记该指令已经被处理过了
        }
        
    osDelay(10);//10毫秒执行一次
    //设置事件标志
    xEventGroupSetBits(MyEvent01Handle,BIT_CHKTASK03_EVENT);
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
void PRS_TASK(void const * argument)
{
  /* USER CODE BEGIN PRS_TASK */
    uint8_t ucTmp1=2,ucTmp2=0,ucTmp3=0;
    BaseType_t xResult2;
  /* Infinite loop */
  for(;;)
  {

        // 0x50 预加压控制流程（需要测试20240830：如果手动关闭泄压阀会如何运行？）
        if(CylPreChg.ubPreChargePrsTreat && CylDrain.ubOpenOk)                             //预加压流程指令需要处理 且  泄压阀已经在打开位置-20240712 解决预加压流程需要与泄压阀打开状态同步
        {
            
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            
//            Log_printf(TMPry.ubLogFun,"1-泄压阀已经在打开位置，延迟5秒后打开预加压阀\r\n");
            
            
            //测试用于观察
//            osDelay(2000);
            
            
            
            
            if(CylPreChg.PreChargePrs())                              //指令成功被执行
            {
                if(CylPreChg.ubErrPrs==FALSE)
                {
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPRECHARGEPRSBIT1,0x0B,0x0000);    //指令成功被执行
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);

                }

                else
                {
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRECHARGEPRS<<8 | hmiECFAULT0)   );    //预加压流程故障
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECPRECHARGEPRS<<8 | hmiECFAULT2)   );    //不具备预备加压条件
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }


            CylPreChg.usTarPress=0;                                     //清空目标压力
            CylPreChg.ubPreChargePrsTreat=FALSE;                        //预备加压流程指令已经被处理过了
        }

          
        // 0x51 泄压控制流程
        if(CylDrain.ubDisChargePrsTreat)                             //流程泄压指令需要处理
        {
            //每次指令执行之前刷新一下状态
            TMPry.Update();
            if(CylDrain.DisChargePrs())                              //指令成功被执行
            {
                if(CylDrain.ubErrPrs==FALSE&&CylDrain.ubAlarmPrs==FALSE)    //1.正常方式：流程泄压完成
                {
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiDISCHARGEPRSBIT1,0x0B,0x0000);
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }
                else if(CylDrain.ubErrPrs==FALSE&&CylDrain.ubAlarmPrs==TRUE)//2.异常开罐警告方式：流程泄压完成
                {
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDISCHARGEPRS<<8 | hmiECALARM3)   );
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }
                else if(CylDrain.ubErrPrs==TRUE&&CylDrain.ubAlarmPrs==FALSE)//3.流程泄压故障：打开泄压阀存在异常
                {
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDISCHARGE<<8 | hmiECFAULT1)   );    //打开泄压阀故障
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }
                else if(CylDrain.ubErrPrs==TRUE&&CylDrain.ubAlarmPrs==TRUE)//4.流程泄压故障：超时
                {
                    
                    
                    //获取互斥信号量，无限等待
                    xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                    if(xResult2==pdTRUE)
                        HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDISCHARGEPRS<<8 | hmiECFAULT1)   );
                    //释放互斥信号量
                    xResult2=xSemaphoreGive(MutexSendArrHandle);
                    
                    
                }

            }
            else
            {
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPOSTALARMBIT1,0x0C,(uint16_t)(hmiECDISCHARGEPRS<<8 | hmiECFAULT2)   );    //5.不具备流程泄压条件
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
            }


            CylDrain.ubDisChargePrsTreat=FALSE;                                  //泄压流程指令 已经处理过了
        }
          
              
        // 0x72 传感器调零
        if(TPSensor.ubPressSensorZeroTreat)
        {
            Log_printf(TMPry.ubLogFun,"PressSensorZero ing....0\r\n");
          if(TMPry.OriginPosChk()&&TPSensor.PressSensorZero()) //仪器在初始位置 且 调零成功
          {
              Log_printf(TMPry.ubLogFun,"PressSensorZero ing....2\r\n");
                /****************************************以下写入EEPROM**************************************/
                if(TPSensor.fPress2SensorZero<0.0f)                      //负数
                {
                    //写入符号
                    AT24.Write_Byte(pubPRESSZERO_ADDR,0x01);
                    //写入整数部分
                    AT24.Write_Byte(pubPRESSZERO_ADDR+1,(uint8_t)(  (uint16_t)(0.0f-TPSensor.fPress2SensorZero*100)   >>     8));
                    //写入小数部分,只保留2位小数点
                    AT24.Write_Byte(pubPRESSZERO_ADDR+2,(uint8_t)(  (uint16_t)(0.0f-TPSensor.fPress2SensorZero*100)   & 0x00FF));
                }
                else                                        //正数
                {
                    //写入符号
                    AT24.Write_Byte(pubPRESSZERO_ADDR,0x00);
                    //写入整数部分
                    AT24.Write_Byte(pubPRESSZERO_ADDR+1,(uint8_t)(  (uint16_t)(TPSensor.fPress2SensorZero*100)   >>     8) );
                    //写入小数部分,只保留2位小数点
                    AT24.Write_Byte(pubPRESSZERO_ADDR+2,(uint8_t)(  (uint16_t)(TPSensor.fPress2SensorZero*100)   & 0x00FF) );

                }
                /****************************************以上写入EEPROM**************************************/
                 //最后-读取相对压力零点数据
                ucTmp1=AT24.Read_Byte(pubPRESSZERO_ADDR);                               //读取pubPRESSZERO_ADDR压力相对零点数据的第一字节，即符号位
                ucTmp2=AT24.Read_Byte(pubPRESSZERO_ADDR+1);                             //读取pubPRESSZERO_ADDR压力相对零点数据的第二字节，即整数部分
                ucTmp3=AT24.Read_Byte(pubPRESSZERO_ADDR+2);                             //读取pubPRESSZERO_ADDR压力相对零点数据的第三字节，即两位小数部分
                if(ucTmp1==0)                                                 //如果为正
                {
                    TPSensor.fPress2SensorZero=(float)(ucTmp2+ucTmp3/100.0f);
                }
                else if(ucTmp1==1)                                            //如果为负
                {
                    TPSensor.fPress2SensorZero=0.0f-(float)(ucTmp2+ucTmp3/100.0f);
                }
                
                //发送消息给上位机，调零成功
                
                
                //获取互斥信号量，无限等待
                xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
                if(xResult2==pdTRUE)
                    HMI.SendArr(hmiPRESSSENSORZEROBIT1,0x0B,0x0000);    //压力传感器调零成功
                //释放互斥信号量
                xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                

           
          }
          else                  //仪器不在初始位置或调零失败
          {
              
              
              //获取互斥信号量，无限等待
              xResult2=xSemaphoreTake(MutexSendArrHandle,portMAX_DELAY);
              if(xResult2==pdTRUE)
                  HMI.SendArr(hmiPRESSSENSORZEROBIT1,0x0B,0x0100);    //压力传感器调零失败
              //释放互斥信号量
              xResult2=xSemaphoreGive(MutexSendArrHandle);
                
                
          }

          TPSensor.ubPressSensorZeroTreat=FALSE;
        }


 
    osDelay(10);
    //设置事件标志（不能加，因为流程时间特别长）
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
void MYIWDG_TASK(void const * argument)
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
        if((xEvent&(BIT_TASKALL_EVENT)) == (BIT_TASKALL_EVENT))
        {
            Log_printf(TMPry.ubLogFun,"IWDG-ALLTASK-RUNNING...\r\n");
            MyIWDG.FeedDog();
        }
        else
        {

            //用于调试
            //关闭独立看门狗，通过变量xEvent可以判断哪个任务长时间没有发送事件标志
//            Log_printf(TMPry.ubLogFun,"\r\n*****************%x******************\r\n",xEvent);
//            MyIWDG.FeedDog();
            
            //发送急停
            

        }
  }
  /* USER CODE END MYIWDG_TASK */
}

/* vMyTimer_TPM_CallBack function */
void vMyTimer_TPM_CallBack(void const * argument)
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
void vMyTimer_FTH_Callback(void const * argument)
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
void vMyTimer_STA_Callback(void const * argument)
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

