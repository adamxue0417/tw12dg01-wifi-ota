/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.h
  * @brief   This file contains all the function prototypes for
  *          the adc.c file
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
#ifndef __ADC_H__
#define __ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* Number of ADC channels to convert (defined as 4 but only 2 are used) */
#define ADC_CHANNEL_CNT 4

/* USER CODE END Includes */

/* External ADC handle - defined in adc.c */
extern ADC_HandleTypeDef hadc;

/* USER CODE BEGIN Private defines */

/* External ADC conversion results array */
/* Index 0: VBUS voltage (USB/power supply voltage) */
/* Index 1: Battery voltage */
extern uint16_t adc_value[2];

/* USER CODE END Private defines */

/**
  * @brief  ADC initialization function (STM32CubeMX generated)
  * @param  None
  * @retval None
  */
void MX_ADC_Init(void);

/* USER CODE BEGIN Prototypes */

/**
  * @brief  Custom ADC initialization with calibration
  * @param  None
  * @retval None
  */
void adc_init(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H__ */

