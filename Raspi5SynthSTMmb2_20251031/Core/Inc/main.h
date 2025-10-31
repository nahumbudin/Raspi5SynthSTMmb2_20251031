/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#define CH_AV_8_Pin GPIO_PIN_0
#define CH_AV_8_GPIO_Port GPIOC
#define CH_AV_9_Pin GPIO_PIN_1
#define CH_AV_9_GPIO_Port GPIOC
#define CH_AV_7_Pin GPIO_PIN_2
#define CH_AV_7_GPIO_Port GPIOC
#define CH_AV_10_Pin GPIO_PIN_3
#define CH_AV_10_GPIO_Port GPIOC
#define CH_AV_6_Pin GPIO_PIN_0
#define CH_AV_6_GPIO_Port GPIOA
#define CH_AV_11_Pin GPIO_PIN_1
#define CH_AV_11_GPIO_Port GPIOA
#define CH_AV_5_Pin GPIO_PIN_2
#define CH_AV_5_GPIO_Port GPIOA
#define CH_AV_12_Pin GPIO_PIN_3
#define CH_AV_12_GPIO_Port GPIOA
#define CH_AV_4_Pin GPIO_PIN_4
#define CH_AV_4_GPIO_Port GPIOA
#define CH_AV_13_Pin GPIO_PIN_5
#define CH_AV_13_GPIO_Port GPIOA
#define CH_AV_3_Pin GPIO_PIN_6
#define CH_AV_3_GPIO_Port GPIOA
#define CH_AV_14_Pin GPIO_PIN_7
#define CH_AV_14_GPIO_Port GPIOA
#define CH_AV_2_Pin GPIO_PIN_4
#define CH_AV_2_GPIO_Port GPIOC
#define CH_AV_15_Pin GPIO_PIN_5
#define CH_AV_15_GPIO_Port GPIOC
#define CH_AV_1_Pin GPIO_PIN_0
#define CH_AV_1_GPIO_Port GPIOB
#define CH_AV_16_Pin GPIO_PIN_1
#define CH_AV_16_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
