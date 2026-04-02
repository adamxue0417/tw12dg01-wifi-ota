/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f0xx_hal.h"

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

/**
  * @brief  Error handler function
  * @details Called when initialization or runtime error occurs
  * @param  None
  * @retval None (never returns)
  */
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* LED indicator pin (PC13) */
#define led_Pin GPIO_PIN_13
#define led_GPIO_Port GPIOC

/* VBUS voltage ADC input (PA0 - ADC Channel 0) */
#define vbus_adc_Pin GPIO_PIN_0
#define vbus_adc_GPIO_Port GPIOA

/* Battery voltage ADC input (PA1 - ADC Channel 1) */
#define bat_adc_Pin GPIO_PIN_1
#define bat_adc_GPIO_Port GPIOA

/* Buzzer/beeper control pin (PB2) */
#define beep_gpio_Pin GPIO_PIN_2
#define beep_gpio_GPIO_Port GPIOB

/* Data line for shift register or display (PB10) */
#define data_Pin GPIO_PIN_10
#define data_GPIO_Port GPIOB

/* Clock line for shift register or display (PB11) */
#define clk_Pin GPIO_PIN_11
#define clk_GPIO_Port GPIOB

/* I2C clock line (PB13) */
#define scl_Pin GPIO_PIN_13
#define scl_GPIO_Port GPIOB

/* I2C data line (PB14) */
#define sda_Pin GPIO_PIN_14
#define sda_GPIO_Port GPIOB

/* Power enable control pin (PB15) */
#define power_en_Pin GPIO_PIN_15
#define power_en_GPIO_Port GPIOB

/* Power on detection input (PA8) */
#define power_on_Pin GPIO_PIN_8
#define power_on_GPIO_Port GPIOA

/* WiFi module RX pin (PA9 - USART1_TX) */
#define wifi_rx_Pin GPIO_PIN_9
#define wifi_rx_GPIO_Port GPIOA

/* WiFi module TX pin (PA10 - USART1_RX) */
#define wifi_tx_Pin GPIO_PIN_10
#define wifi_tx_GPIO_Port GPIOA

/* WiFi module enable control pin (PA11) */
#define wifi_en_Pin GPIO_PIN_11
#define wifi_en_GPIO_Port GPIOA

/* Temperature sensor 1 RX pin (PB3 - USART5_TX) */
#define temp1_rx_Pin GPIO_PIN_3
#define temp1_rx_GPIO_Port GPIOB

/* Temperature sensor 1 TX pin (PB4 - USART5_RX) */
#define temp1_tx_Pin GPIO_PIN_4
#define temp1_tx_GPIO_Port GPIOB

/* Rotary knob/encoder enable pin (PB5) */
#define knob_en_Pin GPIO_PIN_5
#define knob_en_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
