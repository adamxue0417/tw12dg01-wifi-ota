/* Buzzer Control Module */
/* This module handles buzzer control with automatic timeout */
#include "config.h"  // Include configuration header

static uint8_t buzzFlag;  // Buzzer active flag

/* Buzzer task function - called every 10ms */
/* Automatically turns off buzzer after timeout */
void BuzzTask(void)
{
     static uint8_t BuzzTimer=0;  // Buzzer on-time counter
     if(buzzFlag)  // If buzzer is active
     {
	  if(BuzzTimer<8)  // Count up to 80ms (8 * 10ms)
	  {
	      BuzzTimer++;  // Increment timer
	  }
	  else  // After 80ms timeout
	  {
	      BuzzTimer=0;  // Reset timer
		  buzz_off;  // Turn off buzzer (macro)
		  buzzFlag=0;  // Clear buzzer flag
	  }
     }
}

/* Turn on buzzer function */
/* Activates buzzer for 80ms duration */
void BuzzOn(void)
{
	buzzFlag=1;  // Set buzzer active flag
	buzz_on;  // Turn on buzzer (macro)
}

/* Initialize buzzer function */
/* Produces short beep at startup to test buzzer */
void BuzzInit(void)
{
	 buzz_on;  // Turn on buzzer
     HAL_Delay(20);  // Wait 20ms
     buzz_off;  // Turn off buzzer
}
