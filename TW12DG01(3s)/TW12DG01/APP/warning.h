/* Warning and Error Detection Module Interface */
/* Header file for warning and error handling functions */
#ifndef		__WARNING_H__  // Include guard start
#define		__WARNING_H__  // Define include guard macro
#include "config.h"  // Include configuration header

/* Error code definitions */
#define RTD_Err 0x01  // RTD sensor error


/* Error state enumeration */
/* Defines all possible system error states */
typedef enum _ErrState
{
  NoErr=0,  // No error - normal operation
  ErrHot,  // Heating element error - no feedback signal for 5 seconds
  ErrMot,  // Motor error - no feedback signal for 5 seconds
  ErrFan,  // Fan error - no feedback signal for 5 seconds
  ErrP,  // Probe error - temperature probe circuit abnormal
  ErrL,  // Ignition error - ignition failed after 13 seconds
  ErrH,  // High temperature error - temperature exceeds 615F when probe abnormal
  ErrValve,  // Valve error
  ErrBoardTemp,  // Board temperature error
  ErrThermocouple2,  // Thermocouple 2 error
  ErrThermocouple1Unplug,  // Thermocouple 1 unplugged
  ErrThermocouple2Unplug,  // Thermocouple 2 unplugged
  ErrThermocouple3Unplug  // Thermocouple 3 unplugged
}ErrState;

extern ErrState SystemErrState;  // Current system error state
void WarningDetect(void);  // Warning detection function
void WarningControl(void);  // Warning control function
void Err_Stop(void);  // Error stop function
void WarningTimeFillIrq(void);  // Warning timer interrupt handler

#endif  // Include guard end
