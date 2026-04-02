/******************************************************************************
 * @file    thermocouple.c
 * @brief   Thermocouple temperature sensor driver implementation
 * @details Implements thermocouple temperature measurement with digital filtering,
 *          calibration, and temperature conversion from Celsius to Fahrenheit
 ******************************************************************************/
#include "config.h"

/* Global Variables */
u16 filter[3][16];      /* Moving average filter buffer for 3 channels, 16 samples deep */
u8  AdCnt[3];           /* ADC sample counter for each channel */
u32 AdSum[3];           /* ADC value accumulator for each channel */
int16 CTemp[3];         /* Current temperature for each channel (in Fahrenheit) */
int16 CTempPre[3];      /* Previous temperature for each channel (for failure detection) */
u16 CSetTemp[3];        /* Set temperature for each channel */
TC_Parm TC;             /* Thermocouple calibration parameters */

/**
 * @brief Get and process temperature from specified thermocouple channel
 * @param ch: Channel number (Thermocouple1Temp_ADC or Thermocouple2Temp_ADC)
 * @details This function:
 *          - Reads ADC value and validates it
 *          - Applies 8-point moving average filter
 *          - Converts ADC value to temperature using linear interpolation
 *          - Converts from Celsius to Fahrenheit
 *          - Detects rapid temperature drops (potential failure)
 */
void gettemp(u8 ch)
{
	u16 i;
	int16 caltemp=0;     /* Calculated temperature in Celsius */
	u16 temp=0;          /* Temporary variable for calculations */

	/* Initialize calibration parameters */
	TC.A=TCA_DEF;        /* Set low point calibration (0°C reference) */
	TC.B=TCB_DEF;        /* Set high point calibration (500°C reference) */

	/* Check if ADC value is out of valid range (sensor error) */
	if(adc_value[ch]>AdValMax)
	{
		AdCnt[ch]=0;                          /* Reset sample counter */
		AdSum[ch]=0;                          /* Reset accumulator */
		CTemp[ch]=ThermocoupleTempErr;        /* Set error temperature value */
	}
	else
	{
		/* Accumulate ADC readings */
		AdSum[ch]+=adc_value[ch];             /* Add current ADC value to sum */
		AdCnt[ch]++;                          /* Increment sample counter */

		/* Process when enough samples accumulated */
		if(AdCnt[ch]>=AdCntMax)
		{
			AdCnt[ch]=0;                      /* Reset counter for next cycle */

			temp=AdSum[ch];                   /* Get accumulated sum */
			AdSum[ch]=0;                      /* Reset accumulator */

			/* Update 8-point moving average filter */
			for(i=0;i<7;i++)
				filter[ch][i]=filter[ch][i+1]; /* Shift old samples */

			filter[ch][7]=temp;               /* Add new sample at end */

			/* Calculate average of 8 samples */
			for(i=0,temp=0;i<8;i++)
				temp+=filter[ch][i];          /* Sum all samples */

			temp>>=3;                         /* Divide by 8 (right shift by 3) */

			/* Calculate temperature using linear interpolation */
			/* Formula: Temp = (ADC * 500 / (B-A)) - (500 * A / (B-A)) */
			caltemp=(temp*500l/(TC.B-TC.A)-500l*TC.A/(TC.B-TC.A));

			/* Clamp temperature to valid range */
			if(caltemp<TempMin)
				caltemp=TempMin;              /* Limit to minimum (-20°C) */
			else if(caltemp>=TempMAX)
				caltemp=TempMAX;              /* Limit to maximum (800°C) */

			/* Temperature Control Failure Test */
			/* Detect rapid temperature drop which may indicate control failure */
			if(CTempPre[ch]<caltemp)
				CTempPre[ch]=caltemp;         /* Update peak temperature */
			else
			{
				/* Check if temperature dropped too quickly */
				if(CTempPre[ch]-caltemp>TempFailMax)
				{
					/* Temperature drop exceeds failure threshold */
					/* Failure handling code would go here */
				}
			}

			/* Convert from Celsius to Fahrenheit: F = C * 9/5 + 32 */
			CTemp[ch]=caltemp*9/5+32;
		}
	}
}

/**
 * @brief Main task function to get thermocouple temperature readings
 * @return Thermocouple_GetTypeDef: Structure containing both thermocouple readings
 * @details Reads and processes temperature from both thermocouple channels
 *          and returns the results in Fahrenheit
 */
Thermocouple_GetTypeDef ThermocoupleTempGet_Task(void)
{
	Thermocouple_GetTypeDef ThermocoupleTemp;  /* Temperature reading structure */

	/* Read and process temperature from thermocouple 1 */
	gettemp(Thermocouple1Temp_ADC);

	/* Read and process temperature from thermocouple 2 */
	gettemp(Thermocouple2Temp_ADC);

	/* Copy processed temperatures to return structure */
	ThermocoupleTemp.Thermocouple1=CTemp[Thermocouple1Temp_ADC];
	ThermocoupleTemp.Thermocouple2=CTemp[Thermocouple2Temp_ADC];

	return ThermocoupleTemp;  /* Return both temperature readings */
}
