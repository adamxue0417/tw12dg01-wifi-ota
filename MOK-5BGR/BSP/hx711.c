/* HX711 Weight Sensor Module */
/* This module interfaces with HX711 24-bit ADC for load cell weight measurement */
#include "config.h"  // Include configuration header

u32 HX711_Buffer;    // Raw HX711 ADC reading buffer
u32 Weight_Maopi;    // Tare weight (zero offset)
int32 Weight_Shiwu;  // Calculated actual weight
u8  Flag_Error=0;    // Error flag for sensor readings

/* Calibration notes: */
/* Different sensors and load cells may have different characteristics */
/* Each sensor needs individual calibration to ensure accurate readings */
/* Adjust GapValue if measurements are offset: */
/* - Increase GapValue if measured weight is too high */
/* - Decrease GapValue if measured weight is too low */
/* GapValue units are in decimal */
#define GapValue 106.5  // Calibration factor for weight conversion

/* Read HX711 sensor function */
/* Reads 24-bit ADC value with gain 128 */
/* Returns raw sensor reading */
u32 HX711_Read(void)
{
	// HX711 reading logic is currently commented out
	// The function implements bit-banging SPI protocol:
	// 1. Wait for DOUT to go low (data ready)
	// 2. Clock out 24 bits of data
	// 3. Send 25th clock pulse to set gain (128)
	// 4. XOR with 0x800000 to convert from offset binary

	// unsigned long count;
	// unsigned char i;
	// DOUT_HX711_H;  // Set DOUT high
	// delay_1us(1);  // Short delay
	// SCK_HX711_L;  // Set clock low
	// count=0;  // Clear count
	// while(DOUT_HX711);  // Wait for data ready (DOUT low)
	// for(i=0;i<24;i++)  // Read 24 bits
	// {
	//   SCK_HX711_H;  // Clock high
	//   count=count<<1;  // Shift count left
	//   delay_1us(1);
	//   SCK_HX711_L;  // Clock low
	//   if(DOUT_HX711)  // Read bit
	//     count++;  // Increment if bit is 1
	//   delay_1us(1);
	// }
	// SCK_HX711_H;  // 25th clock pulse sets gain
	// count=count^0x800000;  // Convert from offset binary
	// delay_1us(1);
	// SCK_HX711_L;  // Clock low
	// return(count);  // Return 24-bit value

	return 0;  // Return 0 since function is disabled
}

/* Get tare weight function */
/* Reads current sensor value as zero reference */
void Get_Maopi(void)
{
	Weight_Maopi = HX711_Read();  // Read and store tare weight
}

/* Get weight function - currently commented out */
/* Calculates actual weight by subtracting tare and applying calibration */
// void Get_Weight(void)
// {
//   HX711_Buffer = HX711_Read();  // Read current sensor value
//   if(HX711_Buffer <= Weight_Maopi)  // Check if reading is valid
//   {
//     Weight_Shiwu = HX711_Buffer;  // Store reading
//     Weight_Shiwu = Weight_Maopi-Weight_Shiwu;  // Subtract tare weight
//     Weight_Shiwu = (int32)((float)Weight_Shiwu/GapValue);  // Apply calibration
//     // Different sensors need different GapValue calibration:
//     // - Increase GapValue if measured weight is too high
//     // - Decrease GapValue if measured weight is too low
//   }
// }
