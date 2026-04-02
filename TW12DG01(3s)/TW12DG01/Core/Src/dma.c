/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    dma.c
  * @brief   This file provides code for the configuration
  *          of all the requested memory to memory DMA transfers.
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

/* Includes ------------------------------------------------------------------*/
#include "dma.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure DMA                                                              */
/*----------------------------------------------------------------------------*/

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/**
  * @brief  Initializes DMA controller
  * @details Enables DMA1 clock and configures DMA channel interrupts.
  *          DMA channels are used for:
  *          - Channel 1: USART5 RX (temperature sensor 1)
  *          - Channel 2: ADC data transfer
  *          - Channel 3: USART2 RX (temperature sensor 2)
  *          - Channel 4: USART1 TX (WiFi module)
  *          - Channel 5: USART1 RX (WiFi module)
  * @param  None
  * @retval None
  */
void MX_DMA_Init(void)
{

  /* Enable DMA1 controller clock */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt initialization */

  /* DMA1_Channel1 interrupt configuration (USART5 RX) */
  /* Set interrupt priority to highest (0, 0) */
  HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 0, 0);
  /* Enable DMA1 Channel 1 interrupt in NVIC */
  HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);

  /* DMA1_Channel2_3 interrupt configuration (ADC and USART2 RX) */
  /* Set interrupt priority to highest (0, 0) */
  HAL_NVIC_SetPriority(DMA1_Channel2_3_IRQn, 0, 0);
  /* Enable DMA1 Channel 2 and 3 interrupt in NVIC */
  HAL_NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);

  /* DMA1_Channel4_5 interrupt configuration (USART1 TX and RX) */
  /* Set interrupt priority to highest (0, 0) */
  HAL_NVIC_SetPriority(DMA1_Channel4_5_IRQn, 0, 0);
  /* Enable DMA1 Channel 4 and 5 interrupt in NVIC */
  HAL_NVIC_EnableIRQ(DMA1_Channel4_5_IRQn);

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */

