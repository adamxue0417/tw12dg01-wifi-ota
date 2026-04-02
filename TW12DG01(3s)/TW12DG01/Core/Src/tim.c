/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.c
  * @brief   This file provides code for the configuration
  *          of the TIM instances.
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
#include "tim.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* TIM3 handle structure - contains configuration and state information for TIM3 */
TIM_HandleTypeDef htim3;

/**
  * @brief  Initializes TIM3 timer peripheral
  * @details Configures TIM3 as a basic timer with the following settings:
  *          - Prescaler: 47 (48MHz / 48 = 1MHz timer clock)
  *          - Period: 99 (100 counts for 1MHz / 100 = 10kHz overflow, 100us period)
  *          - Counter mode: Up-counting
  *          - Clock division: No division
  * @param  None
  * @retval None
  */
void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  /* Clock source configuration structure for TIM3 */
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  /* Master mode configuration structure for TIM3 */
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */

  /* Configure TIM3 instance */
  htim3.Instance = TIM3;

  /* Set prescaler to 47 (divides clock by 48 to get 1MHz timer clock) */
  htim3.Init.Prescaler = 47;

  /* Set counter to count upward (0 to Period) */
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;

  /* Set auto-reload value to 99 (timer overflows every 100 counts = 100us) */
  htim3.Init.Period = 99;

  /* No clock division between timer clock and digital filter inputs */
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;

  /* Enable auto-reload preload register (shadow register for Period value) */
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

  /* Initialize TIM3 in basic timer mode */
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure TIM3 to use internal clock source (default) */
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure TIM3 master mode - no trigger output */
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  /* Disable master/slave mode */
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN TIM3_Init 2 */
  /* Start TIM3 PWM output on Channel 1 */
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief  TIM3 MSP (MCU Support Package) initialization function
  * @details Initializes low-level hardware resources for TIM3:
  *          - Enables TIM3 peripheral clock
  *          - Configures and enables TIM3 interrupt
  * @param  tim_baseHandle: pointer to TIM_HandleTypeDef structure
  * @retval None
  */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspInit 0 */

  /* USER CODE END TIM3_MspInit 0 */

    /* Enable TIM3 peripheral clock from RCC */
    __HAL_RCC_TIM3_CLK_ENABLE();

    /* Configure TIM3 interrupt priority (highest priority: 0, 0) */
    HAL_NVIC_SetPriority(TIM3_IRQn, 0, 0);

    /* Enable TIM3 interrupt in NVIC (Nested Vectored Interrupt Controller) */
    HAL_NVIC_EnableIRQ(TIM3_IRQn);

  /* USER CODE BEGIN TIM3_MspInit 1 */

  /* USER CODE END TIM3_MspInit 1 */
  }
}

/**
  * @brief  TIM3 MSP de-initialization function
  * @details De-initializes low-level hardware resources for TIM3:
  *          - Disables TIM3 peripheral clock
  *          - Disables TIM3 interrupt
  * @param  tim_baseHandle: pointer to TIM_HandleTypeDef structure
  * @retval None
  */
void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspDeInit 0 */

  /* USER CODE END TIM3_MspDeInit 0 */

    /* Disable TIM3 peripheral clock */
    __HAL_RCC_TIM3_CLK_DISABLE();

    /* Disable TIM3 interrupt in NVIC */
    HAL_NVIC_DisableIRQ(TIM3_IRQn);

  /* USER CODE BEGIN TIM3_MspDeInit 1 */

  /* USER CODE END TIM3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
/**
  * @brief  Custom TIM3 initialization function
  * @details Starts TIM3 in interrupt mode. The timer will generate
  *          interrupts every 100us (10kHz) based on the configuration.
  * @param  None
  * @retval None
  */
void tim_init(void)
{
	/* Start TIM3 with interrupt generation enabled */
	if(HAL_TIM_Base_Start_IT(&htim3) != HAL_OK)
	{
		/* Error occurred during timer start */
		Error_Handler();
	}
}

/* USER CODE END 1 */
