/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.h
  * @brief   This file contains all the function prototypes for
  *          the tim.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#ifndef __TIM_H__
#define __TIM_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* External TIM3 handle - defined in tim.c */
extern TIM_HandleTypeDef htim3;

/* USER CODE BEGIN Private defines */

/**
  * TIM3 Configuration:
  * - Timer clock: 48MHz
  * - Prescaler: 47 (48MHz / 48 = 1MHz timer clock)
  * - Period: 99 (100 counts = 100us period, 10kHz frequency)
  * - Counter mode: Up-counting
  * - Generates interrupt every 100us
  */

/* USER CODE END Private defines */

/**
  * @brief  TIM3 initialization function (STM32CubeMX generated)
  * @details Configures TIM3 as a 100us timer
  * @param  None
  * @retval None
  */
void MX_TIM3_Init(void);

/* USER CODE BEGIN Prototypes */

/**
  * @brief  Custom TIM3 initialization with interrupt start
  * @details Starts TIM3 in interrupt mode
  * @param  None
  * @retval None
  */
void tim_init(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __TIM_H__ */

