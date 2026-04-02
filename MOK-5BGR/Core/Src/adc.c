/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.c
  * @brief   This file provides code for the configuration
  *          of the ADC instances.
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
#include "adc.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* ADC handle structure - contains configuration and state information for ADC1 */
ADC_HandleTypeDef hadc;

/* DMA handle structure for ADC data transfer */
DMA_HandleTypeDef hdma_adc;

/**
  * @brief  Initializes ADC1 peripheral
  * @details Configures ADC1 with the following settings:
  *          - 12-bit resolution
  *          - Right-aligned data
  *          - Continuous conversion mode
  *          - DMA circular mode for automatic data transfer
  *          - Channels: ADC_IN0 (PA0) and ADC_IN1 (PA1)
  * @param  None
  * @retval None
  */
void MX_ADC_Init(void)
{

  /* USER CODE BEGIN ADC_Init 0 */

  /* USER CODE END ADC_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC_Init 1 */

  /* USER CODE END ADC_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion) */

  /* Set ADC instance to ADC1 */
  hadc.Instance = ADC1;

  /* ADC clock prescaler: divide PCLK by 4 (48MHz/4 = 12MHz ADC clock) */
  hadc.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;

  /* ADC resolution: 12-bit (0-4095) for maximum precision */
  hadc.Init.Resolution = ADC_RESOLUTION_12B;

  /* Data alignment: right-aligned (LSB justified) */
  hadc.Init.DataAlign = ADC_DATAALIGN_RIGHT;

  /* Scan mode: forward direction (channel 0 -> channel 1) */
  hadc.Init.ScanConvMode = ADC_SCAN_DIRECTION_FORWARD;

  /* End of conversion flag set at end of sequence (not after each conversion) */
  hadc.Init.EOCSelection = ADC_EOC_SEQ_CONV;

  /* Low power auto wait: disabled (no delay between conversions) */
  hadc.Init.LowPowerAutoWait = DISABLE;

  /* Low power auto power off: disabled (ADC stays on) */
  hadc.Init.LowPowerAutoPowerOff = DISABLE;

  /* Continuous conversion mode: enabled (ADC converts continuously) */
  hadc.Init.ContinuousConvMode = ENABLE;

  /* Discontinuous conversion mode: disabled (all channels converted in sequence) */
  hadc.Init.DiscontinuousConvMode = DISABLE;

  /* Trigger source: software trigger (conversion started by software) */
  hadc.Init.ExternalTrigConv = ADC_SOFTWARE_START;

  /* External trigger edge: none (no external trigger) */
  hadc.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;

  /* DMA continuous requests: enabled (DMA triggered for each conversion) */
  hadc.Init.DMAContinuousRequests = ENABLE;

  /* Overrun behavior: new data overwrites old data if not read */
  hadc.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;

  /* Initialize ADC with above configuration */
  if (HAL_ADC_Init(&hadc) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure ADC Channel 0 (PA0 - vbus_adc) to be converted */

  /* Select ADC Channel 0 (connected to PA0) */
  sConfig.Channel = ADC_CHANNEL_0;

  /* Set rank based on channel number in scan sequence */
  sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;

  /* Sampling time: 239.5 ADC clock cycles for accurate conversion */
  sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;

  /* Configure Channel 0 */
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure ADC Channel 1 (PA1 - bat_adc) to be converted */

  /* Select ADC Channel 1 (connected to PA1) */
  sConfig.Channel = ADC_CHANNEL_1;

  /* Configure Channel 1 (other settings remain the same) */
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC_Init 2 */

  /* USER CODE END ADC_Init 2 */

}

/**
  * @brief  ADC MSP initialization function
  * @details Initializes low-level hardware resources for ADC1:
  *          - Enables ADC1 and GPIO clocks
  *          - Configures GPIO pins as analog inputs
  *          - Configures and enables DMA for automatic data transfer
  * @param  adcHandle: pointer to ADC_HandleTypeDef structure
  * @retval None
  */
void HAL_ADC_MspInit(ADC_HandleTypeDef* adcHandle)
{

  /* GPIO initialization structure */
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  if(adcHandle->Instance==ADC1)
  {
  /* USER CODE BEGIN ADC1_MspInit 0 */

  /* USER CODE END ADC1_MspInit 0 */

    /* Enable ADC1 peripheral clock */
    __HAL_RCC_ADC1_CLK_ENABLE();

    /* Enable GPIOA clock for ADC input pins */
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /**ADC GPIO Configuration
    PA0     ------> ADC_IN0 (VBUS voltage measurement)
    PA1     ------> ADC_IN1 (Battery voltage measurement)
    */

    /* Configure PA0 and PA1 as analog input pins */
    GPIO_InitStruct.Pin = vbus_adc_Pin|bat_adc_Pin;

    /* Set GPIO mode to analog (no digital input/output) */
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;

    /* No pull-up or pull-down resistors (floating analog input) */
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    /* Initialize GPIOA pins with above configuration */
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* ADC1 DMA Initialization */
    /* Configure DMA Channel 2 for ADC data transfer */

    /* Set DMA instance to Channel 2 */
    hdma_adc.Instance = DMA1_Channel2;

    /* DMA direction: peripheral (ADC) to memory (RAM) */
    hdma_adc.Init.Direction = DMA_PERIPH_TO_MEMORY;

    /* Peripheral address increment: disabled (ADC data register is fixed) */
    hdma_adc.Init.PeriphInc = DMA_PINC_DISABLE;

    /* Memory address increment: enabled (store data in array sequentially) */
    hdma_adc.Init.MemInc = DMA_MINC_ENABLE;

    /* Peripheral data size: 16-bit (ADC data is 12-bit, but transferred as 16-bit) */
    hdma_adc.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;

    /* Memory data size: 16-bit (matches peripheral size) */
    hdma_adc.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;

    /* DMA mode: circular (automatically restart after transfer complete) */
    hdma_adc.Init.Mode = DMA_CIRCULAR;

    /* DMA priority: low */
    hdma_adc.Init.Priority = DMA_PRIORITY_LOW;

    /* Initialize DMA with above configuration */
    if (HAL_DMA_Init(&hdma_adc) != HAL_OK)
    {
      Error_Handler();
    }

    /* Remap DMA1 Channel 2 to ADC (STM32F0 specific) */
    __HAL_DMA1_REMAP(HAL_DMA1_CH2_ADC);

    /* Link DMA handle to ADC handle for HAL library */
    __HAL_LINKDMA(adcHandle, DMA_Handle, hdma_adc);

  /* USER CODE BEGIN ADC1_MspInit 1 */

  /* USER CODE END ADC1_MspInit 1 */
  }
}

/**
  * @brief  ADC MSP de-initialization function
  * @details De-initializes low-level hardware resources for ADC1:
  *          - Disables ADC1 clock
  *          - De-initializes GPIO pins
  *          - De-initializes DMA
  * @param  adcHandle: pointer to ADC_HandleTypeDef structure
  * @retval None
  */
void HAL_ADC_MspDeInit(ADC_HandleTypeDef* adcHandle)
{

  if(adcHandle->Instance==ADC1)
  {
  /* USER CODE BEGIN ADC1_MspDeInit 0 */

  /* USER CODE END ADC1_MspDeInit 0 */

    /* Disable ADC1 peripheral clock */
    __HAL_RCC_ADC1_CLK_DISABLE();

    /**ADC GPIO De-initialization
    PA0     ------> ADC_IN0 (VBUS voltage)
    PA1     ------> ADC_IN1 (Battery voltage)
    */
    /* Reset GPIO pins to default state */
    HAL_GPIO_DeInit(GPIOA, vbus_adc_Pin|bat_adc_Pin);

    /* De-initialize DMA for ADC1 */
    HAL_DMA_DeInit(adcHandle->DMA_Handle);

  /* USER CODE BEGIN ADC1_MspDeInit 1 */

  /* USER CODE END ADC1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
/* Array to store ADC conversion results [VBUS, Battery] */
uint16_t adc_value[2];

/**
  * @brief  Custom ADC initialization function
  * @details Performs the following initialization steps:
  *          1. Calibrates ADC for accurate measurements
  *          2. Starts ADC in DMA mode for automatic data transfer
  *          3. Starts ADC conversion
  * @param  None
  * @retval None
  */
void adc_init(void)
{
	/* Perform ADC calibration to improve accuracy */
	HAL_ADCEx_Calibration_Start(&hadc);

	/* Start ADC with DMA transfer to adc_value array */
	/* ADC_CHANNEL_CNT defines the number of channels to convert */
	HAL_ADC_Start_DMA(&hadc, (uint32_t *)adc_value, ADC_CHANNEL_CNT);

	/* Start ADC conversion */
	HAL_ADC_Start(&hadc);
}
/* USER CODE END 1 */
