/* Delay Functions Module Interface */
/* Header file for microsecond delay functions */
#ifndef DELAY_H  // Include guard start
#define DELAY_H  // Define include guard macro
#include "config.h"  // Include configuration header

/* Function declaration for microsecond delay */
/* Uses SysTick timer for precise timing */
void delay_1us(uint32_t us);

#endif  // Include guard end
