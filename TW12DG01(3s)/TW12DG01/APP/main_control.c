#include "config.h"

// Global variables
_work_process work_process,work_process_backups;  // Current and backup work process state
_system_data  system_data;  // System data structure
u8 ErrCode=0;  // Error code
u8 BeepOnFlag=0;  // Beep enable flag
u32 SecondCount=0;  // Second counter for timer

// Initialize system data with default values
void SysDataInit(void)
{
	  // Initialize temperature setpoints to 100°F
	  system_data.InTempSet=100;
	  system_data.InTempSetBackup=100;
	  system_data.Probe1Set=100;
	  system_data.Probe2Set=100;
	  system_data.Probe3Set=100;

	  // Initialize temperature unit (0=Fahrenheit, 1=Celsius)
	  system_data.temperature_uints=0;

	  // Initialize probe temperature settings
	  system_data.probe_set_temp[0] = 100;  // Probe 1
      system_data.probe_set_temp[1] = 100;  // Probe 2
      system_data.probe_set_temp[2] = 100;  // Probe 3
}


// Display and timing control variables
u8 DisplayFlashBit=0;  // Display flash bit
u8 MinFlag=0;  // Minute flag

u8 FlashCount=0;  // Flash counter (0-5)
u8 FlashBit=0;  // Flash state bit
u8 Flashtimes=0;  // Flash times counter

// Count time and handle timer functions - called every 100ms
void CountTime(void)
{
	// Toggle flash bit every 500ms (5 * 100ms)
	FlashCount++;
	if(FlashCount>=5)
	{
		FlashCount=0;
		FlashBit=!FlashBit;  // Toggle flash state
	}

	// Handle timer countdown when timer is set and not yet arrived
	if(SetTimerFlag&&ArrievedTimeFlag==0)
	{
		SecondCount++;
		if(SecondCount>=60*10)  // 60 seconds * 10 (100ms ticks)
		{
			SecondCount=0;
			// Fixed: Check before decrement to prevent underflow
			if(system_data.TimerMinutesAct > 0)
			{
				system_data.TimerMinutesAct--;
				if(system_data.TimerMinutesAct == 0)
				{
					ArrievedTimeFlag=1;  // Timer has reached zero
				}
			}
		}
	}
	else
	{
		SecondCount=0;
	}

	// Handle buzzer when timer arrives
	if(ArrievedTimeFlag&&SetTimerFlag)
	{
		if(FlashBit)
		{
			buzz_on;  // Turn on buzzer
		}
		else
		{
			buzz_off;  // Turn off buzzer
			Flashtimes++;
			// Fixed: Added overflow protection
			if(Flashtimes > 250) Flashtimes = 35;  // Prevent overflow
		}
		// Stop after 35 flashes (approximately 3.5 seconds)
		if(Flashtimes>=35){SetTimerFlag=0;ArrievedTimeFlag=0;Flashtimes=0;}
	}
}


// Handle beep operation with timeout - called every 100ms
void BeepWork(void)
{
	static u8 i=0;  // Previous BeepOnFlag state
	static u8 Time=0;  // Beep timeout counter

	// Detect rising edge of BeepOnFlag
	if(i!=BeepOnFlag)
	{
		Time=30;  // Set timeout to 3 seconds (30 * 100ms)
		FlashBit=1;
		FlashCount=0;
	}

	// Decrement timer
	if(Time>0)
		Time--;
	else
		BeepOnFlag=0;  // Auto-clear BeepOnFlag when timeout

	// Control buzzer based on flash pattern
	if(BeepOnFlag&&Time)
	{
		if(FlashBit)
		{
			buzz_on;  // Turn on buzzer
		}
		else
		{
			buzz_off;  // Turn off buzzer
		}
	}
	else
	{
		buzz_off;  // Ensure buzzer is off
	}

	i=BeepOnFlag;  // Save current state for edge detection
}


// Global variables for main control
uint8_t flame_flag;  // Flame detection flag
Temp_GetTypeDef Temperature;  // Temperature readings structure
u8 testdir;  // Test direction flag

u8 batterylevel=0;  // Battery level (0-100%)

// Main control function - called every 100ms
void MainControl(void)
{
	u8 operate_flag=0;  // Fixed: Moved variable declaration before function calls


	// Temperature reading every 400ms (TempGetCount: 0-4)
	static u8 TempGetCount=3;
	if(TempGetCount>=3)
	{
		TempGetCount=0;
		Temperature=ThermocoupleTempGet_Task();  // Get temperature readings
	}
	else
	{
		TempGetCount++;
	}

	// Get battery level
//	batterylevel = BatteryLevelGet();

	// Handle beep control
	BeepWork();

	// Update display with current work process and temperature
	WorkDisplay(work_process,Temperature,0);

	// State machine for different work processes
	switch(work_process)
	{
		case test:
			// Test mode - no operation
			break;

		case idle:
			// Idle state - control valve and clear errors
			StartUpControlValve(Temperature);
			SystemErrState=NoErr;  // Clear error state
			break;

		case start_up:
			// Start up process - control valve and detect warnings
			StartUpControlValve(Temperature);
			WarningDetect();
			// Handle key responses
			KeyRespose(KeyUpShortPress,KeyDownShortPress,KeyStartShortPress,KeyPushLongPress,
			           KeyUpLongPress,KeyDownLongPress,KeyStartLongPress,KeyUniteShortPress);
			break;

		case rtd_temp_set:
			// RTD temperature setting mode
			RtdTempSetControl(Temperature);
			WarningDetect();
			// Handle key responses
			KeyRespose(KeyUpShortPress,KeyDownShortPress,KeyStartShortPress,KeyPushLongPress,
			           KeyUpLongPress,KeyDownLongPress,KeyStartLongPress,KeyUniteShortPress);
			break;

		case rtd_temp_control:
			// RTD temperature control mode - PID control active
			RuningControl(Temperature);
			WarningDetect();
			// Handle key responses
			KeyRespose(KeyUpShortPress,KeyDownShortPress,KeyStartShortPress,KeyPushLongPress,
			           KeyUpLongPress,KeyDownLongPress,KeyStartLongPress,KeyUniteShortPress);
			break;

		case shutdown:
			// Shutdown state - clear errors
			SystemErrState=NoErr;
			break;

		case warning:
			// Warning/Error state - handle warnings
			WarningControl();
			break;
	}

	// Refresh display mapping
	DisplayMapRefresh();

	// Call timer counting function
	CountTime();
}
