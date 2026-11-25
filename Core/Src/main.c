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
#include "myapp.h"                                                                  
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#define KEY_NUM     1
key_t keys[KEY_NUM];
uint8_t key0_read(void) { return HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin); }
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
extern EventGroupHandle_t MyEvent03Handle;  //事件组句柄
// 按键回调函数（中断上下文！禁止阻塞）
void key_callback(uint8_t key_idx, key_evt_t evt)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch(evt)
    {
    case KEY_EVT_CLICK:
        // key_idx号按键单击
        // xEventGroupSetBitsFromISR(MyEvent03Handle, BIT_BUT_CLK_EVENT, &xHigherPriorityTaskWoken);
        // portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        break;
    case KEY_EVT_DOUBLE_CLICK:
        // key_idx号按键双击
        // xEventGroupSetBitsFromISR(MyEvent03Handle, BIT_BUT_DCLK_EVENT, &xHigherPriorityTaskWoken);
        // portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        break;
    case KEY_EVT_LONG_PRESS_3S:
        // key_idx号按键长按3s
        xEventGroupSetBitsFromISR(MyEvent03Handle, BIT_BUT_LCLK_EVENT, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        break;
    default:
        break;
    }
}
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile unsigned long long FreeRTOSRunTimeTicks = 0;
void ConfigureTimerForRunTimeStates(void)
{
    FreeRTOSRunTimeTicks = 0;
}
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
    uint8_t flag_rcc_mask = 0U;
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_LPWRRST) != RESET)// 低功耗复位标志
        flag_rcc_mask |= (1U << 0);
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST) != RESET)// 窗口看门狗复位标志
        flag_rcc_mask |= (1U << 1);
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != RESET)// 独立看门狗复位标志（程序跑飞故障）
        flag_rcc_mask |= (1U << 2);
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST) != RESET)// 软件复位标志
        flag_rcc_mask |= (1U << 3);
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_PORRST) != RESET)// POR上电复位标志
        flag_rcc_mask |= (1U << 4);
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_PINRST) != RESET)// NRST外部引脚复位标志
        flag_rcc_mask |= (1U << 5);
    if(flag_rcc_mask != 0U) // 如果存在复位标志，清除全部复位标志，防止下次上电重复读取旧标志
        __HAL_RCC_CLEAR_RESET_FLAGS();
    return flag_rcc_mask;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
    /* USER CODE BEGIN 1 */
    flag_chec_rst = Check_Rst();  //检查复位标志位
    //启用BootLoader以后，需要设置偏移地址  SCB->VTOR = FLASH_BASE | 0x10000;
    SCB->VTOR = FLASH_BASE | 0x10000;//设置中断向量表地址偏移
    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */
    //  TIM2-用于统计冷却液流量传感器脉冲，最大计数到65535
    //  TIM3-用于输出PWM波（给微波电源输出PWM调整微波功率），TIM3定时1ms，频率1khz
    //  TIM4-用于输出PWM波（给LED指示灯），800khz，TIM4_CH3  DMA1 Channel 5(Led light PWM-DMA方式normal模式， 过中断方式关闭dma)
    //  TIM5-SYS
    //  TIM6-硬件定时器用,定时5ms 
    //  TIM7-硬件定时器用,定时200ms，蜂鸣器
    //  USART2_RX DMA1 Channel 6
    //  ADC1      DMA1 Channel 1 温湿度传感器和压力传感器采集数据
    //  USART1-用于调试打印信息，波特率115200
    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_TIM6_Init();
    MX_TIM4_Init();
    MX_USART2_UART_Init();
    MX_USART1_UART_Init();
    MX_ADC1_Init();
    MX_TIM3_Init();
    MX_TIM2_Init();
    MX_IWDG_Init();
    MX_TIM7_Init();
    /* USER CODE BEGIN 2 */
    key_init(&keys[0], key0_read, key_callback);    //按键初始化
    MyInit.Peripheral_Set();                        //MyApp初始化
    MyIWDG.FeedDog();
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
uint8_t tim_switch_flag = 0U;  //定时器切换标志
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
    if(htim->Instance == htim6.Instance)    //5ms中断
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
        key_tick_all(keys, KEY_NUM);
    }
    /* USER CODE END Callback 0 */
    if(htim->Instance == TIM5) {
        HAL_IncTick();
    }
    /* USER CODE BEGIN Callback 1 */
    if(htim->Instance == htim7.Instance)
    {
        tim_switch_flag++;
        FreeRTOSRunTimeTicks++;     //50us中断cpu运行时间统计
        if(tim_switch_flag >= 4)    //200us中断buzzer
        {
            tim_switch_flag = 0U;
            Buz_TIM7_ISR();
        }

    }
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
