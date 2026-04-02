/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/**
  * @brief  Initializes all GPIO pins used in the application
  * @details Configures GPIO pins as:
  *          - Analog: ADC inputs
  *          - Input: Button/sensor inputs
  *          - Output: LEDs, control signals, communication interfaces
  *          - EXTI: External interrupt inputs
  * @param  None
  * @retval None
  */
void MX_GPIO_Init(void)
{

  /* GPIO initialization structure */
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Enable GPIO port clocks for all used ports */
  __HAL_RCC_GPIOC_CLK_ENABLE();  /* Enable GPIOC clock (LED) */
  __HAL_RCC_GPIOF_CLK_ENABLE();  /* Enable GPIOF clock (oscillator pins) */
  __HAL_RCC_GPIOA_CLK_ENABLE();  /* Enable GPIOA clock (ADC, USART, WiFi) */
  __HAL_RCC_GPIOB_CLK_ENABLE();  /* Enable GPIOB clock (I2C, SPI, control pins) */

  /* Configure initial output levels before setting pin modes */

  /* Set LED pin to LOW (LED off) */
  HAL_GPIO_WritePin(led_GPIO_Port, led_Pin, GPIO_PIN_RESET);

  /* Set GPIOB output pins to LOW (default state) */
  /* Pins: beep, data, clk, scl, sda, power_en, knob_en */
  HAL_GPIO_WritePin(GPIOB, beep_gpio_Pin|data_Pin|clk_Pin|scl_Pin
                          |sda_Pin|power_en_Pin|knob_en_Pin, GPIO_PIN_RESET);

  /* Set WiFi enable pin to LOW (WiFi module disabled) */
  HAL_GPIO_WritePin(wifi_en_GPIO_Port, wifi_en_Pin, GPIO_PIN_RESET);

  /* Configure PC13 as output pin for LED */
  GPIO_InitStruct.Pin = led_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;      /* Push-pull output mode */
  GPIO_InitStruct.Pull = GPIO_NOPULL;              /* No pull-up/pull-down */
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;     /* Low speed (sufficient for LED) */
  HAL_GPIO_Init(led_GPIO_Port, &GPIO_InitStruct);

  /* Configure GPIOB pins as output (control and communication pins) */
  /* PB2: beep_gpio - Buzzer control
     PB10: data - Data line (shift register or similar)
     PB11: clk - Clock line (shift register or similar)
     PB13: scl - I2C clock line
     PB14: sda - I2C data line
     PB15: power_en - Power enable control
     PB5: knob_en - Knob/rotary encoder enable */
  GPIO_InitStruct.Pin = beep_gpio_Pin|data_Pin|clk_Pin|scl_Pin
                          |sda_Pin|power_en_Pin|knob_en_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;      /* Push-pull output mode */
  GPIO_InitStruct.Pull = GPIO_NOPULL;              /* No pull-up/pull-down */
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;     /* Low speed */
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* Configure PA8 as input pin for power on detection */
  GPIO_InitStruct.Pin = power_on_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;          /* Input mode */
  GPIO_InitStruct.Pull = GPIO_NOPULL;              /* No pull-up/pull-down (external pull resistor) */
  HAL_GPIO_Init(power_on_GPIO_Port, &GPIO_InitStruct);

  /* Configure PA11 as output pin for WiFi module enable */
  GPIO_InitStruct.Pin = wifi_en_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;      /* Push-pull output mode */
  GPIO_InitStruct.Pull = GPIO_NOPULL;              /* No pull-up/pull-down */
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;     /* Low speed */
  HAL_GPIO_Init(wifi_en_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */
/**
  * @brief  External interrupt initialization function
  * @details Configures and enables EXTI0_1 interrupt line for GPIO external interrupts.
  *          This is used for detecting button presses or sensor signals on pins PA0 or PA1.
  * @param  None
  * @retval None
  * @note   The callback function HAL_GPIO_EXTI_Callback() is called when interrupt occurs
  */
void exit_init(void)
{
  /* Set interrupt priority for EXTI lines 0 and 1 (priority: 0, sub-priority: 1) */
  HAL_NVIC_SetPriority(EXTI0_1_IRQn, 0, 1);

  /* Enable EXTI0_1 interrupt in NVIC */
  HAL_NVIC_EnableIRQ(EXTI0_1_IRQn);
}

/* USER CODE END 2 */
