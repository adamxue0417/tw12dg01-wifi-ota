/* Warning and Error Detection Module */
/* This module handles system error detection and warning control */
#include "config.h"  // Include configuration header

ErrState SystemErrState;  // Current system error state

/* Warning detection function */
/* Checks for various error conditions */
void WarningDetect(void)
{
	static u8 Err_timer=0;  // Error debounce timer

	// Check for RTD sensor error
	if(Temperature.IntTempOriginal==TempErr)  // RTD sensor error detected
	{
		Err_Stop();  // Stop system and enter error state
		SystemErrState=ErrP;  // Set error state to probe error
		ErrCode=RTD_Err;  // Set RTD error code
//		Cleardisplay();
		
	}
	// Note: Additional error checks are commented out:
	// - Over temperature warning
	// - Thermocouple 1/2/3 over temperature

	else
	{
		Err_timer=0;  // Reset error timer when no error
	}

	// Handle error state when in idle mode
	if(work_process==idle)  // If system is in idle state
	{
		if(ErrCode==RTD_Err)
		{
			// Keep error code for these critical errors
		}
		else
		{
			// Can clear other error codes in idle state
		}
	}
}

/* Error stop function */
/* Stops system operation and transitions to warning state */
void Err_Stop(void)
{
	work_process=warning;  // Transition to warning state
}

/* Warning exit function */
/* Handles exit from warning state */
void WarningExit(Temp_GetTypeDef Temperature)
{
	// Warning exit logic (currently empty)
}

static u16 WarningTimeFill;  // Warning timer counter

/* Warning control function */
/* Controls actuators during warning state */
void WarningControl(void)
{
	// Stop all actuators during warning:
	
}

/* Warning timer fill interrupt handler */
/* Updates warning timing counter */
void WarningTimeFillIrq(void)
{
	// Timer interrupt for warning state
	// Decrements WarningTimeFill every second during warning
}
