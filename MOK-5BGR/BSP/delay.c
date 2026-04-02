/* Delay Functions Module */
/* This module provides microsecond precision delay using SysTick timer */
#include "config.h"  // Include configuration header

/* Microsecond delay function */
/* Provides precise delay in microseconds using SysTick timer */
/* @param us - delay time in microseconds */
/* @return none */
void delay_1us(uint32_t us)
{
	__IO uint32_t currentTicks = SysTick->VAL;  // Get current tick value
	/* Number of ticks per millisecond */
	const uint32_t tickPerMs = SysTick->LOAD + 1;  // Calculate ticks per ms
	/* Number of ticks to count */
	const uint32_t nbTicks = ((us - ((us > 0) ? 1 : 0)) * tickPerMs) / 1000;  // Calculate target ticks
	/* Number of elapsed ticks */
	uint32_t elapsedTicks = 0;  // Initialize elapsed counter
	__IO uint32_t oldTicks = currentTicks;  // Save previous tick value
	do {
		currentTicks = SysTick->VAL;  // Read current tick value
		// Calculate elapsed ticks, handling counter wrap-around
		elapsedTicks += (oldTicks < currentTicks) ? tickPerMs + oldTicks - currentTicks :
													oldTicks - currentTicks;
		oldTicks = currentTicks;  // Update old ticks for next iteration
	} while (nbTicks > elapsedTicks);  // Continue until target delay reached
}
