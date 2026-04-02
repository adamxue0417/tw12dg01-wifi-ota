/* Buzzer Control Module Interface */
/* Header file for buzzer functions */
#ifndef __BUZZ_H__  // Include guard start
#define __BUZZ_H__  // Define include guard macro
#include "config.h"  // Include configuration header

/* Function declarations */
void BuzzInit(void);  // Initialize buzzer with short beep
void BuzzOn(void);    // Turn on buzzer
void BuzzTask(void);  // Buzzer task - handles auto-off timing

#endif  // Include guard end
