/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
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
#include "usart.h"

/* USER CODE BEGIN 0 */

/* UART structure for legacy compatibility (if needed) */
USARTx_Define UART;

/* USER CODE END 0 */

/* UART handle structures - contain configuration and state information */
UART_HandleTypeDef huart1;  /* USART1: WiFi module (ESP8266 or similar) */
UART_HandleTypeDef huart2;  /* USART2: Temperature sensor 2 */
UART_HandleTypeDef huart5;  /* USART5: Temperature sensor 1 */

/* DMA handle structures for UART data transfers */
DMA_HandleTypeDef hdma_usart1_rx;  /* DMA for USART1 receive */
DMA_HandleTypeDef hdma_usart1_tx;  /* DMA for USART1 transmit */
DMA_HandleTypeDef hdma_usart2_rx;  /* DMA for USART2 receive */
DMA_HandleTypeDef hdma_usart5_rx;  /* DMA for USART5 receive */

/**
  * @brief  Initializes USART1 peripheral (WiFi module communication)
  * @details Configures USART1 with the following settings:
  *          - Baud rate: 115200
  *          - Data bits: 8
  *          - Stop bits: 1
  *          - Parity: None
  *          - Hardware flow control: None
  * @param  None
  * @retval None
  */
void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  /* Set UART instance to USART1 */
  huart1.Instance = USART1;

  /* Baud rate: 115200 bps (suitable for WiFi module communication) */
  huart1.Init.BaudRate = 115200;

  /* Word length: 8 data bits */
  huart1.Init.WordLength = UART_WORDLENGTH_8B;

  /* Stop bits: 1 stop bit */
  huart1.Init.StopBits = UART_STOPBITS_1;

  /* Parity: none (no parity checking) */
  huart1.Init.Parity = UART_PARITY_NONE;

  /* Mode: transmit and receive enabled */
  huart1.Init.Mode = UART_MODE_TX_RX;

  /* Hardware flow control: none (no RTS/CTS) */
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;

  /* Oversampling: 16 times (standard oversampling for accurate baud rate) */
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;

  /* One bit sampling: disabled (use 3-sample majority vote) */
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;

  /* Advanced features: not initialized */
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;

  /* Initialize USART1 with above configuration */
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}
/* USART2 init function */

void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */
//HAL_UART_Receive_IT(&huart2, (uint8_t *)&U2_Data, 1);
  /* USER CODE END USART2_Init 2 */

}
/* USART5 init function */

void MX_USART5_UART_Init(void)
{

  /* USER CODE BEGIN USART5_Init 0 */

  /* USER CODE END USART5_Init 0 */

  /* USER CODE BEGIN USART5_Init 1 */

  /* USER CODE END USART5_Init 1 */
  huart5.Instance = USART5;
  huart5.Init.BaudRate = 9600;
  huart5.Init.WordLength = UART_WORDLENGTH_8B;
  huart5.Init.StopBits = UART_STOPBITS_1;
  huart5.Init.Parity = UART_PARITY_NONE;
  huart5.Init.Mode = UART_MODE_TX_RX;
  huart5.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart5.Init.OverSampling = UART_OVERSAMPLING_16;
  huart5.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart5.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart5) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART5_Init 2 */
//HAL_UART_Receive_IT(&huart5, (uint8_t *)&U5_Data, 1);//���������жϣ�ÿ�ζ�ȡһ���ֽڽ����ж�
  /* USER CODE END USART5_Init 2 */

}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    /* USART1 clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = wifi_rx_Pin|wifi_tx_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF1_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART1 DMA Init */
    /* USART1_RX Init */
    hdma_usart1_rx.Instance = DMA1_Channel5;
    hdma_usart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_rx.Init.Mode = DMA_NORMAL;
    hdma_usart1_rx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart1_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_DMA1_REMAP(HAL_DMA1_CH5_USART1_RX);

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart1_rx);

    /* USART1_TX Init */
    hdma_usart1_tx.Instance = DMA1_Channel4;
    hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_tx.Init.Mode = DMA_NORMAL;
    hdma_usart1_tx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart1_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_DMA1_REMAP(HAL_DMA1_CH4_USART1_TX);

    __HAL_LINKDMA(uartHandle,hdmatx,hdma_usart1_tx);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }
  else if(uartHandle->Instance==USART2)
  {
  /* USER CODE BEGIN USART2_MspInit 0 */

  /* USER CODE END USART2_MspInit 0 */
    /* USART2 clock enable */
    __HAL_RCC_USART2_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF1_USART2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART2 DMA Init */
    /* USART2_RX Init */
    hdma_usart2_rx.Instance = DMA1_Channel3;
    hdma_usart2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart2_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart2_rx.Init.Mode = DMA_CIRCULAR;  // 修改为循环模式，适合持续接收
    hdma_usart2_rx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart2_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_DMA1_REMAP(HAL_DMA1_CH3_USART2_RX);

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart2_rx);

    /* USART2 interrupt Init */
    HAL_NVIC_SetPriority(USART2_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);
  /* USER CODE BEGIN USART2_MspInit 1 */

  /* USER CODE END USART2_MspInit 1 */
  }
  else if(uartHandle->Instance==USART5)
  {
  /* USER CODE BEGIN USART5_MspInit 0 */

  /* USER CODE END USART5_MspInit 0 */
    /* USART5 clock enable */
    __HAL_RCC_USART5_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**USART5 GPIO Configuration
    PB3     ------> USART5_TX
    PB4     ------> USART5_RX
    */
    GPIO_InitStruct.Pin = temp1_rx_Pin|temp1_tx_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_USART5;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* USART5 DMA Init */
    /* USART5_RX Init */
    hdma_usart5_rx.Instance = DMA1_Channel1;
    hdma_usart5_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart5_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart5_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart5_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart5_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart5_rx.Init.Mode = DMA_CIRCULAR;  // 修改为循环模式，适合持续接收
    hdma_usart5_rx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart5_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_DMA1_REMAP(HAL_DMA1_CH1_USART5_RX);

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart5_rx);

    /* USART5 interrupt Init */
    HAL_NVIC_SetPriority(USART3_6_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(USART3_6_IRQn);
  /* USER CODE BEGIN USART5_MspInit 1 */

  /* USER CODE END USART5_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOA, wifi_rx_Pin|wifi_tx_Pin);

    /* USART1 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);
    HAL_DMA_DeInit(uartHandle->hdmatx);

    /* USART1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
  else if(uartHandle->Instance==USART2)
  {
  /* USER CODE BEGIN USART2_MspDeInit 0 */

  /* USER CODE END USART2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART2_CLK_DISABLE();

    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_2|GPIO_PIN_3);

    /* USART2 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);

    /* USART2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART2_IRQn);
  /* USER CODE BEGIN USART2_MspDeInit 1 */

  /* USER CODE END USART2_MspDeInit 1 */
  }
  else if(uartHandle->Instance==USART5)
  {
  /* USER CODE BEGIN USART5_MspDeInit 0 */

  /* USER CODE END USART5_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART5_CLK_DISABLE();

    /**USART5 GPIO Configuration
    PB3     ------> USART5_TX
    PB4     ------> USART5_RX
    */
    HAL_GPIO_DeInit(GPIOB, temp1_rx_Pin|temp1_tx_Pin);

    /* USART5 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);

    /* USART5 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART3_6_IRQn);
  /* USER CODE BEGIN USART5_MspDeInit 1 */

  /* USER CODE END USART5_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* Communication structures for each UART */
TypeDefCOM COM1, COM2, COM5;  /* COM1: WiFi, COM2: Temp sensor 2, COM5: Temp sensor 1 */

/**
  * @brief  Initializes all communication interfaces
  * @details Sets up UART DMA reception with IDLE line detection for:
  *          - USART1: WiFi module communication
  *          - USART2: Temperature sensor 2 (with DMA half-transfer and complete interrupts)
  *          - USART5: Temperature sensor 1 (with DMA half-transfer and complete interrupts)
  * @param  None
  * @retval None
  */
void com_init(void)
{
	/* USART1 (WiFi module) initialization */
	/* Enable UART IDLE line interrupt (detects end of frame) */
	__HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);
	/* Start DMA reception into COM1 buffer */
	HAL_UART_Receive_DMA(&huart1, COM1.rxBuf, COM_RXSIZE);

	/* USART2 (Temperature sensor 2) initialization */
	/* Uses IDLE interrupt + periodic polling for continuous data reception */
	__HAL_UART_ENABLE_IT(&huart2, UART_IT_IDLE);
	/* Enable DMA half-transfer complete interrupt */
	__HAL_DMA_ENABLE_IT(&hdma_usart2_rx, DMA_IT_HT);
	/* Enable DMA transfer complete interrupt */
	__HAL_DMA_ENABLE_IT(&hdma_usart2_rx, DMA_IT_TC);
	/* Start DMA reception into COM2 buffer */
	HAL_UART_Receive_DMA(&huart2, COM2.rxBuf, COM_RXSIZE);

	/* USART5 (Temperature sensor 1) initialization */
	/* Uses IDLE interrupt + periodic polling for continuous data reception */
	__HAL_UART_ENABLE_IT(&huart5, UART_IT_IDLE);
	/* Enable DMA half-transfer complete interrupt */
	__HAL_DMA_ENABLE_IT(&hdma_usart5_rx, DMA_IT_HT);
	/* Enable DMA transfer complete interrupt */
	__HAL_DMA_ENABLE_IT(&hdma_usart5_rx, DMA_IT_TC);
	/* Start DMA reception into COM5 buffer */
	HAL_UART_Receive_DMA(&huart5, COM5.rxBuf, COM_RXSIZE);
}
/**
  * @brief  UART callback function for DMA reception with IDLE detection
  * @details This function is called from UART interrupt handlers to process
  *          IDLE line detection, which indicates the end of a data frame.
  *          It calculates the received data length and sets the data ready flag.
  * @param  huart: pointer to UART_HandleTypeDef structure
  * @param  hdma_uart: pointer to DMA_HandleTypeDef structure
  * @param  com: pointer to TypeDefCOM structure for storing received data
  * @retval None
  */
void _usart_callback(UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_uart, TypeDefCOM *com)
{
	uint32_t temp;
	static uint32_t irq_count = 0;      /* Debug: interrupt counter */
	static uint32_t idle_count = 0;     /* Debug: IDLE interrupt counter */

	irq_count++;  /* Debug: increment interrupt counter on each entry */

	/* Check if IDLE line interrupt flag is set (end of data frame) */
	if(__HAL_UART_GET_FLAG(huart, UART_FLAG_IDLE) != RESET)
	{
		idle_count++;  /* Debug: increment IDLE interrupt counter */

		/* Clear IDLE interrupt flag */
		__HAL_UART_CLEAR_IDLEFLAG(huart);

		/* Stop DMA transfer temporarily */
		HAL_UART_DMAStop(huart);

		/* Get remaining DMA transfer count */
		temp = __HAL_DMA_GET_COUNTER(hdma_uart);

		/* Calculate actual received data length */
		/* rxLen = total buffer size - remaining count */
		com->rxLen = COM_RXSIZE - temp;

		/* Set flag indicating data is ready for processing */
		com->rxFlag = 1;

		/* Restart DMA reception for next frame */
		HAL_UART_Receive_DMA(huart, com->rxBuf, COM_RXSIZE);
	}
}

/**
  * @brief  Periodic polling function to check DMA reception status
  * @details This function should be called periodically (e.g., every 10-100ms)
  *          to check if new data has been received via DMA. This is useful for
  *          continuous data streams where IDLE interrupts may not occur.
  *          Suitable for temperature sensors that continuously send data.
  * @param  huart: pointer to UART_HandleTypeDef structure
  * @param  hdma_uart: pointer to DMA_HandleTypeDef structure
  * @param  com: pointer to TypeDefCOM structure for storing received data
  * @retval None
  */
void uart_dma_poll_check(UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_uart, TypeDefCOM *com)
{
	static uint16_t last_pos2 = 0;  /* Last DMA position for USART2 */
	static uint16_t last_pos5 = 0;  /* Last DMA position for USART5 */
	uint16_t *last_pos;
	uint16_t current_pos;

	/* Select the appropriate position tracker based on UART instance */
	if(huart->Instance == USART2)
	{
		last_pos = &last_pos2;
	}
	else if(huart->Instance == USART5)
	{
		last_pos = &last_pos5;
	}
	else
	{
		/* Unsupported UART instance, exit */
		return;
	}

	/* Get current DMA position (number of bytes received) */
	current_pos = COM_RXSIZE - __HAL_DMA_GET_COUNTER(hdma_uart);

	/* If position hasn't changed, no new data has been received */
	if(current_pos == *last_pos)
	{
		return;
	}

	/* If previous data hasn't been processed yet, skip this check */
	if(com->rxFlag == 1)
	{
		return;
	}

	/* New data received and previous data has been processed */
	/* Store received data length (simplified: use current position as length) */
	com->rxLen = current_pos;

	/* Set flag indicating data is ready for processing */
	com->rxFlag = 1;

	/* Update last position tracker */
	*last_pos = current_pos;
}



uint16_t ErrCorrespondTime=0;
uint8_t U1_Data[2];
uint8_t U5_Data[2];
uint8_t  RX3_Buffer[U1_DMA_T_LEN];
uint8_t  RX5_Buffer[U1_DMA_T_LEN];
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)//�����жϻص�����
{
	static uint8_t UART2_StorageFlag=0;
	static uint8_t UART5_StorageFlag=0;
	if(huart->Instance == USART3)			//RS232ͨ��
	{
//		if(UART.USART3_RX_Cnt >= COM_RX1_Lenth)	{UART.USART3_RX_Cnt = 0;UART3_StorageFlag=0;}
//		if(U1_Data[0]==0x5A) {UART3_StorageFlag=1;ErrCorrespondTime=0;}
//		if(UART3_StorageFlag)RX3_Buffer[UART.USART3_RX_Cnt++] = U1_Data[0];

//		HAL_UART_Receive_IT(&huart3, (uint8_t *)&U1_Data, 1);//���������жϣ�ÿ�ζ�ȡһ���ֽڽ����ж�
//		UART.USART3_RX_TimeOut = TimeOutSet1;
	}
//	if(huart->Instance == USART2)
//	{
//		if(UART.USART2_RX_Cnt >= COM_RX2_Lenth)	{UART.USART2_RX_Cnt = 0;}
//		if(U2_Data[0]==0xAA) {UART2_StorageFlag=1;}
//		if(UART2_StorageFlag)RX2_Buffer[UART.USART2_RX_Cnt++] = U2_Data[0];

//		HAL_UART_Receive_IT(&huart2, (uint8_t *)&U2_Data, 1);//
//	}
//	if(huart->Instance == USART5)
//	{
//		if(UART.USART5_RX_Cnt >= COM_RX5_Lenth)	{UART.USART5_RX_Cnt = 0;}
//		if(U5_Data[0]==0xAA) {UART5_StorageFlag=1;}
//		if(UART5_StorageFlag)RX5_Buffer[UART.USART5_RX_Cnt++] = U5_Data[0];

//		HAL_UART_Receive_IT(&huart5, (uint8_t *)&U5_Data, 1);//
//	}
}
/**
  * @brief  Sends data through USART2 (Temperature sensor 2)
  * @details Transmits data using blocking mode with 800ms timeout.
  * @param  data: pointer to data buffer to send
  * @param  num: number of bytes to send
  * @retval None
  */
void USART2_SendData(uint8_t *data, uint16_t num)
{
	/* Transmit data with 800ms timeout */
	HAL_UART_Transmit(&huart2, (uint8_t*)data, num, 800);
}

/**
  * @brief  Sends data through USART5 (Temperature sensor 1)
  * @details Transmits data using blocking mode with 800ms timeout.
  * @param  data: pointer to data buffer to send
  * @param  num: number of bytes to send
  * @retval None
  */
void USART5_SendData(uint8_t *data, uint16_t num)
{
	/* Transmit data with 800ms timeout */
	HAL_UART_Transmit(&huart5, (uint8_t*)data, num, 800);
}
/**
  * @brief  Inverts bit order of an 8-bit value
  * @details Reverses the bit order of a byte.
  *          Example: 0b10011010 becomes 0b01011001
  *          This is used for CRC calculation in MODBUS protocol.
  * @param  DesBuf: pointer to destination buffer (output)
  * @param  SrcBuf: pointer to source buffer (input)
  * @retval None
  */
void InvertUint8(unsigned char *DesBuf, unsigned char *SrcBuf)
{
     int i;
     unsigned char temp = 0;

     /* Loop through each bit and reverse the order */
     for(i = 0; i < 8; i++)
     {
         /* If bit i is set in source */
         if(SrcBuf[0] & (1 << i))
         {
             /* Set bit (7-i) in destination */
             temp |= 1 << (7-i);
         }
     }

     /* Store inverted result */
     DesBuf[0] = temp;
}

/**
  * @brief  Inverts bit order of a 16-bit value
  * @details Reverses the bit order of a 16-bit word.
  *          Example: 0b1001101010110011 becomes 0b1100110101011001
  *          This is used for CRC calculation in MODBUS protocol.
  * @param  DesBuf: pointer to destination buffer (output)
  * @param  SrcBuf: pointer to source buffer (input)
  * @retval None
  */
void InvertUint16(unsigned short *DesBuf, unsigned short *SrcBuf)
{
	 int i;
	 unsigned short temp = 0;

	 /* Loop through each bit and reverse the order */
	 for(i = 0; i < 16; i++)
	 {
		/* If bit i is set in source */
		if(SrcBuf[0] & (1 << i))
		{
			/* Set bit (15-i) in destination */
			temp |= 1 << (15 - i);
		}
	 }

	 /* Store inverted result */
	 DesBuf[0] = temp;
}



/**
  * @brief  Calculates CRC16 checksum using MODBUS protocol
  * @details Computes a 16-bit CRC checksum according to MODBUS/RTU standard.
  *          - Initial value: 0xFFFF
  *          - Polynomial: 0x8005 (x^16 + x^15 + x^2 + 1)
  *          - Input and output bytes are bit-reversed
  * @param  puchMsg: pointer to message buffer (data to calculate CRC for)
  * @param  usDataLen: length of data in bytes
  * @retval 16-bit CRC checksum value
  */
unsigned short CRC16_MODBUS(unsigned char *puchMsg, unsigned int usDataLen)
{
     unsigned short wCRCin = 0xFFFF;  /* Initial CRC value */
     unsigned short wCPoly = 0x8005;  /* CRC polynomial */
     unsigned char wChar = 0;

     /* Process each byte in the message */
     while (usDataLen--)
     {
         /* Get next byte from message */
         wChar = *(puchMsg++);

         /* Invert bit order of input byte (MODBUS requirement) */
         InvertUint8(&wChar, &wChar);

         /* XOR the byte with high byte of CRC */
         wCRCin ^= (wChar << 8);

         /* Process each bit using CRC polynomial */
         for(int i = 0; i < 8; i++)
         {
             /* If MSB is 1, shift and XOR with polynomial */
             if(wCRCin & 0x8000)
             {
                 wCRCin = (wCRCin << 1) ^ wCPoly;
             }
             /* If MSB is 0, just shift left */
             else
             {
                 wCRCin = wCRCin << 1;
             }
         }
     }

     /* Invert bit order of final CRC result (MODBUS requirement) */
     InvertUint16(&wCRCin, &wCRCin);

     return (wCRCin);
} 



/**
  * @brief  Sends data through USART1 (WiFi module) using blocking transmit
  * @details Used by the WiFi APP / OTA protocol handler (wifi_app.c).
  *          The DMA channel is used for RX only; TX uses blocking mode to
  *          keep the OTA response timing simple and reliable.
  * @param  data: pointer to data buffer
  * @param  num:  number of bytes to send
  * @retval None
  */
void USART1_SendData(uint8_t *data, uint16_t num)
{
    HAL_UART_Transmit(&huart1, data, num, 1000);
}

void TFT_TX(void)
{

}



void TFT_UART_RX(void)
{

}




void MCU2_UART_TX(void)
{

}


void MCU2_UART_RX(void)
{

}



/* USER CODE END 1 */
