/* RTD Temperature Control Module Interface */
/* Header file for temperature control functions */
#ifndef		__RTD_TEMP_CONTROL_H__  // Include guard start
#define		__RTD_TEMP_CONTROL_H__  // Define include guard macro
#include "config.h"  // Include configuration header

/* Function declaration for running control */
/* Controls temperature during operation mode */
void RuningControl(Temp_GetTypeDef Temperature);

#endif  // Include guard end
