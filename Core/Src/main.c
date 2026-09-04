/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "dma.h"
#include "iwdg.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "myapp.h"                                                                  //MyApp头文件
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
//2-CPU运行时间-定义一个变量用于统计时间(如不需要注释以下一行)
//volatile uint32_t ulCPU_RunTime = 0UL;  //声明一个统计CPU运行时间的变量,在中断中使用，加上volatile，告诉编译器这个变量是易变化的，别优化


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */
uint8_t flag_chec_rst = 0U;  //复位标志
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t Check_Rst(void)
{
    uint8_t flag_rcc_gf = 0U;

    if(__HAL_RCC_GET_FLAG(RCC_FLAG_LPWRRST) != RESET)   //低功耗复位
        flag_rcc_gf = 1U;
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST) != RESET)   //窗口看门狗复位
        flag_rcc_gf = 2U;
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != RESET)   //独立看门狗复位
        flag_rcc_gf = 3U;
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST) != RESET)    //软件复位
        flag_rcc_gf = 4U;
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_PORRST) != RESET)    //上电复位
        flag_rcc_gf = 5U;
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_PINRST) != RESET)    //NRST引脚复位
        flag_rcc_gf = 6U;

    if(flag_rcc_gf != 0U)
    {
        __HAL_RCC_CLEAR_RESET_FLAGS(); //清除全部复位标志位
    }
    return flag_rcc_gf;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
    /* USER CODE BEGIN 1 */
    //如果不需要BootLoader，需要修改以下三个地方
    //1-魔术棒->Target->IROM1 start:0x8000000 Size:0x80000
    //2-魔术棒->Debug->ST LINK Setting->Flash Download->start:0x8000000 Size:0x00080000
    //3-注释掉下面这个行代码:SCB->VTOR = FLASH_BASE | 0x10000;

    //如果需要BootLoader,需要修改以下三个地方
    //1-魔术棒->Target->IROM1 start:0x8010000 Size:0x37800
    //2-魔术棒->Debug->ST LINK Setting->Flash Download->start:0x08010000 Size:0x00037800
    //3-启用这个行代码:SCB->VTOR = FLASH_BASE | 0x10000;

    flag_chec_rst = Check_Rst();  //检查复位标志位
    //启用BootLoader以后，需要设置偏移地址  SCB->VTOR = FLASH_BASE | 0x10000;
    SCB->VTOR = FLASH_BASE | 0x10000;//设置中断向量表地址偏移量
    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */
    //BL中定时器分配
    //高级定时器
    //  TIM1-硬件定时器用
    //  TIM8-无
    //通用定时器
    //  TIM2-无
    //  TIM3-无
    //  TIM4-无
    //  TIM5-无
    //基本定时器
    //  TIM6-无
    //  TIM7-无
    //USART1_RX DMA1 Channel 5 （IAP 传送BIN数据包需要用，与APP TIM4_CH3 Led Light PWM 有冲突需取消）

    //APP中定时器分配
    //高级定时器
    //  TIM1-无
    //  TIM8-无
    //通用定时器
    //  TIM2-用于统计冷却液流量传感器脉冲数
    //  TIM3-用于输出PWM波（给微波电源输出PWM调整微波功率）
    //  TIM4-用于输出PWM波（给LED指示灯）
    //  TIM5-SYS
    //基本定时器
    //  TIM6-硬件定时器用
    //  TIM7-用于统计CPU运行情况CPU_RunInfo
    //USART2_RX DMA1 Channel 6
    //ADC1      DMA1 Channel 1
    //TIM4_CH3  DMA1 Channel 5(Led light PWM-DMA方式normal模式，通过中断方式关闭dma)

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_TIM6_Init();
    MX_DMA_Init();
    MX_TIM4_Init();
    MX_USART2_UART_Init();
    MX_USART1_UART_Init();
    MX_ADC1_Init();
    MX_TIM3_Init();
    MX_TIM2_Init();
    MX_IWDG_Init();
    /* USER CODE BEGIN 2 */
    //TIM6定时5ms 
    //TIM4 PWM 800khz
    //TIM3定时1ms，频率1khz
    //TIM2最大计数到65535
    MyInit.Peripheral_Set();                                                                  //MyApp初始化
    /* USER CODE END 2 */

    /* Call init function for freertos objects (in freertos.c) */
    MX_FREERTOS_Init();

    /* Start scheduler */
    osKernelStart();

    /* We should never get here as control is now taken by the scheduler */
    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while(1)
    {
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */


    }
    /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
    RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };
    RCC_PeriphCLKInitTypeDef PeriphClkInit = { 0 };

    /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.LSIState = RCC_LSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
    */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
        | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
    PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
    if(HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
        Error_Handler();
    }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM5 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
    /* USER CODE BEGIN Callback 0 */
    if(htim->Instance == htim6.Instance)    //5ms中断一次
    {
        Timer6.usTHS_Measure_Timeout++;
        Timer6.usMCU_Run_Timer++;
        Timer6.usCyl_Lock_Timer++;      //
        Timer6.usCyl_Clamp_Timer++;
        Timer6.usCyl_Lift_Timer++;
        Timer6.usCyl_Rotate_Timer++;
        Timer6.usCyl_Door_Timer++;
        Timer6.usFlowSensor_Timer++;
        Timer6.usCyl_Drain_Timer++;
        Timer6.usCyl_Prechg_Timer++;
        Timer6.usPrs_Prechg_Timer++;
        Timer6.ulPrs_Drain_Timer++;
        Timer6.usPSZero_Timer++;
        Timer6.usPrs_DrainAfter_Timer++;
        Timer6.usPrs_Clean_Timer++;
        Timer6.ulPrs_Heat_Timer++;
        Timer6.usPre_ChgTreat_Timer++;
        Timer6.usPre_ChgTreat2_Timer++;
    }
    /* USER CODE END Callback 0 */
    if(htim->Instance == TIM5) {
        HAL_IncTick();
    }
    /* USER CODE BEGIN Callback 1 */


  //3-CPU运行时间-如果CPU运行时间统计不启用，注释以下三行
  //  if (htim->Instance == TIM7)           //50us中断一次 
  //      {
  //        ulCPU_RunTime++;                  //50us加一次1
  //      }

    /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while(1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
       /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
