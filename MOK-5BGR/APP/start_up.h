/* Start Up Control Module Interface */
/* Header file for startup control functions */
#ifndef		__START_UP_H__  // Include guard start
#define		__START_UP_H__  // Define include guard macro
#include "config.h"  // Include configuration header

extern u16 StartUpTimeFill;  // Startup time counter in seconds
void StartUpControl(Temp_GetTypeDef Temperature);  // Startup control function
extern u16 DebugFireOnFlag;  // Debug flag for fire on state
extern u16 FireOffCount;  // Counter for fire off detection
void StartUpTimeFillIrq(void);  // Startup timer interrupt handler
extern u8 ignitor_success_flag;  // Flag indicating ignition was successful
void StartUpControlValve(Temp_GetTypeDef Temperature);  // Startup valve control function
extern u16 PreHeatCount;  // Pre-heat counter
extern u8 ResetFlag1;  // Reset flag for auto calibration
extern u8 flame_detect3;  // Third flame detection signal
extern u8 ResetFlag;  // Main reset flag

#endif  // Include guard end
