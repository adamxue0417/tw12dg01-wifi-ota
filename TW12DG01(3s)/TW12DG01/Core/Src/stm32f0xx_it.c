/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f0xx_it.c
  * @brief   Interrupt Service Routines.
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
#include "main.h"
#include "stm32f0xx_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "config.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern DMA_HandleTypeDef hdma_adc;
extern TIM_HandleTypeDef htim3;
extern DMA_HandleTypeDef hdma_usart1_rx;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern DMA_HandleTypeDef hdma_usart2_rx;
extern DMA_HandleTypeDef hdma_usart5_rx;
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart5;
/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M0 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
  while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVC_IRQn 0 */

  /* USER CODE END SVC_IRQn 0 */
  /* USER CODE BEGIN SVC_IRQn 1 */

  /* USER CODE END SVC_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief  System tick timer interrupt handler
  * @details This interrupt occurs every 1ms (default SysTick configuration).
  *          It increments the HAL tick counter and calls various timing functions.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */

  /* USER CODE END SysTick_IRQn 0 */

  /* Increment HAL tick counter (1ms timebase for HAL_Delay and HAL_GetTick) */
  HAL_IncTick();

  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* Update task scheduler (1ms tick for cooperative task scheduler) */
  SCH_Update();

  /* Update startup time counter (used for startup sequence timing) */
  StartUpTimeFillIrq();

  /* Update shutdown time counter (used for shutdown sequence timing) */
  ShutdownTimeFillIrq();

  /* Update warning time counter (used for warning/alarm timing) */
  WarningTimeFillIrq();

  /* Update PID control time counter (used for PID control loop timing) */
  PidTimeFillIrq();

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F0xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f0xx.s).                    */
/******************************************************************************/

/**
  * @brief  DMA1 Channel 1 interrupt handler
  * @details Handles DMA transfer complete/half transfer/error interrupts for:
  *          - USART5 RX (temperature sensor 1 data reception)
  * @param  None
  * @retval None
  */
void DMA1_Channel1_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Channel1_IRQn 0 */

  /* USER CODE END DMA1_Channel1_IRQn 0 */

  /* Call HAL DMA interrupt handler for USART5 RX */
  HAL_DMA_IRQHandler(&hdma_usart5_rx);

  /* USER CODE BEGIN DMA1_Channel1_IRQn 1 */

  /* Clear ADC DMA start flag (indicates DMA transfer is complete) */
  ADC_Start_DMA_OVER = 0;

  /* USER CODE END DMA1_Channel1_IRQn 1 */
}

/**
  * @brief  DMA1 Channel 2 and 3 interrupt handler
  * @details Handles DMA transfer complete/half transfer/error interrupts for:
  *          - Channel 2: ADC data transfer (VBUS and battery voltage)
  *          - Channel 3: USART2 RX (temperature sensor 2 data reception)
  * @param  None
  * @retval None
  */
void DMA1_Channel2_3_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Channel2_3_IRQn 0 */

  /* USER CODE END DMA1_Channel2_3_IRQn 0 */

  /* Call HAL DMA interrupt handler for ADC */
  HAL_DMA_IRQHandler(&hdma_adc);

  /* Call HAL DMA interrupt handler for USART2 RX */
  HAL_DMA_IRQHandler(&hdma_usart2_rx);

  /* USER CODE BEGIN DMA1_Channel2_3_IRQn 1 */

  /* USER CODE END DMA1_Channel2_3_IRQn 1 */
}

/**
  * @brief  DMA1 Channel 4 and 5 interrupt handler
  * @details Handles DMA transfer complete/half transfer/error interrupts for:
  *          - Channel 4: USART1 TX (WiFi module data transmission)
  *          - Channel 5: USART1 RX (WiFi module data reception)
  * @param  None
  * @retval None
  */
void DMA1_Channel4_5_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Channel4_5_IRQn 0 */

  /* USER CODE END DMA1_Channel4_5_IRQn 0 */

  /* Call HAL DMA interrupt handler for USART1 TX */
  HAL_DMA_IRQHandler(&hdma_usart1_tx);

  /* Call HAL DMA interrupt handler for USART1 RX */
  HAL_DMA_IRQHandler(&hdma_usart1_rx);

  /* USER CODE BEGIN DMA1_Channel4_5_IRQn 1 */

  /* USER CODE END DMA1_Channel4_5_IRQn 1 */
}

/**
  * @brief  TIM3 global interrupt handler
  * @details Handles TIM3 update events (timer overflow every 100us).
  *          Calls HAL_TIM_PeriodElapsedCallback() for user processing.
  * @param  None
  * @retval None
  */
void TIM3_IRQHandler(void)
{
  /* USER CODE BEGIN TIM3_IRQn 0 */

  /* USER CODE END TIM3_IRQn 0 */

  /* Call HAL TIM interrupt handler (will call HAL_TIM_PeriodElapsedCallback) */
  HAL_TIM_IRQHandler(&htim3);

  /* USER CODE BEGIN TIM3_IRQn 1 */

  /* USER CODE END TIM3_IRQn 1 */
}

/**
  * @brief  USART1 global interrupt handler
  * @details Handles USART1 interrupts (WiFi module communication):
  *          - IDLE line detection (end of frame)
  *          - Receive buffer full
  *          - Transmit complete
  * @param  None
  * @retval None
  */
void USART1_IRQHandler(void)
{
  /* USER CODE BEGIN USART1_IRQn 0 */

  /* Call custom USART callback to handle IDLE interrupt and DMA */
  _usart_callback(&huart1, &hdma_usart1_rx, &COM1);

  /* USER CODE END USART1_IRQn 0 */

  /* Call HAL UART interrupt handler for standard UART interrupts */
  HAL_UART_IRQHandler(&huart1);

  /* USER CODE BEGIN USART1_IRQn 1 */

  /* USER CODE END USART1_IRQn 1 */
}

/**
  * @brief  USART2 global interrupt handler
  * @details Handles USART2 interrupts (temperature sensor 2 communication):
  *          - IDLE line detection (end of frame)
  *          - Receive buffer full
  *          - Transmit complete
  * @param  None
  * @retval None
  */
void USART2_IRQHandler(void)
{
  /* USER CODE BEGIN USART2_IRQn 0 */

  /* Call custom USART callback to handle IDLE interrupt and DMA */
  _usart_callback(&huart2, &hdma_usart2_rx, &COM2);

  /* USER CODE END USART2_IRQn 0 */

  /* Call HAL UART interrupt handler for standard UART interrupts */
  HAL_UART_IRQHandler(&huart2);

  /* USER CODE BEGIN USART2_IRQn 1 */

  /* USER CODE END USART2_IRQn 1 */
}

/**
  * @brief  USART3-6 global interrupt handler
  * @details Handles USART5 interrupts (temperature sensor 1 communication):
  *          - IDLE line detection (end of frame)
  *          - Receive buffer full
  *          - Transmit complete
  * @param  None
  * @retval None
  */
void USART3_6_IRQHandler(void)
{
  /* USER CODE BEGIN USART3_6_IRQn 0 */

  /* Call custom USART callback to handle IDLE interrupt and DMA for USART5 */
  _usart_callback(&huart5, &hdma_usart5_rx, &COM5);

  /* USER CODE END USART3_6_IRQn 0 */

  /* Call HAL UART interrupt handler for standard UART interrupts */
  HAL_UART_IRQHandler(&huart5);

  /* USER CODE BEGIN USART3_6_IRQn 1 */

  /* USER CODE END USART3_6_IRQn 1 */
}

/* USER CODE BEGIN 1 */
/**
  * @brief  Timer period elapsed callback function
  * @details This callback is called when a timer update event (overflow) occurs.
  *          For TIM3, this occurs every 100us (10kHz frequency).
  * @param  htim: pointer to TIM_HandleTypeDef structure
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	/* Check if the interrupt is from TIM3 */
	if(htim->Instance == TIM3)
	{
		/* TIM3 100us interrupt - Add user code here for periodic tasks */
		/* This runs at 10kHz rate (every 100 microseconds) */
	}
}

/**
  * @brief  GPIO external interrupt callback function
  * @details This callback is called when an external interrupt occurs on a GPIO pin.
  *          Used for detecting valve position feedback or button presses.
  * @param  GPIO_Pin: GPIO pin number that triggered the interrupt
  * @retval None
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{

}
/* USER CODE END 1 */
