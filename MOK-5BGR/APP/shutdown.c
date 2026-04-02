/* Shutdown Control Module */
/* This module handles system shutdown operations */
#include "config.h"  // Include configuration header

static u16 ShutdownTimeFill;  // Shutdown timer counter

/* Shutdown control function */
/* Stops all actuators and closes valves */
void shutdown_control(Temp_GetTypeDef Temperature)
{
}

/* Shutdown timer fill interrupt handler */
/* Decrements shutdown timer during shutdown process */
void ShutdownTimeFillIrq(void)
{
	static u16 Timer1SCounter=0;  // 1 second timer counter
	if(work_process==shutdown)  // Check if system is in shutdown state
	{
			if(Timer1SCounter>=1000)  // Check if 1 second has passed
			{
				Timer1SCounter=0;  // Reset counter
				if(ShutdownTimeFill>0)  // If shutdown timer is not zero
				{
					ShutdownTimeFill--;  // Decrement shutdown timer
				}
			}
			else
			{
				Timer1SCounter++;  // Increment millisecond counter
			}
	}
	else  // If not in shutdown state
	{
	    Timer1SCounter=0;  // Reset counter
		ShutdownTimeFill=ShutdownTime;  // Reset shutdown timer to default value
	}
}
