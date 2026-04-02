#include "delay.h"

/**
 * @brief Î¢ÃëÑÓÊ±
 * @param  {*} Î¢ÃëÑÓÊ±Êý
 * @return {*} none
 */
void delay_us(uint32_t us)
{
			__IO uint32_t currentTicks = SysTick->VAL;
			/* Number of ticks per millisecond */
			const uint32_t tickPerMs = SysTick->LOAD + 1;
			/* Number of ticks to count */
			const uint32_t nbTicks = ((us - ((us > 0) ? 1 : 0)) * tickPerMs) / 1000;
			/* Number of elapsed ticks */
			uint32_t elapsedTicks = 0;
			__IO uint32_t oldTicks = currentTicks;
			do {
						currentTicks = SysTick->VAL;
						elapsedTicks += (oldTicks < currentTicks) ? tickPerMs + oldTicks - currentTicks :
														oldTicks - currentTicks;
						oldTicks = currentTicks;
				 } while (nbTicks > elapsedTicks);
}

