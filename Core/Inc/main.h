/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Clamp_Valve_Pin GPIO_PIN_2
#define Clamp_Valve_GPIO_Port GPIOE
#define Regress_Valve_Pin GPIO_PIN_3
#define Regress_Valve_GPIO_Port GPIOE
#define Diversion_Valve_Pin GPIO_PIN_4
#define Diversion_Valve_GPIO_Port GPIOE
#define Down_Valve_Pin GPIO_PIN_5
#define Down_Valve_GPIO_Port GPIOE
#define Up_Valve_Pin GPIO_PIN_6
#define Up_Valve_GPIO_Port GPIOE
#define FanCooling_Valve_Pin GPIO_PIN_0
#define FanCooling_Valve_GPIO_Port GPIOF
#define Unlock_Valve_Pin GPIO_PIN_1
#define Unlock_Valve_GPIO_Port GPIOF
#define WavePower_Valve_Pin GPIO_PIN_3
#define WavePower_Valve_GPIO_Port GPIOF
#define Lock_Valve_Pin GPIO_PIN_4
#define Lock_Valve_GPIO_Port GPIOF
#define Release_Valve_Pin GPIO_PIN_5
#define Release_Valve_GPIO_Port GPIOF
#define Up_Cyl_Pos_Pin GPIO_PIN_6
#define Up_Cyl_Pos_GPIO_Port GPIOF
#define Up_Cyl_Pos_EXTI_IRQn EXTI9_5_IRQn
#define Down_Cyl_Pos_Pin GPIO_PIN_7
#define Down_Cyl_Pos_GPIO_Port GPIOF
#define Down_Cyl_Pos_EXTI_IRQn EXTI9_5_IRQn
#define Diversion_Cyl_Pos_Pin GPIO_PIN_8
#define Diversion_Cyl_Pos_GPIO_Port GPIOF
#define Diversion_Cyl_Pos_EXTI_IRQn EXTI9_5_IRQn
#define Regress_Cyl_Pos_Pin GPIO_PIN_9
#define Regress_Cyl_Pos_GPIO_Port GPIOF
#define Regress_Cyl_Pos_EXTI_IRQn EXTI9_5_IRQn
#define Clamp_Cyl_Pos_Pin GPIO_PIN_10
#define Clamp_Cyl_Pos_GPIO_Port GPIOF
#define Clamp_Cyl_Pos_EXTI_IRQn EXTI15_10_IRQn
#define Release_Cyl_Pos_Pin GPIO_PIN_1
#define Release_Cyl_Pos_GPIO_Port GPIOA
#define Release_Cyl_Pos_EXTI_IRQn EXTI1_IRQn
#define DischargeOn_Valve_Pin GPIO_PIN_4
#define DischargeOn_Valve_GPIO_Port GPIOA
#define DischargeOff_Valve_Pin GPIO_PIN_5
#define DischargeOff_Valve_GPIO_Port GPIOA
#define Open_Valve_Pin GPIO_PIN_6
#define Open_Valve_GPIO_Port GPIOA
#define Close_Valve_Pin GPIO_PIN_7
#define Close_Valve_GPIO_Port GPIOA
#define Blow_Valve_Pin GPIO_PIN_4
#define Blow_Valve_GPIO_Port GPIOC
#define PrechargeOn_Valve_Pin GPIO_PIN_5
#define PrechargeOn_Valve_GPIO_Port GPIOC
#define PrechargeOff_Valve_Pin GPIO_PIN_0
#define PrechargeOff_Valve_GPIO_Port GPIOB
#define Fan_L_Valve_Pin GPIO_PIN_11
#define Fan_L_Valve_GPIO_Port GPIOF
#define Fan_R_Valve_Pin GPIO_PIN_12
#define Fan_R_Valve_GPIO_Port GPIOF
#define Fan_Stall_Alarm_Pin GPIO_PIN_15
#define Fan_Stall_Alarm_GPIO_Port GPIOF
#define Fan_Stall_Alarm_EXTI_IRQn EXTI15_10_IRQn
#define AirPress_Valve_Pin GPIO_PIN_7
#define AirPress_Valve_GPIO_Port GPIOE
#define TH_SCL_Pin GPIO_PIN_10
#define TH_SCL_GPIO_Port GPIOB
#define TH_SDA_Pin GPIO_PIN_11
#define TH_SDA_GPIO_Port GPIOB
#define Lock_Cyl_Pos_Pin GPIO_PIN_11
#define Lock_Cyl_Pos_GPIO_Port GPIOD
#define Lock_Cyl_Pos_EXTI_IRQn EXTI15_10_IRQn
#define Unlock_Cyl_Pos_Pin GPIO_PIN_12
#define Unlock_Cyl_Pos_GPIO_Port GPIOD
#define Unlock_Cyl_Pos_EXTI_IRQn EXTI15_10_IRQn
#define Open_Cyl_Pos_Pin GPIO_PIN_13
#define Open_Cyl_Pos_GPIO_Port GPIOD
#define Open_Cyl_Pos_EXTI_IRQn EXTI15_10_IRQn
#define Close_Cyl_Pos_Pin GPIO_PIN_14
#define Close_Cyl_Pos_GPIO_Port GPIOD
#define Close_Cyl_Pos_EXTI_IRQn EXTI15_10_IRQn
#define DrnOpen_Cyl_Pos_Pin GPIO_PIN_2
#define DrnOpen_Cyl_Pos_GPIO_Port GPIOG
#define DrnOpen_Cyl_Pos_EXTI_IRQn EXTI2_IRQn
#define DrnClose_Cyl_Pos_Pin GPIO_PIN_3
#define DrnClose_Cyl_Pos_GPIO_Port GPIOG
#define DrnClose_Cyl_Pos_EXTI_IRQn EXTI3_IRQn
#define AirPress_Err_Pin GPIO_PIN_4
#define AirPress_Err_GPIO_Port GPIOG
#define AirPress_Err_EXTI_IRQn EXTI4_IRQn
#define Preserve_Valve_Pin GPIO_PIN_5
#define Preserve_Valve_GPIO_Port GPIOG
#define Discharge_Valve_Pin GPIO_PIN_6
#define Discharge_Valve_GPIO_Port GPIOG
#define LED0_Pin GPIO_PIN_7
#define LED0_GPIO_Port GPIOG
#define LED1_Pin GPIO_PIN_8
#define LED1_GPIO_Port GPIOG
#define EM_Stop_Pin GPIO_PIN_5
#define EM_Stop_GPIO_Port GPIOD
#define EM_Stop_EXTI_IRQn EXTI9_5_IRQn
#define PrechgOpen_Cyl_Pos_Pin GPIO_PIN_12
#define PrechgOpen_Cyl_Pos_GPIO_Port GPIOG
#define ISensor_Err_Pin GPIO_PIN_13
#define ISensor_Err_GPIO_Port GPIOG
#define AT_SCL_Pin GPIO_PIN_6
#define AT_SCL_GPIO_Port GPIOB
#define AT_SDA_Pin GPIO_PIN_7
#define AT_SDA_GPIO_Port GPIOB
#define PrechgClose_Cyl_Pos_Pin GPIO_PIN_1
#define PrechgClose_Cyl_Pos_GPIO_Port GPIOE
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
