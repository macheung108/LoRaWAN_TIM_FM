/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stm32u5xx_hal.h"

#include "stm32u5xx_nucleo.h"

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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define RESISTOR_NETWORK_CHANNEL_0_Pin GPIO_PIN_0
#define RESISTOR_NETWORK_CHANNEL_0_GPIO_Port GPIOC
#define RESISTOR_NETWORK_CHANNEL_1_Pin GPIO_PIN_1
#define RESISTOR_NETWORK_CHANNEL_1_GPIO_Port GPIOC
#define ADC1_IN3_Pin GPIO_PIN_2
#define ADC1_IN3_GPIO_Port GPIOC
#define RESISTOR_NETWORK_CHANNEL_4_Pin GPIO_PIN_1
#define RESISTOR_NETWORK_CHANNEL_4_GPIO_Port GPIOA
#define RESISTOR_NETWORK_CHANNEL_5_Pin GPIO_PIN_2
#define RESISTOR_NETWORK_CHANNEL_5_GPIO_Port GPIOA
#define RESISTOR_NETWORK_CHANNEL_3_Pin GPIO_PIN_4
#define RESISTOR_NETWORK_CHANNEL_3_GPIO_Port GPIOA
#define MCP3551_DRDY_Pin GPIO_PIN_6
#define MCP3551_DRDY_GPIO_Port GPIOA
#define RESISTOR_NETWORK_CHANNEL_2_Pin GPIO_PIN_0
#define RESISTOR_NETWORK_CHANNEL_2_GPIO_Port GPIOB
#define RESISTOR_NETWORK_CHANNEL_6_Pin GPIO_PIN_6
#define RESISTOR_NETWORK_CHANNEL_6_GPIO_Port GPIOC
#define MCP3551CS_Pin GPIO_PIN_9
#define MCP3551CS_GPIO_Port GPIOC

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
