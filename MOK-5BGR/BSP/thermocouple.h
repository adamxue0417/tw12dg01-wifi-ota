/******************************************************************************
 * @file    thermocouple.h
 * @brief   Thermocouple temperature sensor interface driver header file
 * @details This module handles thermocouple temperature measurement using ADC,
 *          including signal filtering, temperature calculation, and error detection
 ******************************************************************************/
#ifndef		__thermocouple_h__
#define		__thermocouple_h__
#include "config.h"

/* Temperature Range Definitions */
#define 	TempMin      -20   /* Minimum valid temperature (-20 degrees) */
#define 	TempMAX      800   /* Maximum valid temperature (800 degrees) */
#define   AdCntMax     1     /* ADC accumulation count before processing */

/* Temperature Error Thresholds */
#define   TempFailMax	 96	   /* Temperature control failure threshold: 202°F (96°C) */
#define Timer120s  		 120   /* 120 seconds timer */
#define Timer90s  		 90    /* 90 seconds timer */

/* Buzzer Timing Definitions */
#define BuzzOnTime     330    /* Buzzer on time (unit: 1ms) */
#define BuzzOffTime    330    /* Buzzer off time (unit: 1ms) */
#define Halt30s        30     /* 30 seconds halt time */

/* Standby Timer */
#define StandbyTime 	 20   /* No operation standby time (unit: 500ms) */

/* Thermocouple Calibration Reference Points */
/* 0°C  -> AD: 293 */
/* 500°C -> AD: 1803 */
#define TCA_DEF        168    /* Thermocouple calibration point A (default value) */
#define TCB_DEF        1803   /* Thermocouple calibration point B (default value at 500°C) */

/* ADC Value Limits */
#define AdValMax       4000   /* Maximum valid ADC value (beyond this indicates error) */

/* Thermocouple Channel Definitions */
#define  Thermocouple1Temp_ADC 1   /* Thermocouple 1 ADC channel */
#define  Thermocouple2Temp_ADC 2   /* Thermocouple 2 ADC channel */

/* Error Temperature Value */
#define ThermocoupleTempErr    960 /* Error temperature value indicator */

/**
 * @brief Thermocouple calibration parameters structure
 */
typedef struct
{
   volatile u16 A;   /* Calibration point A (low temperature reference ADC value) */
   volatile u16 B;   /* Calibration point B (high temperature reference ADC value) */
}TC_Parm;

/**
 * @brief Thermocouple temperature readings structure
 */
typedef struct
{
	int16	Thermocouple1;   /* Thermocouple 1 temperature reading (in Fahrenheit) */
	int16	Thermocouple2;   /* Thermocouple 2 temperature reading (in Fahrenheit) */
}Thermocouple_GetTypeDef;

/**
 * @brief Get thermocouple temperature readings
 * @return Thermocouple_GetTypeDef structure containing both thermocouple readings
 */
Thermocouple_GetTypeDef ThermocoupleTempGet_Task(void);

#endif
