/* EC11 Rotary Encoder Module */
/* This module handles EC11 rotary encoder input processing and event detection */
#include "config.h"  // Include configuration header

EC11_STA ec11_int_event = EC11_IDLE;  // Current encoder event state
static uint8_t EncoderDelay;  // Encoder delay for long press detection
static uint16_t  step_left;   // Left rotation step counter
static uint16_t  step_right;  // Right rotation step counter

/* Clear encoder state function */
/* Resets all encoder counters and event flags */
void EC11_Clear(void)
{
	step_left = 0;   // Reset left rotation counter
	step_right = 0;  // Reset right rotation counter
	ec11_int_event = EC11_IDLE;  // Set state to idle
}

/* Encoder message output function */
/* Called from external interrupt to determine rotation direction */
/* Rotation direction detection: */
/* LEFT:  A falls, B = 0 (pattern: 01) */
/* RIGHT: A falls, B = 1 (pattern: 10) */
void ec11MessageOutput(void)
{
      if((Ec11A== Encoder_OFF)&&(Ec11B == Encoder_OFF))  // Both A and B are low
      {
	      ec11_int_event = EC11_RIGHT;  // Clockwise rotation detected
		  step_right+=5;  // Increment right step counter
      }
      else if((Ec11A== Encoder_OFF)&&(Ec11B == Encoder_ON))  // A low, B high
      {
	      ec11_int_event = EC11_LEFT;  // Counter-clockwise rotation detected
		  step_left +=5;  // Increment left step counter
      }
      if(step_left>0)  // Fix timing issue when switching rotation direction
      {
          step_right=0;  // Clear opposite direction counter
          ec11_int_event = EC11_LEFT;  // Set event to left
      }
}

/* Encoder key scan function */
/* Detects fast rotation based on step accumulation */
void EC11_KEY_Scan(void)
{
      if ( step_left >= 20) {  // If left steps exceed threshold
              ec11_int_event = EC11_LEFT_FAST;  // Fast left rotation
      }
      if ( step_right >= 20) {  // If right steps exceed threshold
              ec11_int_event = EC11_RIGHT_FAST;  // Fast right rotation
      }
      step_left = 0;   // Reset left counter
      step_right = 0;  // Reset right counter
}

/* Encoder button scan function */
/* Detects short and long button presses */
void EC11_BUT_Scan(void)
{
      static int time_remain = 0;  // Time counter for press duration
      static uint8_t OutputEC11_BUT_LONGFlag=0;  // Long press flag
      EncoderDelay=50;  // Set long press threshold (50 * 10ms = 500ms)
      if (Ec11Button == Encoder_OFF)  // Button is pressed (active low)
      {
            HAL_Delay(10);  // Debounce delay
            if (Ec11Button == Encoder_OFF)  // Confirm button still pressed
            {
                    if(time_remain < EncoderDelay)  // If not yet reached long press time
                    {
                            time_remain++;  // Increment time counter
							OutputEC11_BUT_LONGFlag=1;  // Set long press flag
                    }
                    else  // Long press threshold reached
                    {
                             if(OutputEC11_BUT_LONGFlag)  // If long press not yet output
							 {
							     OutputEC11_BUT_LONGFlag=0;  // Clear flag
								 ec11_int_event = EC11_BUT_LONG;  // Set long press event
							 }
                    }
            }
      }
      else  // Button is released
      {
          if((time_remain<EncoderDelay)&&(0<time_remain))  // Short press detected
		  {
		      time_remain=0;  // Reset counter
			  ec11_int_event = EC11_BUT;  // Set short press event
		  }
          else if (time_remain >= EncoderDelay)  // Was a long press
		  {
		      time_remain=0;  // Reset counter
		  }
          else {}  // No press detected
      }
}

/* Encoder scan function */
/* Main function to scan both rotation and button events */
void Ec11EncoderScan(void)
{
     EC11_KEY_Scan();  // Scan rotation events
     EC11_BUT_Scan();  // Scan button events
}

/* Encoder response function */
/* Executes callback functions based on current encoder event */
/* Returns operation flag indicating if an event was processed */
u8 Ec11Respose(void(*EcllLeftSlowRespose)(),void(*EcllRightSlowRespose)(),
               void(*EcllButtonShortRespose)(),void(*EcllButtonLongRespose)(),
			   void(*EcllLeftFastRespose)(),void(*EcllRightFastRespose)())
{
	    u8 operate_flag=0;  // Operation flag to indicate event processed
      switch(ec11_int_event)  // Check current event
      {
          case EC11_IDLE:  // No event
		      operate_flag=0;
			  break;
          case EC11_LEFT:  // Left slow rotation
		      ec11_int_event=EC11_IDLE;  // Clear event
              (*EcllLeftSlowRespose)();  // Call callback
			  operate_flag=1;  // Set flag
              break;
          case EC11_RIGHT:  // Right slow rotation
		      ec11_int_event=EC11_IDLE;  // Clear event
              (*EcllRightSlowRespose)();  // Call callback
			  operate_flag=1;  // Set flag
              break;
          case EC11_BUT:  // Short button press
		      ec11_int_event=EC11_IDLE;  // Clear event
              (*EcllButtonShortRespose)();  // Call callback
			  operate_flag=1;  // Set flag
              break;
          case EC11_BUT_LONG:  // Long button press
		      ec11_int_event=EC11_IDLE;  // Clear event
              (*EcllButtonLongRespose)();  // Call callback
			  operate_flag=1;  // Set flag
              break;
          case EC11_LEFT_FAST:  // Left fast rotation
		      ec11_int_event=EC11_IDLE;  // Clear event
              (*EcllLeftFastRespose)();  // Call callback
			  operate_flag=1;  // Set flag
              break;
          case EC11_RIGHT_FAST:  // Right fast rotation
		      ec11_int_event=EC11_IDLE;  // Clear event
              (*EcllRightFastRespose)();  // Call callback
			  operate_flag=1;  // Set flag
              break;
      }
	  return operate_flag;  // Return operation status
}

/* No operation response handler */
/* Placeholder function for unused encoder events */
void Ec11ResposeNothing(void)
{
	// No operation
}

/* Left slow rotation handler */
/* Decreases temperature setpoint */
void EcllLeftSlow(void)
{
     if(system_data.InTempSetBackup<=350)  // If temp <= 350F
	 {
	     system_data.InTempSetBackup=system_data.InTempSetBackup-5;  // Decrease by 5F
	 }
	 else  // If temp > 350F
	 {
	     system_data.InTempSetBackup=system_data.InTempSetBackup-10;  // Decrease by 10F
	 }
	 if(system_data.InTempSetBackup<InTempSetMin)  // Check minimum limit
	 {
	     system_data.InTempSetBackup=InTempSetMin;  // Clamp to minimum
	 }
}

/* Right slow rotation handler */
/* Increases temperature setpoint */
void EcllRightSlow(void)
{
	 if(system_data.InTempSetBackup>=350)  // If temp >= 350F
	 {
	     system_data.InTempSetBackup=system_data.InTempSetBackup+10;  // Increase by 10F
	 }
	 else  // If temp < 350F
	 {
	     system_data.InTempSetBackup=system_data.InTempSetBackup+5;  // Increase by 5F
	 }
	 if(system_data.InTempSetBackup>InTempSetMax)  // Check maximum limit
	 {
	     system_data.InTempSetBackup=InTempSetMax;  // Clamp to maximum
	 }
}

/* Button short press handler */
/* Toggles between temperature setting mode and running mode */
void EcllButtonShortPress(void)
{
	 if(work_process==rtd_temp_set)  // If in temperature setting mode
	 {
	     work_process=work_process_backups;  // Restore previous mode
		 system_data.InTempSet=system_data.InTempSetBackup;  // Save new setpoint
	 }
	 else  // If in other mode
	 {
	     work_process_backups=work_process;  // Backup current mode
	     work_process=rtd_temp_set;  // Enter temperature setting mode
		 system_data.InTempSetBackup=system_data.InTempSet;  // Load current setpoint
	 }
	 BuzzOn();  // Sound buzzer for feedback
}

/* Button long press handler */
/* Currently not implemented */
void EcllButtonLongPress(void)
{
	// No operation
}

/* Left fast rotation handler */
/* Fast decrease of temperature setpoint (currently disabled) */
void EcllLeftFast(void)
{
	// Fast adjustment logic is commented out:
	// system_data.InTempSetBackup=system_data.InTempSetBackup-25;
	// if(system_data.InTempSetBackup<InTempSetMin){system_data.InTempSetBackup=InTempSetMin;}
}

/* Right fast rotation handler */
/* Fast increase of temperature setpoint (currently disabled) */
void EcllRightFast(void)
{
	// Fast adjustment logic is commented out:
	// system_data.InTempSetBackup=system_data.InTempSetBackup+25;
	// if(system_data.InTempSetBackup>InTempSetMax){system_data.InTempSetBackup=InTempSetMax;}
}
