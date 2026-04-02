/******************************************************************************
 * @file    config.h
 * @brief   Main Configuration Header File for Grill Control System
 * @details Central configuration file containing:
 *          - Type definitions
 *          - System-wide constants and macros
 *          - Hardware interface definitions (GPIO, timers, etc.)
 *          - Global structure definitions
 *          - Include all BSP module headers
 ******************************************************************************/
#ifndef		__CONFIG_H__
#define		__CONFIG_H__

/******************** Standard Library Headers ********************/
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "main.h"

/******************** Data Type Definitions ***********************/
typedef unsigned char	u8;      /* 8-bit unsigned integer */
typedef signed char		int8;    /* 8-bit signed integer */
typedef unsigned int	u16;     /* 16-bit unsigned integer */
typedef signed int		int16;   /* 16-bit signed integer */
typedef unsigned long 	u32;     /* 32-bit unsigned integer */
typedef signed long 	int32;   /* 32-bit signed integer */

/******************** BSP Module Headers **************************/
#include "adc.h"
#include "test.h"
#include "stdint.h"
#include "lcd_tm1640.h"
#include "ec11.h"
#include "stdio.h"
#include "led.h"
#include "tim.h"
#include "buzz.h"
#include "hx711.h"
#include "bh66f5242.h"
#include "key_tm6108.h"
#include "start_up.h"
#include "rtd_temp_control.h"
#include "rtd_temp_set.h"
#include "shutdown.h"
#include "warning.h"
#include "main_control.h"
#include "delay.h"
#include "TaskScheduler.h"
#include "usart.h"
#include "iap.h"
#include "wifi_app.h"

/******************** System Configuration Constants **************/
#define version                    "100"         /* Firmware version string */
#define ShutdownTime                30*60        /* Shutdown cooldown time: 30 minutes (in seconds) */

/* Temperature Setpoint Limits */
#define InTempSetMin                50           /* Minimum grill temperature setpoint (50°F) */
#define InTempSetMax                250          /* Maximum grill temperature setpoint (250°F) */
#define WarningTemp_ErH             960          /* High temperature warning threshold (960°F) */

/* Temperature Unit Definitions */
#define UnitF                       0            /* Fahrenheit unit selector */
#define UnitC                       1            /* Celsius unit selector */

/* Temperature Sensor Thresholds */
#define ThermocoupleWarningValue    120          /* Thermocouple warning temperature (120°F) */

/* Temperature Channel Definitions */
#define InTemp_channel              0            /* Internal RTD temperature channel index */
#define Thermocouple1_channel       1            /* Thermocouple 1 channel index */
#define Thermocouple2_channel       2            /* Thermocouple 2 channel index */
#define Thermocouple3_channel       3            /* Thermocouple 3 channel index */


/******************** GPIO Hardware Interface Macros **************/

/* LED Indicator */
#define led_toggle        			  HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13)  /* Toggle status LED */

/* Buzzer Control */
#define buzz_on          				  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2,GPIO_PIN_SET)    /* Turn buzzer on */
#define buzz_off         				  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2,GPIO_PIN_RESET)  /* Turn buzzer off */

/* LCD Power Control */
#define LCD_POWER_ON                  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,GPIO_PIN_SET)   /* Turn LCD on */
#define LCD_POWER_OFF                 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,GPIO_PIN_RESET) /* Turn LCD off */

/* Rotary Encoder Enable */
#define knob_en                       HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,GPIO_PIN_SET)    /* Enable knob */
#define knob_off                      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,GPIO_PIN_RESET)  /* Disable knob */

/* wifi Power Control */
#define WiFi_en                       HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11,GPIO_PIN_SET)    /* Enable knob */
/* Power Button Input */
#define PowerStart_Read               HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8)  /* Read power button state */

/* External Power Button Variables */
extern uint8_t PowerStart;                    /* Power button state: 0=released, 1=pressed */
extern uint8_t PowerStart_FallingEdge;        /* Power button falling edge detection flag */
extern uint8_t PowerStart_ShortPress;         /* Power button short press flag (shutdown hint) */

/**
 * @brief Power button scan function declaration
 * @details Scans power button and detects press/release events
 */
void PowerKey_Scan(void);

/******************** Commented Out Hardware Interfaces ***********/

/******************** System State Enumeration ********************/
/**
 * @brief Work process state machine enumeration
 * @details Defines all possible operational states of the grill system
 */
typedef enum
{
	idle,	              /* Idle/standby state (powered off) */
	test,                 /* Test mode for diagnostics */
	start_up,             /* Startup/ignition sequence */
	rtd_temp_control,     /* Active temperature control mode */
	rtd_temp_set,         /* Temperature setpoint adjustment mode */
	shutdown,             /* Shutdown/cooldown sequence */
	warning               /* Warning/error state */
}_work_process;

extern _work_process work_process;         /* Current system state */
extern _work_process work_process_backups; /* Previous state backup */

/******************** System Data Structure ***********************/
/**
 * @brief Main system data structure
 * @details Contains all runtime system parameters, states, and setpoints
 */
typedef struct
{
	/* Temperature Settings */
	u8 temperature_uints;           /* Temperature unit: 0=Fahrenheit, 1=Celsius */
	int	InTempSet;                  /* Grill temperature setpoint (in Fahrenheit) */
	int	InTempSetBackup;            /* Backup of temperature setpoint */
	u16 Probe1Set;                  /* Probe 1 temperature setpoint */
	u16 Probe2Set;                  /* Probe 2 temperature setpoint */
	u16 Probe3Set;                  /* Probe 3 temperature setpoint */

	/* Component Run States */
	u8 fan_run_state;               /* Fan running state (0=off, 1=on) */
	u8 mot_run_state;               /* Motor running state (0=off, 1=on) */
	u8 prime_run_state;             /* Prime mode running state */
	u8 valve_run_state;             /* Valve state */


	/* Timer Settings */
	u16 TimerMinutesAct;            /* Actual timer minutes elapsed */
	int8 TimerHourSet;              /* Timer hours setpoint */
	int8 TimerMinuteSet;            /* Timer minutes setpoint */

	/* User Settings */
	int8  MenuSet;                  /* Menu selection */
	u8  SetIndex;                   /* Setting index for navigation */


	/* UI State Variables */
	u8 setmode;                     /* Setting mode selector */
	u8 current_probe;               /* Current probe selection: 0=probe1, 1=probe2, 2=probe3 */
	u8 display_mode;                /* Display mode: 0=show SET, 1=show ACT */
	u16 display_timer;              /* Display update timer */
	u8 temperature_unit;            /* Temperature unit for display */
	u16 probe_set_temp[3];          /* Array of probe setpoint temperatures */
	u8 probe_reached[3];            /* Array of probe target reached flags */
}_system_data;

extern _system_data system_data;  /* Global system data instance */

/******************** Set Mode Enumeration ************************/
/**
 * @brief Temperature probe setting mode enumeration
 * @details Defines which probe is currently being configured
 */
typedef enum {
	SET_MODE_NONE,                /* No probe setting active */
	SET_MODE_PROBE1,              /* Setting probe 1 temperature */
	SET_MODE_PROBE2,              /* Setting probe 2 temperature */
	SET_MODE_PROBE3               /* Setting probe 3 temperature */
} SetMode;

extern SetMode setmode;           /* Current setting mode */

/******************** External Variable Declarations **************/
extern u8 power_status;           /* Power on/off status flag */

/**
 * @brief Work process display function
 * @param work_process_display: Current work process state to display
 * @param temp: Temperature structure with all sensor readings
 * @param clear: Clear display flag (1=clear before update, 0=normal update)
 * @details Updates LCD display based on current system state and temperatures
 */
void WorkDisplay(_work_process work_process_display, Temp_GetTypeDef temp, u8 clear);

#endif /* __CONFIG_H__ */
