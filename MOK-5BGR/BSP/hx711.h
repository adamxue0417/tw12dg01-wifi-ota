/* HX711 Weight Sensor Module Interface */
/* Header file for HX711 24-bit ADC for weight/load cell measurement */
#ifndef __HX711_H__  // Include guard start
#define __HX711_H__  // Define include guard macro
#include "config.h"  // Include configuration header

/* Function declarations */
void Init_HX711pin(void);  // Initialize HX711 GPIO pins
u32 HX711_Read(void);  // Read 24-bit value from HX711
void Get_Maopi(void);  // Get tare weight (zero calibration)
void Get_Weight(void);  // Calculate actual weight from sensor reading

#endif  // Include guard end
