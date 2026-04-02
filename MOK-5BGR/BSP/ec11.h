/* EC11 Rotary Encoder Module Interface */
/* Header file for EC11 rotary encoder control and event handling */
#ifndef		__EC11_H__  // Include guard start
#define		__EC11_H__  // Define include guard macro
#include "config.h"  // Include configuration header

#define Encoder_ON	1   // Encoder signal high level
#define Encoder_OFF	0  // Encoder signal low level

/* EC11 encoder state enumeration */
typedef enum EC11_STATE {
	EC11_IDLE = 0,        // Idle state - no action
	EC11_LEFT,            // Counter-clockwise rotation
	EC11_RIGHT,           // Clockwise rotation
	EC11_BUT,             // Short button press
	EC11_BUT_LONG,        // Long button press (3 seconds)
	EC11_LEFT_FAST,       // Fast counter-clockwise rotation
	EC11_RIGHT_FAST,      // Fast clockwise rotation
} EC11_STA;

extern EC11_STA ec11_int_event;  // Current encoder event state

/* Function declarations */
void EC11_EXTI_Init(void);  // Initialize external interrupt for EC11
void EC11_KEY_Scan(void);  // Scan encoder rotation events
void ecllEncoderTask(void);  // Encoder task handler
void ExtInit(void);  // External interrupt initialization
void EC11_Clear(void);  // Clear encoder event state
void ec11MessageOutput(void);  // Process encoder interrupt message
void Ec11EncoderScan(void);  // Main encoder scan function

/* Encoder response callback function */
/* Calls appropriate callback based on encoder event */
u8 Ec11Respose(void(*ecllLeftSlowRespose)(),void(*ecllRightSlowRespose)(),
               void(*ecllButtonShortRespose)(),void(*ecllButtonLongRespose)(),
               void(*ecllLeftFastRespose)(),void(*ecllRightFastRespose)());

/* Encoder event handler functions */
void Ec11ResposeNothing(void);       // No operation handler
void EcllLeftSlow(void);             // Left slow rotation handler
void EcllRightSlow(void);            // Right slow rotation handler
void EcllButtonShortPress(void);     // Short button press handler
void EcllButtonLongPress(void);      // Long button press handler
void EcllLeftFast(void);             // Left fast rotation handler
void EcllRightFast(void);            // Right fast rotation handler

#endif  // Include guard end
