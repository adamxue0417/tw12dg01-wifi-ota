/* Shutdown Control Module Interface */
/* Header file for shutdown control functions */
#ifndef		__SHUTDOWN_H__  // Include guard start
#define		__SHUTDOWN_H__  // Define include guard macro
#include "config.h"  // Include configuration header

/* Function declaration for shutdown control */
void shutdown_control(Temp_GetTypeDef Temperature);

/* Function declaration for shutdown timer interrupt handler */
void ShutdownTimeFillIrq(void);

#endif  // Include guard end
