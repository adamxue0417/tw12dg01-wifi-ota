/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.h
  * @brief   This file contains all the function prototypes for
  *          the usart.c file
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
#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#include "config.h"

/* USER CODE END Includes */

/* External UART handles - defined in usart.c */
extern UART_HandleTypeDef huart1;  /* USART1: WiFi module (115200 baud) */
extern UART_HandleTypeDef huart2;  /* USART2: Temperature sensor 2 (9600 baud) */
extern UART_HandleTypeDef huart5;  /* USART5: Temperature sensor 1 (9600 baud) */

/* External DMA handles for UART data transfers */
extern DMA_HandleTypeDef hdma_usart1_rx;  /* DMA for USART1 receive */
extern DMA_HandleTypeDef hdma_usart1_tx;  /* DMA for USART1 transmit */
extern DMA_HandleTypeDef hdma_usart2_rx;  /* DMA for USART2 receive */
extern DMA_HandleTypeDef hdma_usart5_rx;  /* DMA for USART5 receive */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
  * @brief  USART1 initialization function (STM32CubeMX generated)
  * @details Configures USART1 for WiFi module (115200 baud, 8N1)
  * @param  None
  * @retval None
  */
void MX_USART1_UART_Init(void);

/**
  * @brief  USART2 initialization function (STM32CubeMX generated)
  * @details Configures USART2 for temperature sensor (9600 baud, 8N1)
  * @param  None
  * @retval None
  */
void MX_USART2_UART_Init(void);

/**
  * @brief  USART5 initialization function (STM32CubeMX generated)
  * @details Configures USART5 for temperature sensor (9600 baud, 8N1)
  * @param  None
  * @retval None
  */
void MX_USART5_UART_Init(void);

/* USER CODE BEGIN Prototypes */

/* Receive buffer size for DMA (1280 bytes for each UART) */
#define COM_RXSIZE  1280

/**
  * @brief  Legacy UART structure (for backward compatibility)
  * @note   This structure is kept for compatibility but may not be actively used
  */
typedef struct
{
	uint8_t  USART2_RX_Cnt;        /* USART2 receive byte counter */
	uint16_t USART2_RX_TimeOut;    /* USART2 receive timeout counter */
	uint8_t  USART5_RX_Cnt;        /* USART5 receive byte counter */
	uint16_t USART5_RX_TimeOut;    /* USART5 receive timeout counter */
} USARTx_Define;

/* External legacy UART structure */
extern USARTx_Define UART;

/* DMA buffer length definitions */
#define U1_DMA_T_LEN      20     /* UART1 DMA transmit buffer length */
#define U1_DMA_R_LEN      20     /* UART1 DMA receive buffer length */
#define COM_RX1_Lenth     12     /* COM1 receive length */
#define TimeOutSet1       10     /* Timeout setting (ms) */
#define COM_RX2_Lenth     20     /* COM2 receive length */
#define COM_RX5_Lenth     20     /* COM5 receive length */

/**
  * @brief  Communication structure for UART DMA reception
  * @details Stores receive buffer, length, and status flag for each UART
  */
typedef struct
{
	uint8_t  rxBuf[COM_RXSIZE];  /* Receive buffer (1280 bytes) */
	uint16_t rxLen;              /* Number of bytes received */
	uint8_t  rxFlag;             /* Data ready flag (1 = data ready, 0 = no data) */
} TypeDefCOM;

/* External communication structures for each UART */
extern TypeDefCOM COM1, COM2, COM5;  /* COM1: WiFi, COM2: Temp2, COM5: Temp1 */

/* External single-byte data buffers */
extern uint8_t U1_Data[2];  /* Single byte data buffer for USART1 */
extern uint8_t U5_Data[2];  /* Single byte data buffer for USART5 */

/**
  * @brief  Initialize all communication interfaces
  * @details Sets up UART DMA with IDLE interrupt detection
  * @param  None
  * @retval None
  */
void com_init(void);

/**
  * @brief  UART callback for IDLE interrupt handling
  * @param  huart: UART handle
  * @param  hdma_uart: DMA handle
  * @param  com: Communication structure
  * @retval None
  */
void _usart_callback(UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_uart, TypeDefCOM *com);

/**
  * @brief  Periodic DMA polling check for continuous data reception
  * @param  huart: UART handle
  * @param  hdma_uart: DMA handle
  * @param  com: Communication structure
  * @retval None
  */
void uart_dma_poll_check(UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_uart, TypeDefCOM *com);

/**
  * @brief  TFT display UART receive processing
  * @retval None
  */
void TFT_UART_RX(void);

/**
  * @brief  TFT display UART transmit function
  * @retval None
  */
void TFT_TX(void);

/**
  * @brief  MCU2 UART transmit function
  * @retval None
  */
void MCU2_UART_TX(void);

/**
  * @brief  Send data through USART1 (WiFi module)
  * @details Blocking transmit used by wifi_app.c for APP/OTA responses.
  * @param  data: Data buffer pointer
  * @param  num: Number of bytes to send
  * @retval None
  */
void USART1_SendData(uint8_t *data, uint16_t num);

/**
  * @brief  Send data through USART2
  * @param  data: Data buffer pointer
  * @param  num: Number of bytes to send
  * @retval None
  */
void USART2_SendData(uint8_t *data, uint16_t num);

/**
  * @brief  Send data through USART5
  * @param  data: Data buffer pointer
  * @param  num: Number of bytes to send
  * @retval None
  */
void USART5_SendData(uint8_t *data, uint16_t num);

/* External error correspondence timeout counter */
extern uint16_t ErrCorrespondTime;

/**
  * @brief  MCU2 UART receive processing
  * @retval None
  */
void MCU2_UART_RX(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */

