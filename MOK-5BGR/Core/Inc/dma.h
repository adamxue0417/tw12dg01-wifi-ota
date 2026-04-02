/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    dma.h
  * @brief   This file contains all the function prototypes for
  *          the dma.c file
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
#ifndef __DMA_H__
#define __DMA_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* DMA memory to memory transfer handles -------------------------------------*/

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/**
  * DMA Channel Assignments:
  * - Channel 1: USART5 RX (Temperature sensor 1)
  * - Channel 2: ADC1 (Voltage measurements)
  * - Channel 3: USART2 RX (Temperature sensor 2)
  * - Channel 4: USART1 TX (WiFi module transmit)
  * - Channel 5: USART1 RX (WiFi module receive)
  */

/* USER CODE END Private defines */

/**
  * @brief  DMA initialization function (STM32CubeMX generated)
  * @details Enables DMA1 clock and configures interrupt priorities
  * @param  None
  * @retval None
  */
void MX_DMA_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __DMA_H__ */

