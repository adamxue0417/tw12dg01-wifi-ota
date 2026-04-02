/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f0xx_it.h
  * @brief   This file contains the headers of the interrupt handlers.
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
#ifndef __STM32F0xx_IT_H
#define __STM32F0xx_IT_H

#ifdef __cplusplus
 extern "C" {
#endif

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

/* Cortex-M0 core exception handlers */
void NMI_Handler(void);           /* Non-maskable interrupt handler */
void HardFault_Handler(void);     /* Hard fault exception handler */
void SVC_Handler(void);           /* System service call handler */
void PendSV_Handler(void);        /* Pendable service request handler */
void SysTick_Handler(void);       /* SysTick timer interrupt (1ms) */

/* STM32F0 peripheral interrupt handlers */
void DMA1_Channel1_IRQHandler(void);    /* DMA Channel 1 (USART5 RX) */
void DMA1_Channel2_3_IRQHandler(void);  /* DMA Channel 2 (ADC) and 3 (USART2 RX) */
void DMA1_Channel4_5_IRQHandler(void);  /* DMA Channel 4 (USART1 TX) and 5 (USART1 RX) */
void TIM3_IRQHandler(void);             /* TIM3 timer interrupt (100us periodic) */
void USART1_IRQHandler(void);           /* USART1 interrupt (WiFi module) */
void USART2_IRQHandler(void);           /* USART2 interrupt (Temperature sensor 2) */
void USART3_6_IRQHandler(void);         /* USART3-6 interrupt (USART5 Temperature sensor 1) */

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

#ifdef __cplusplus
}
#endif

#endif /* __STM32F0xx_IT_H */
