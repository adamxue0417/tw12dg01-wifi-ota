// Main control module interface
#ifndef		__MAIN_CONTROL_H__
#define		__MAIN_CONTROL_H__
#include "config.h"

// Function declarations
void MainControl(void);  // Main control function - called every 100ms
void SysDataInit(void);  // Initialize system data with default values

// Global variable declarations
extern u8 ErrCode;  // Error code
extern u8 BeepOnFlag;  // Beep enable flag
extern u8 batterylevel;  // Battery level (0-100%)

// Timer-related variables (defined in key_tm6108.c)
extern u8 SetTimerFlag;  // Timer set flag
extern u8 ArrievedTimeFlag;  // Timer arrived flag

// Temperature structure
extern Temp_GetTypeDef Temperature;  // Global temperature readings

#endif
