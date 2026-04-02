/******************************************************************************
 * @file    bh66f5242.c
 * @brief   BH66F5242 Temperature Acquisition Module Implementation
 * @details Implements temperature reading from RTD (PT1000) and thermocouple
 *          sensors via UART, with filtering, calibration, and display smoothing
 ******************************************************************************/
#include "config.h"

/* Global Variables */
u8 LCDDisplayCalTempFlag=1;                     /* LCD temperature calculation enable flag */
u8 TempUnplugeErr[11];			                /* Temperature sensor error flags */
u16 TempleFilterTable[3][9]={0};               /* Temperature filter table (3 sensors, 9 samples) */
channel_env_t ch_env[USR_ADC_CH_NR];           /* ADC channel environment data */

/**
 * @brief PT1000 RTD resistance-to-temperature lookup table
 * @details Resistance values in ohms for PT1000 sensor from 0°C to 455°C
 *          Table indexed every 5°C (5 degree intervals)
 *          Formula: R(T) = R0(1 + AT + BT^2) where R0=1000Ω at 0°C
 */
u16 RTD_TAB_PT1000[92]={
    10000,10195,10390,10584,10779,10973,11167,11360,11554,11747, /* 0-45°C */
    11939,12132,12324,12516,12707,12898,13089,13280,13470,13660, /* 50-95°C */
    13850,14040,14229,14418,14606,14795,14983,15170,15358,15545, /* 100-145°C */
    15732,15919,16105,16291,16477,16662,16847,17032,17217,17401, /* 150-195°C */
    17585,17769,17952,18135,18318,18501,18683,18865,19047,19228, /* 200-245°C */
    19409,19590,19771,19951,20131,20311,20490,20669,20848,21026, /* 250-295°C */
    21205,21383,21560,21738,21915,22092,22268,22444,22620,22796, /* 300-345°C */
    22971,23146,23321,23495,23670,23844,24017,24191,24364,24536, /* 350-395°C */
    24709,24881,25053,25224,25396,25567,25737,25908,26078,26248, /* 400-445°C */
    26417,26587                                                   /* 450-455°C */
};

/**
 * @brief Convert PT1000 resistance to temperature using binary search
 * @param fR: PT1000 resistance value in ohms
 * @return Temperature in degrees Celsius (0-445°C range)
 * @details Uses binary search algorithm to find temperature from lookup table
 *          then applies linear interpolation for precision
 */
float PT1000_CalculateTemperature(u16 fR)
{
    float fTem;                    /* Calculated temperature */
    float fLowRValue;              /* Lower resistance bound */
    float fHighRValue;             /* Upper resistance bound */
    int   iTem;                    /* Integer temperature */
    u8 i;
    u8 cBottom, cTop;              /* Binary search boundaries */

    /* Check if resistance is below minimum (< 0°C) */
    if (fR < RTD_TAB_PT1000[0])
    {
        return 0;                  /* Clamp to 0°C */
    }

    /* Check if resistance is above maximum (> 445°C) */
    if (fR > RTD_TAB_PT1000[89])
    {
        return 445;                /* Clamp to 445°C */
    }

    /* Initialize binary search bounds */
    cBottom = 0;
    cTop    = 91;

    /* Binary search to find resistance range */
    for (i=46; (cTop-cBottom)!=1; )  /* Start at midpoint */
    {
        if (fR < RTD_TAB_PT1000[i])
        {
            cTop = i;                /* Resistance is in lower half */
            i = (cTop + cBottom) / 2;
        }
        else if (fR > RTD_TAB_PT1000[i])
        {
            cBottom = i;             /* Resistance is in upper half */
            i = (cTop + cBottom) / 2;
        }
        else                         /* Exact match found */
        {
            iTem = (u16)i * 5;       /* Convert index to temperature */
            fTem = (float)iTem;
            return fTem;
        }
    }

    /* Calculate base temperature from index */
    iTem = (u16)i * 5;               /* Each index = 5°C */

    /* Get resistance bounds for linear interpolation */
    fLowRValue  = RTD_TAB_PT1000[cBottom];
    fHighRValue = RTD_TAB_PT1000[cTop];

    /* Linear interpolation between table points */
    /* Formula: T = ((R - R_low) * 5) / (R_high - R_low) + T_base */
    fTem = (((fR - fLowRValue)*5) / (fHighRValue - fLowRValue)) + iTem;

    return fTem;
}

/**
 * @brief Bubble sort algorithm for filtering
 * @param buf: Array to sort
 * @param len: Length of array
 * @details Sorts array in descending order (largest first)
 *          Used to remove min/max outliers from ADC readings
 */
void maoPao(uint16_t* buf, int len)
{
    uint16_t tempI = 0;
    unsigned int i,j;

    /* Bubble sort - descending order */
    for(i = 0; i < len - 1; i++)
    {
        for(j = 0; j < len - i - 1; j++)
        {
            if (buf[j] < buf[j + 1])  /* Swap if current < next */
            {
                tempI = buf[j + 1];
                buf[j + 1] = buf[j];
                buf[j] = tempI;
            }
        }
    }
}

/* ADC Filter Variables */
#define FilterTimes     10                           /* Number of samples to filter */
uint16_t adcFilterBuf[8][FilterTimes+1];             /* Circular buffer for each channel */
uint16_t adcFilterCalculate[FilterTimes];            /* Temporary buffer for sorting */

/**
 * @brief Apply moving average filter with outlier rejection to ADC channel
 * @param channel: ADC channel number (0-7)
 * @return Filtered ADC value
 * @details Implements circular buffer with:
 *          1. Collect FilterTimes (10) samples
 *          2. Sort samples
 *          3. Remove highest and lowest values (outliers)
 *          4. Average remaining 8 values
 */
u32 adc_filter(u8 channel)
{
	static uint8_t i=0;                              /* Sample counter */
	uint8_t j;
	uint64_t adcFilterTotal=0;                       /* Sum of filtered samples */
	static u16 tempAdcGet[FilterTimes+1];            /* Filtered result for each channel */

	if(i >= FilterTimes)                              /* Buffer is full, start filtering */
	{
		adcFilterBuf[channel][FilterTimes] = adc_value[channel];  /* Add new sample */

		/* Shift samples in circular buffer */
		for(j=0; j<FilterTimes; j++)
		{
			adcFilterBuf[channel][j] = adcFilterBuf[channel][j+1];
			adcFilterCalculate[j] = adcFilterBuf[channel][j];
		}

		/* Sort samples to find outliers */
		maoPao(adcFilterCalculate, FilterTimes);      /* Sort descending */

		/* Calculate average excluding min and max */
		for(j=1; j<(FilterTimes-1); j++)              /* Skip first (max) and last (min) */
		{
			adcFilterTotal += adcFilterCalculate[j];
		}

		tempAdcGet[channel] = adcFilterTotal / (FilterTimes-2);  /* Average of 8 middle values */
	}
	else                                              /* Still filling buffer */
	{
		adcFilterBuf[channel][i++] = adc_value[channel];
		tempAdcGet[channel] = 4095;                   /* Return max value during init */
	}

	return tempAdcGet[channel];
}

/**
 * @brief Initialize ADC channel environment structure
 * @details Resets min/max tracking and sums for all ADC channels
 */
void channel_env_init(void)
{
	u8 i;

	for (i = 0; i < USR_ADC_CH_NR; ++i)
	{
		ch_env[i].max = 0x0;                          /* Reset maximum */
		ch_env[i].min = 0xFFF;                        /* Reset minimum (12-bit ADC max) */
		ch_env[i].vol = 0x0;                          /* Reset averaged value */
		ch_env[i].sum = 0x0;                          /* Reset sum */
		adc_value[i] = 0x0;                           /* Reset current value */
	}
}

u8 ADC_Start_DMA_OVER=0;  /* ADC DMA completion flag */

/**
 * @brief Trigger temperature acquisition from external chips via UART
 * @details Sends command packets to USART2 and USART5 to trigger
 *          temperature measurement from BH66F5242 chips
 */
void Get_Filter_ADC12bitResult(void)
{
	/* UART command packet: 0xAA 0x55 0x01 0x00 0x00 0x00 0x00 0x00 */
	uint8_t data[8]={0xAA,0x55,0x01,0x00,0x00,0x00,0x00,0x00};
	uint8_t data2[8]={0xAA,0x55,0x01,0x00,0x00,0x00,0x00,0x00};

	/* Send command to USART2 (Thermocouple 2 & 3) */
	USART2_SendData(data,8);
	HAL_Delay(6);                                     /* Wait for chip response */

	/* Send command to USART5 (RTD & Thermocouple 1) */
	USART5_SendData(data2,8);
	HAL_Delay(6);                                     /* Wait for chip response */

	/* Original ADC implementation (now using UART instead) */
	/* Would perform multiple ADC conversions and average them */
}

/* Temperature Calibration Variables */
u16 counter=0;                                        /* General counter */
u16 InTempOriginal=0;                                 /* Original internal temperature */
float k=1.7067;                                       /* Calibration slope coefficient */
float b=32.4500;                                      /* Calibration offset coefficient */

/**
 * @brief Read temperature from UART communication chips
 * @return Temp_GetTypeDef: Structure with all temperature readings
 * @details Receives temperature data from BH66F5242 chips via USART2 and USART5
 *          USART2: Thermocouple 2 & 3
 *          USART5: RTD (Internal) & Thermocouple 1
 *          Data format: [Header(3)] [Temp1(4)] [Temp2(4)] [...]
 */
Temp_GetTypeDef Temp_Get(void)
{
	Temp_GetTypeDef temp;

	/* Poll UART DMA receive buffers for new data */
	uart_dma_poll_check(&huart2, &hdma_usart2_rx, &COM2);
	uart_dma_poll_check(&huart5, &hdma_usart5_rx, &COM5);

	/* Process USART2 data (Thermocouple 2 & 3) */
	if(COM2.rxFlag)
	{
		COM2.rxFlag=0;  /* Clear receive flag */

		/* Parse Thermocouple 2 temperature (4 bytes, big-endian) */
		temp.Thermocouple2=(((u32)COM2.rxBuf[3]<<24)|((u32)COM2.rxBuf[4]<<16)|
		                   ((u32)COM2.rxBuf[5]<<8)|(COM2.rxBuf[6]))/100;

		/* Parse Thermocouple 3 temperature (4 bytes, big-endian) */
		temp.Thermocouple3=(((u32)COM2.rxBuf[7]<<24)|((u32)COM2.rxBuf[8]<<16)|
		                   ((u32)COM2.rxBuf[9]<<8)|(COM2.rxBuf[10]))/100;

		/* Validate and convert Thermocouple 2 */
		if(temp.Thermocouple2 > TempErr)               /* Check for error value */
		{
			temp.Thermocouple2 = TempErr;
			TempUnplugeErr[Thermocouple2_channel] = HaveTempErr;
		}
		else
		{
			TempUnplugeErr[Thermocouple2_channel] = NoTempErr;
			temp.Thermocouple2 = temp.Thermocouple2*9/5+32;  /* Convert C to F */
			Temperature.Thermocouple2 = temp.Thermocouple2;
		}

		/* Validate and convert Thermocouple 3 */
		if(temp.Thermocouple3 > TempErr)
		{
			temp.Thermocouple3 = TempErr;
			TempUnplugeErr[Thermocouple3_channel] = HaveTempErr;
		}
		else
		{
			TempUnplugeErr[Thermocouple3_channel] = NoTempErr;
			temp.Thermocouple3 = temp.Thermocouple3*9/5+32;  /* Convert C to F */
			Temperature.Thermocouple3 = temp.Thermocouple3;
		}
	}

	/* Process USART5 data (RTD & Thermocouple 1) */
	if(COM5.rxFlag)
	{
		COM5.rxFlag=0;  /* Clear receive flag */

		/* Parse RTD (Internal) temperature */
		temp.InTemp = (((u32)COM5.rxBuf[3]<<24)|((u32)COM5.rxBuf[4]<<16)|
		              ((u32)COM5.rxBuf[5]<<8)|(COM5.rxBuf[6]))/100;

		/* Parse Thermocouple 1 temperature */
		temp.Thermocouple1=(((u32)COM5.rxBuf[7]<<24)|((u32)COM5.rxBuf[8]<<16)|
		                   ((u32)COM5.rxBuf[9]<<8)|(COM5.rxBuf[10]))/100;

		/* Validate and convert Thermocouple 1 */
		if(temp.Thermocouple1 > TempErr)
		{
			temp.Thermocouple1 = TempErr;
			TempUnplugeErr[Thermocouple1_channel] = HaveTempErr;
		}
		else
		{
			TempUnplugeErr[Thermocouple1_channel] = NoTempErr;
			temp.Thermocouple1 = temp.Thermocouple1*9/5+32;  /* Convert C to F */
			Temperature.Thermocouple1 = temp.Thermocouple1;
		}

		/* Store original RTD temperature and convert */
		if(temp.InTemp < 1999)                         /* Valid temperature range */
		{
			/* Temperature is valid */
		}

		InTempOriginal = temp.InTemp;                  /* Save original */
		InTempOriginal = InTempOriginal*9/5+32;        /* Convert C to F */

		/* Validate and convert RTD temperature */
		if(temp.InTemp > TempErr)
		{
			temp.InTemp = TempErr;
			Temperature.IntTempOriginal = temp.InTemp;
		}
		else
		{
			TempUnplugeErr[InTemp_channel] = NoTempErr;
			temp.InTemp = temp.InTemp*9/5+32;          /* Convert C to F */
			Temperature.InTemp = temp.InTemp;
			Temperature.IntTempOriginal = temp.InTemp;
		}
	}

	return temp;
}

/**
 * @brief Apply calibration to temperature reading
 * @param Temperature: Pointer to temperature structure
 * @details Applies piecewise linear calibration to compensate for sensor errors
 *          Different coefficients for different temperature ranges
 */
void calibrate_temp(Temp_GetTypeDef* Temperature)
{
	float In_Temp_Cal=0;

	if(Temperature->InTemp == TempErr) return;         /* Skip if error */

	/* Calibration for 120-194°F range */
	if(Temperature->InTemp>=120 && Temperature->InTemp<=194)
	{
		/* Apply calibration: Temp = (1.2838 * Temp - 34.054) */
		In_Temp_Cal = (12838*(u32)Temperature->InTemp-340540)/10000;
		Temperature->InTemp = (u16)In_Temp_Cal;
	}
	/* Calibration for above 194°F */
	else if(Temperature->InTemp >= 194)
	{
		/* Apply calibration: Temp = (1.0 * Temp + 21.62) */
		In_Temp_Cal = (10000*(u32)Temperature->InTemp+216200)/10000;
		Temperature->InTemp = (u16)In_Temp_Cal;
	}
	/* No calibration needed for temperatures below 120°F */
}

/* LCD Display Smoothing Variables */
u16 CodeDisplayTime=0;                                /* Code display timer */
u16 LCDDisplayCalCounter=0;                           /* Main counter for display calculation */
u16 LCDDisplayCalChangeCounter=0;                     /* Change speed counter */
u16 LCDDisplayCalFlashAddCounter=0;                   /* Flash increase counter */
u16 LCDDisplayCalFlashSubCounter=0;                   /* Flash decrease counter */
u16 LCDDisplayCalLevelCounter=0;                      /* Level adjustment counter */

/**
 * @brief Calculate smooth LCD display temperature
 * @param Temperature: Pointer to temperature structure
 * @details Implements gradual temperature change algorithm to prevent display flickering
 *          Uses different update rates based on temperature error:
 *          - Within 30°F of setpoint: Slow smooth changes
 *          - Within 50°F: Medium speed tracking
 *          - Above 50°F: Fast tracking
 *          Called every 100ms
 */
void LCDDisplayCalculation(Temp_GetTypeDef* Temperature)
{
	u16 waittime=2*60*10;                              /* 2 minute wait time (in 100ms ticks) */
	u16 changetime1=1*60*10/5;                         /* 12s change interval for slow changes */
	u16 changetime2=30*10/5;                           /* 6s change interval for medium */
	u16 changetime3=10*10/5;                           /* 2s change interval for fast */
	u16 changetime4=20*10/5;                           /* 4s interval for flash updates */
	u16 changetime=0;

	/* Initialize display temperature on first call */
	if(LCDDisplayCalTempFlag)
	{
		LCDDisplayCalTempFlag=0;
		Temperature->InTtempCalDis = Temperature->InTemp;
	}

	/* Start waiting period when temperature within 30°F of setpoint */
	if(abs((int)Temperature->InTemp - (int)system_data.InTempSet) <= 30)
	{
		if(LCDDisplayCalCounter <= waittime)
		{
			LCDDisplayCalCounter++;                    /* Wait 2 minutes before stabilizing */
		}
	}

	/* After waiting period, implement smooth display changes */
	if(LCDDisplayCalCounter >= waittime)
	{
		/* Within 30°F of setpoint - stabilization mode */
		if(abs((int)Temperature->InTemp - (int)system_data.InTempSet) <= 30)
		{
			/* Very close to setpoint (within 3°F and 10°F change) - use actual */
			if((abs((int)Temperature->InTemp - (int)system_data.InTempSet) <= 3) &&
			   (abs((int)Temperature->InTemp - (int)Temperature->InTtempCalDis) <= 10))
			{
				Temperature->InTtempCalDis = Temperature->InTemp;
			}

			/* Handle oscillation around setpoint */
			if(Temperature->InTemp <= system_data.InTempSet-15)
				LCDDisplayCalFlashSubCounter++;
			else if(Temperature->InTemp >= system_data.InTempSet+15)
				LCDDisplayCalFlashAddCounter++;

			/* Slow decrease if below setpoint */
			if(LCDDisplayCalFlashSubCounter >= changetime4)
			{
				LCDDisplayCalFlashSubCounter=0;
				if(abs((int)Temperature->InTemp - (int)system_data.InTempSet) <= 15)
					Temperature->InTtempCalDis -= 1;
			}
			/* Slow increase if above setpoint */
			else if(LCDDisplayCalFlashAddCounter >= changetime4)
			{
				LCDDisplayCalFlashAddCounter=0;
				if(abs((int)Temperature->InTemp - (int)system_data.InTempSet) <= 15)
					Temperature->InTtempCalDis += 1;
			}

			/* Gradually approach target temperature */
			if(abs((int)Temperature->InTtempCalDis - (int)system_data.InTempSet) >
			   abs((int)Temperature->InTemp - (int)system_data.InTempSet))
			{
				/* Display farther from target than actual - approach actual faster */
				if(LCDDisplayCalLevelCounter < 120*10)     /* First 2 minutes */
				{
					changetime = changetime1;              /* Slow change rate */
					LCDDisplayCalLevelCounter++;
				}
				else
					changetime = changetime3;              /* Faster change rate after 2min */

				LCDDisplayCalChangeCounter++;
				if(LCDDisplayCalChangeCounter >= changetime)
				{
					LCDDisplayCalChangeCounter=0;
					if(Temperature->InTemp > Temperature->InTtempCalDis)
						Temperature->InTtempCalDis += 1;
					else if(Temperature->InTemp < Temperature->InTtempCalDis)
						Temperature->InTtempCalDis -= 1;
				}
			}
			else
			{
				/* Gradually approach setpoint */
				LCDDisplayCalChangeCounter++;
				if(LCDDisplayCalChangeCounter >= changetime1)
				{
					LCDDisplayCalChangeCounter=0;
					if(Temperature->InTtempCalDis < system_data.InTempSet)
						Temperature->InTtempCalDis += 1;
					else if(Temperature->InTtempCalDis > system_data.InTempSet)
						Temperature->InTtempCalDis -= 1;
				}
				LCDDisplayCalLevelCounter = 120*10;       /* Reset level counter */
			}
		}
		/* Within 50°F - medium speed tracking */
		else if(abs((int)Temperature->InTemp - (int)system_data.InTempSet) <= 50)
		{
			if(Temperature->InTtempCalDis != Temperature->InTemp)
			{
				if(LCDDisplayCalLevelCounter < 120*10)
				{
					changetime = changetime1;
					LCDDisplayCalLevelCounter++;
				}
				else
					changetime = changetime2;

				LCDDisplayCalChangeCounter++;
				if(LCDDisplayCalChangeCounter >= changetime)
				{
					LCDDisplayCalChangeCounter=0;
					if(Temperature->InTemp > Temperature->InTtempCalDis)
						Temperature->InTtempCalDis += 1;
					else if(Temperature->InTemp < Temperature->InTtempCalDis)
						Temperature->InTtempCalDis -= 1;
				}
			}
		}
		/* Above 50°F - fast tracking */
		else
		{
			if(Temperature->InTtempCalDis != Temperature->InTemp)
			{
				if(LCDDisplayCalLevelCounter < 120*10)
				{
					changetime = changetime1;
					LCDDisplayCalLevelCounter++;
				}
				else
					changetime = changetime3;

				LCDDisplayCalChangeCounter++;
				if(LCDDisplayCalChangeCounter >= changetime)
				{
					LCDDisplayCalChangeCounter=0;
					if(Temperature->InTemp > Temperature->InTtempCalDis)
						Temperature->InTtempCalDis += 1;
					else if(Temperature->InTemp < Temperature->InTtempCalDis)
						Temperature->InTtempCalDis -= 1;
				}
			}
			else
				LCDDisplayCalCounter=0;                    /* Reset if too far from target */
		}
	}
	else
	{
		Temperature->InTtempCalDis = Temperature->InTemp;  /* Use actual during wait period */
	}
}

/**
 * @brief Main temperature acquisition task function
 * @return Temp_GetTypeDef: Structure with all temperature readings
 * @details Orchestrates temperature reading, filtering, calibration, and display
 */
Temp_GetTypeDef ThermocoupleTempGet_Task(void)
{
	/* Trigger temperature acquisition */
	Get_Filter_ADC12bitResult();

	/* Read temperatures from UART */
	Temp_Get();

	/* Apply calibration */
	calibrate_temp(&Temperature);

	/* Set display temperature */
	//Temperature.InTtempCalDis = Temperature.InTemp;
   LCDDisplayCalculation(&Temperature);
	/* Optional: Calculate smooth display temperature */
	/* LCDDisplayCalculation(&Temperature); */

	return Temperature;
}
