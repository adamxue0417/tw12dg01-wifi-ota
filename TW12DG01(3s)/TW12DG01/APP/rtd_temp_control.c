/* RTD Temperature Control Module */
/* This module handles the temperature control during running mode */
#include "config.h"  // Include configuration header

u16 PIDDownRunTimeCounter=0;  // Counter for PID down run time
u16 TempLowCounter=0;  // Counter for temperature below 120F threshold
u16 TempDecreaseLowCounter=0;  // Counter for temperature decrease below 50F threshold
u16 SelfCheckTimeCounter=0;  // Counter for self-check mode timing
int InTtempSaveHigh;  // Saved high temperature value

u16 ResetCount=0;  // Counter for reset timing
u8 ResetFlag=0;  // Flag indicating reset is needed

/* Running control function - called every 100ms */
/* Controls temperature during normal operation mode */
void RuningControl(Temp_GetTypeDef Temperature)
{
	// Note: Main control logic is commented out in current implementation
	// This function handles PID control, valve adjustment, and temperature monitoring
	// Booster start program - customer requires heating mode to turn off
}

/* PID timer fill interrupt handler */
/* Updates PID run flag based on current work process */
void PidTimeFillIrq(void)
{
	// Note: PID timing logic is commented out in current implementation
	// Increments g_bPIDRunFlag during rtd_temp_control mode
}
