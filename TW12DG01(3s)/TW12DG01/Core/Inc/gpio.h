/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.h
  * @brief   This file contains all the function prototypes for
  *          the gpio.c file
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
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/**
  * GPIO Pin Definitions (defined in main.h):
  * - PC13: LED indicator
  * - PA0: VBUS ADC input (voltage measurement)
  * - PA1: Battery ADC input (voltage measurement)
  * - PB2: Beep/buzzer control
  * - PB10: Data line (shift register or display)
  * - PB11: Clock line (shift register or display)
  * - PB13: I2C SCL (clock)
  * - PB14: I2C SDA (data)
  * - PB15: Power enable control
  * - PA8: Power on detection input
  * - PA9/PA10: USART1 (WiFi module)
  * - PA11: WiFi enable control
  * - PB3/PB4: USART5 (Temperature sensor 1)
  * - PB5: Knob/encoder enable
  */

/* USER CODE END Private defines */

/**
  * @brief  GPIO initialization function (STM32CubeMX generated)
  * @details Configures all GPIO pins for the application
  * @param  None
  * @retval None
  */
void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */

/**
  * @brief  External interrupt initialization
  * @details Enables EXTI0_1 interrupts for GPIO pins
  * @param  None
  * @retval None
  */
void exit_init(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

