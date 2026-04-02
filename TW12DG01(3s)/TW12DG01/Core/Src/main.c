/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "config.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* Global variable to track power status (0 = off, 1 = on) */
u8 power_status = 0;

/* USER CODE END PTD */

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
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();        /* Initialize GPIO pins (LEDs, buttons, I2C, etc.) */
  MX_DMA_Init();         /* Initialize DMA controller for data transfers */
  MX_ADC_Init();         /* Initialize ADC for voltage measurements */
  MX_USART1_UART_Init(); /* Initialize USART1 (WiFi module) */
  MX_USART2_UART_Init(); /* Initialize USART2 (temperature sensor 2) */
  MX_TIM3_Init();        /* Initialize TIM3 (100us timer) */
  MX_USART5_UART_Init(); /* Initialize USART5 (temperature sensor 1) */

  /* USER CODE BEGIN 2 */





  /* Start ADC calibration and continuous conversion with DMA */
  adc_init();

  /* Initialize communication interfaces (UART DMA with IDLE interrupt) */
  com_init();

  /* Initialize system data structures and variables */
  SysDataInit();

  /* Turn on LCD power */
  LCD_POWER_ON;

  /* Enable rotary knob/encoder */
  knob_en;
	
	WiFi_en;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  /* Add tasks to cooperative scheduler */
  /* Task: LED indicator control, initial delay: 0ms, period: 1000ms (1Hz) */
  SCH_Add_Task(LedTask, 0, 1000);

  /* Task: Key/button scanning, initial delay: 0ms, period: 10ms (100Hz) */
  SCH_Add_Task(KeyScan, 0, 10);

  /* Task: Buzzer control, initial delay: 0ms, period: 10ms (100Hz) */
  SCH_Add_Task(BuzzTask, 0, 10);

  /* Task: Main control logic, initial delay: 0ms, period: 100ms (10Hz) */
  SCH_Add_Task(MainControl, 0, 100);

  /* Task: WiFi APP/OTA protocol handler, period: 10ms */
  /* Must run at 10ms to respond to WiFi module before its packet timeout */
  SCH_Add_Task(WifiAppTask, 0, 10);

  /* Enter main infinite loop */
  while(1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

    /* Dispatch and execute scheduled tasks */
    /* This function checks which tasks are ready and executes them */
    SCH_Dispatch_Tasks();	
  }
  /* USER CODE END 3 */
}

/**
  * @brief  System Clock Configuration
  * @details Configures the system clock to 48MHz using:
  *          - HSI (8MHz internal oscillator)
  *          - PLL multiplier x6 (8MHz * 6 = 48MHz)
  *          - AHB prescaler /1 (HCLK = 48MHz)
  *          - APB1 prescaler /1 (PCLK1 = 48MHz)
  * @param  None
  * @retval None
  */
void SystemClock_Config(void)
{
  /* Oscillator configuration structure */
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  /* Clock configuration structure */
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  /* Peripheral clock configuration structure */
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initialize oscillators (HSI and PLL) */

  /* Use HSI (High Speed Internal) 8MHz oscillator */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;

  /* Enable HSI oscillator */
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;

  /* Use default HSI calibration value */
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;

  /* Enable PLL */
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;

  /* PLL source: HSI oscillator */
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;

  /* PLL multiplier: x6 (8MHz HSI * 6 = 48MHz) */
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL6;

  /* PLL predivider: /1 (no division) */
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;

  /* Apply oscillator configuration */
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initialize CPU, AHB and APB bus clocks */

  /* Configure SYSCLK, HCLK, and PCLK1 */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;

  /* System clock source: PLL (48MHz) */
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;

  /* AHB prescaler: /1 (HCLK = 48MHz, used for CPU, memory, DMA) */
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;

  /* APB1 prescaler: /1 (PCLK1 = 48MHz, used for timers, UART, I2C, etc.) */
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  /* Apply clock configuration with 1 Flash wait state for 48MHz operation */
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure peripheral clocks */
  /* Select clock source for USART1 peripheral */
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1;

  /* USART1 clock source: PCLK1 (48MHz) */
  PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK1;

  /* Apply peripheral clock configuration */
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  Error handler function
  * @details This function is executed when an error occurs during initialization
  *          or operation. It disables all interrupts and enters an infinite loop.
  * @param  None
  * @retval None (never returns)
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */

  /* Disable all interrupts to prevent further code execution */
  __disable_irq();

  /* Enter infinite loop - system halted due to error */
  /* In production, this could be modified to: */
  /* - Log error information */
  /* - Attempt system recovery */
  /* - Trigger a watchdog reset */
  while (1)
  {
  }

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
