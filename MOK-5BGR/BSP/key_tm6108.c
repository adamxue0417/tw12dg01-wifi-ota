#include "config.h"

// Key state array: 0=key_up 1=key_down 2=key_start 3=key_c_f
_KeyState KeyState[KeyNumber];
u8 time_remain[KeyNumber] = {0,0,0,0};  // Key press time counter
u8 EnterLongPressLock[KeyNumber]= {0,0,0,0};  // Long press lock flag

// Timer flags
u8 SetTimerFlag=0;  // Timer set flag
u8 ArrievedTimeFlag=0;  // Timer arrived flag

// Touch button detection variables
u8 touchkey_read[2]={0xFF,0x00};  // Fixed: Changed from int to u8 for consistency
u8 key_Status=0;  // Current key status
u8 key_Quantity=0;  // Number of keys pressed

// Touch button detection function - reads key data from TM6108 chip
// Returns: Key status byte
u8 TouchButtonDetection(void)
{
	unsigned char i,j;
	static unsigned char first_run_flag=0;

	// Check if touch chip has detected key press (Data line goes low)
	if(key_sda==0)
	{
		// Skip first 3 reads to avoid initial read bug
		if(first_run_flag<3){first_run_flag++;}
		else
		{
			// Read 2 bytes of data from touch chip
			for(j=0;j<2;j++)
			{
				for(i=0;i<8;i++)
				{
					key_scl_l;  // Clock low - chip prepares data
					delay_1us(50);
					touchkey_read[j]=touchkey_read[j]>>1;
					key_scl_h;  // Clock high - read data bit
					delay_1us(50);
					if(key_sda==1)
					{
						touchkey_read[j]|=0x80;  // Set MSB if data high
					}
				}
			}
		}
		key_scl_h;
		key_sda_h;
	}

	// Store key status and quantity
	key_Status=touchkey_read[0];
	key_Quantity=touchkey_read[1];
	return key_Status;
}
uint8_t key_data;  // Inverted key data

// Key scan function - called every 10ms
// Detects short press and long press for each key
void KeyScan(void)
{
	u16 i;
	// Short press flags for each key
	static u8 Key0ShortFlag=0;
	static u8 Key1ShortFlag=0;
	static u8 Key2ShortFlag=0;
	static u8 Key3ShortFlag=0;

	// Scan power key (PA8)
	PowerKey_Scan();

	// Read and invert touch button data
	key_data=~TouchButtonDetection();

	// Process each key
	for(i=0;i<KeyNumber;i++)
		{
				switch(i)
				{
					    // Key0: UP key processing
					    case Key0:
							if (key_data&KeyUp)  // Check if UP key is pressed
							{
									if (key_data&KeyUp)  // Double-check for debounce
									{
												time_remain[i]++;  // Increment press time counter
												if (time_remain[i] < 90)  // Short press threshold: 90 * 10ms = 900ms
												{
														{Key0ShortFlag=1;}  // Mark as potential short press
												}
												else  // Press duration >= 900ms
												{
														// Long press detected at 100 * 10ms = 1000ms (1 second)
														if(time_remain[i]==100){time_remain[i]=90;Key0ShortFlag=0;KeyState[i] = LongPress;}
												}
									}
							}
							else  // Key released
							{
								if(Key0ShortFlag){Key0ShortFlag=0;KeyState[i] = ShortPress;}  // Confirm short press on release
								time_remain[i]=0;  // Reset press time counter

							}
							break;

						 // Key1: DOWN key processing
						 case Key1:
						 if (key_data&KeyDown)  // Check if DOWN key is pressed
						 {
									if (key_data&KeyDown)  // Double-check for debounce
									{
											time_remain[i]++;  // Increment press time counter
											if (time_remain[i] < 90)  // Short press threshold: 90 * 10ms = 900ms
											{
													{Key1ShortFlag=1;}  // Mark as potential short press
											}
											else  // Press duration >= 900ms
											{
													// Long press detected at 100 * 10ms = 1000ms (1 second)
													if(time_remain[i]==100){time_remain[i]=90;Key1ShortFlag=0;KeyState[i] = LongPress;}
											}
									}
						 }
						 else  // Key released
             {
							 	if(Key1ShortFlag){Key1ShortFlag=0;KeyState[i] = ShortPress;}  // Confirm short press on release
						    time_remain[i]=0;  // Reset press time counter
								system_data.prime_run_state=0;  // Reset prime run state
						 }
						 break;

						 // Key2: ok key processing
						 case Key2:
						 if(key_data&KeyStart)  // Check if ok key is pressed
						 {
									if (key_data&KeyStart)  // Double-check for debounce
									{
											time_remain[i]++;  // Increment press time counter
											if (time_remain[i] < 100)  // Short press threshold: 100 * 10ms = 1000ms
											{
													{Key2ShortFlag=1;}  // Mark as potential short press
											}
											else  // Press duration >= 1000ms
											{
													if(time_remain[i]>=101){time_remain[i]=101;}  // Cap at 101 to prevent overflow
													if(time_remain[i]==100){Key2ShortFlag=0;KeyState[i] = LongPress;}  // Long press detected
											}
									}
						 }
						 else  // Key released
             {
							 	if(Key2ShortFlag){Key2ShortFlag=0;KeyState[i] = ShortPress;}  // Confirm short press on release
						    time_remain[i]=0;  // Reset press time counter
						 }
						 break;

						 // Key3: C/F (Celsius/Fahrenheit) key processing
						 case Key3:
						 if (key_data&KeyCF)  // Check if C/F key is pressed
						 {
							if (key_data&KeyCF)  // Double-check for debounce
							{
									time_remain[i]++;  // Increment press time counter
									if (time_remain[i] < 100)  // Short press threshold: 100 * 10ms = 1000ms
									{
											{Key3ShortFlag=1;}  // Mark as potential short press
									}
									else  // Press duration >= 1000ms
									{
											if(time_remain[i]>=101){time_remain[i]=101;}  // Cap at 101 to prevent overflow
											if(time_remain[i]==100){Key3ShortFlag=0;KeyState[i] = LongPress;}  // Long press detected
									}
							}
						 }
						 else  // Key released
						 {
							 if(Key3ShortFlag){Key3ShortFlag=0;KeyState[i] = ShortPress;}  // Confirm short press on release
						     time_remain[i]=0;  // Reset press time counter
						 }
						 break;

//						 case Key3:
//						 if (key_data&PushToIgnitor)
//						 {
//									//HAL_Delay(10);
//									if (key_data&PushToIgnitor)
//									{
//											time_remain[i]++;
//											if (time_remain[i] < 100)
//											{

//													{Key3ShortFlag=1;}//if(time_remain[i]<2)
//											}
//											else
//											{
//													if(time_remain[i]>=101){time_remain[i]=101;}
//													if(time_remain[i]==100){Key3ShortFlag=0;KeyState[i] = LongPress;}
//											}
//									}
//						 }
//						 else
//             {
//							 	if(Key3ShortFlag){Key3ShortFlag=0;KeyState[i] = ShortPress;}
//						    time_remain[i]=0;
//						 }
//						 break;

//						 case Key4:
//						 if (key_data&KeySet)
//						 {
//									//HAL_Delay(10);
//									if (key_data&KeySet)
//									{
//											time_remain[i]++;
//											if (time_remain[i] < 100)
//											{

//													{Key4ShortFlag=1;}//if(time_remain[i]<2)
//											}
//											else
//											{
//													if(time_remain[i]>=101){time_remain[i]=101;}
//													if(time_remain[i]==100){Key4ShortFlag=0;KeyState[i] = LongPress;}
//											}
//									}
//						 }
//						 else
//             {
//							 	if(Key4ShortFlag){Key4ShortFlag=0;KeyState[i] = ShortPress;}
//						    time_remain[i]=0;
//						 }
//						 break;

//						 case Key5:
//						 if (key_data&KeySelect)
//						 {
//									//HAL_Delay(10);
//									if (key_data&KeySelect)
//									{
//											time_remain[i]++;
//											if (time_remain[i] < 100)
//											{

//													{Key5ShortFlag=1;}//if(time_remain[i]<2)
//											}
//											else
//											{
//													if(time_remain[i]>=101){time_remain[i]=101;}
//													if(time_remain[i]==100){Key5ShortFlag=0;KeyState[i] = LongPress;}
//											}
//									}
//						 }
//						 else
//						{
//							if(Key5ShortFlag){Key5ShortFlag=0;KeyState[i] = ShortPress;}
//							time_remain[i]=0;
//						}
//						 break;

//						 case Key6:
//						 if (key_data&KeyCF)
//						 {
//							//HAL_Delay(10);
//							if (key_data&KeyCF)
//							{
//									time_remain[i]++;
//									if (time_remain[i] < 100)
//									{
//											{Key6ShortFlag=1;}//if(time_remain[i]<2)
//									}
//									else
//									{
//											if(time_remain[i]>=101){time_remain[i]=101;}
//											if(time_remain[i]==100){Key6ShortFlag=0;KeyState[i] = LongPress;}
//									}
//							}
//						 }
//						 else
//						 {
//							 if(Key6ShortFlag){Key6ShortFlag=0;KeyState[i] = ShortPress;}
//						     time_remain[i]=0;
//						 }
//						 break;



				}
		}
}

/**
 * @brief Key response dispatcher function
 * @details Routes key press events to corresponding callback functions
 *          Handles both short press and long press events for all keys
 * @param Key0ShortPress - Callback for UP key short press
 * @param Key1ShortPress - Callback for DOWN key short press
 * @param Key2ShortPress - Callback for START key short press
 * @param Key3ShortPress - Callback for C/F key short press
 * @param Key0LongPress  - Callback for UP key long press
 * @param Key1LongPress  - Callback for DOWN key long press
 * @param Key2LongPress  - Callback for START key long press
 * @param Key3LongPress  - Callback for C/F key long press
 * @return operate_flag - 1 if any key was processed, 0 otherwise
 */
u8 KeyRespose(void(*Key0ShortPress)(),void(*Key1ShortPress)(),void(*Key2ShortPress)(),void(*Key3ShortPress)(),
	              void(*Key0LongPress)() ,void(*Key1LongPress)() ,void(*Key2LongPress)(), void(*Key3LongPress)() )
{
	u8 i,operate_flag=0;
	for(i=0;i<KeyNumber;i++)
	{
		   switch(KeyState[i])  // Check key state: 0=key_up 1=key_down 2=key_start 3=key_c_f
			 {
				 case Idle:break;  // No key action

				 case ShortPress:  // Handle short press events
				      switch(i)  // Dispatch to specific key handler
							{
								  case Key0: (*Key0ShortPress) ();operate_flag=1;break;  // UP key short press
							    case Key1: (*Key1ShortPress) ();operate_flag=1;break;  // DOWN key short press
								  case Key2: (*Key2ShortPress) ();operate_flag=1;break;  // START key short press
							    case Key3: (*Key3ShortPress) ();operate_flag=1;break;  // C/F key short press

							}

							KeyState[i] = Idle;  // Reset key state after processing
					    break;

				 case LongPress:  // Handle long press events
				      switch(i)  // Dispatch to specific key handler
							{
								  case Key0: (*Key0LongPress) ();operate_flag=1;break;  // UP key long press
									case Key1: (*Key1LongPress) ();operate_flag=1;break;  // DOWN key long press
								  case Key2: (*Key2LongPress) ();operate_flag=1;break;  // START key long press
									case Key3: (*Key3LongPress) ();operate_flag=1;break;  // C/F key long press

							}
							KeyState[i] = Idle;  // Reset key state after processing
							break;
			 }
	}
	return operate_flag;  // Return operation flag
}



/**
 * @brief Empty key response function
 * @details Placeholder function for unused key handlers
 *          Does nothing when called - used as default/null handler
 */
void KeyResposeNothing(void)
{
	// No operation - placeholder for business logic
}




/**
 * @brief UP key long press handler
 * @details Currently disabled - intended for rapid value increment
 *          Was designed to increase temperature/timer settings by larger steps
 */
void KeyUpLongPress(void)
{


}

/**
 * @brief UP key short press handler
 * @details Increments probe temperature setpoint by 1 degree
 *          Only active when in rtd_temp_set mode and valid probe is selected
 *          Maximum limit: 250°F
 */
void KeyUpShortPress(void)
{
	// Check if in temperature setting mode and valid probe selected
	if(work_process == rtd_temp_set && system_data.SetIndex >= 1 && system_data.SetIndex <= 3) {
        u8 probe = system_data.current_probe;  // Get current probe index (0-2)
        if(system_data.probe_set_temp[probe] < 250) {  // Check max limit (250°F)
            system_data.probe_set_temp[probe]++;  // Increment temperature by 1 degree
            system_data.display_timer = 0;  // Reset display timer to refresh screen
        }
        //BuzzOn();  // Optional buzzer feedback
    } else {
        // Do nothing if not in temperature setting mode
    }


}

/**
 * @brief DOWN key short press handler
 * @details Decrements probe temperature setpoint by 1 degree
 *          Only active when in rtd_temp_set mode and valid probe is selected
 *          Minimum limit: 50°F
 */
void KeyDownShortPress(void)
{
	// Check if in temperature setting mode and valid probe selected
	if(work_process == rtd_temp_set && system_data.SetIndex >= 1 && system_data.SetIndex <= 3) {
        u8 probe = system_data.current_probe;  // Get current probe index (0-2)
        if(system_data.probe_set_temp[probe] > 50) {  // Check min limit (50°F)
            system_data.probe_set_temp[probe]--;  // Decrement temperature by 1 degree
            system_data.display_timer = 0;  // Reset display timer to refresh screen
        }
        //BuzzOn();  // Optional buzzer feedback
    } else {
        // Do nothing if not in temperature setting mode
    }

	
}

/**
 * @brief DOWN key long press handler
 * @details Currently disabled - intended for rapid value decrement
 *          Was designed to decrease temperature/timer settings by larger steps
 */
void KeyDownLongPress(void)
{
	
}

/**
 * @brief ok key short press handler
 * @details Main navigation control - cycles through system states and probe selection
 *          State machine transitions:
 *          - shutdown -> start_up: Power on sequence
 *          - start_up -> rtd_temp_set: Enter temperature setting mode
 *          - rtd_temp_set: Cycle through probe 1/2/3 settings, then back to start_up
 *          - rtd_temp_control -> rtd_temp_set: Return to setting mode from control mode
 *          - warning: Return to start_up if no error
 */
void KeyStartShortPress(void)
{

    switch(work_process) {
			  case test:break;  // Test mode - no action

        case idle:break;  // Idle mode - no action

        case shutdown:  // Device is shut down
            // Power on the device
            work_process = start_up;  // Transition to startup mode
            system_data.SetIndex = 0;  // Reset setting index
            system_data.current_probe = 0;  // Select probe 1
            system_data.display_mode = 0;  // Show SET mode
            system_data.display_timer = 0;  // Reset display timer
            break;

        case start_up:  // Startup mode
            // Enter temperature setting mode
            work_process = rtd_temp_set;
            system_data.SetIndex = 0;
            system_data.display_mode = 0;
            system_data.display_timer = 0;
            break;

        case rtd_temp_set:  // Temperature setting mode
            // Cycle through probe selection with "?" indicator
            switch(system_data.SetIndex) {
                case 0:
                    // Enter probe 1 setting
                    system_data.SetIndex = 1;
                    system_data.current_probe = 0;  // Probe 1
                    system_data.display_mode = 0;  // Show in SET mode
                    break;
                case 1:
                    // Move to probe 2 setting
                    system_data.SetIndex = 2;
                    system_data.current_probe = 1;  // Probe 2
                    break;
                case 2:
                    // Move to probe 3 setting
                    system_data.SetIndex = 3;
                    system_data.current_probe = 2;  // Probe 3
                    break;
                case 3:
                    // Finish probe setting, return to startup
                    system_data.SetIndex = 0;
                    system_data.display_mode = 0;  // Exit SET mode
                    work_process = start_up;  // Return to startup
                    break;
                default:
                    break;
            }
            break;

        case rtd_temp_control:  // Temperature control mode (running)
            // Return to temperature setting mode with "?" indicator
            work_process = rtd_temp_set;
            system_data.SetIndex = 1;  // Start from probe 1
            system_data.current_probe = 0;
            system_data.display_mode = 0;
            break;

        case warning:  // Warning/error mode
            // Clear warning and return to startup if no error
            if(SystemErrState == NoErr) {
                work_process = start_up;
                system_data.SetIndex = 0;
            }
            break;
    }
    //BuzzOn();  // Optional buzzer feedback

	// Legacy code - old setting index cycling (commented out)
//	switch(system_data.SetIndex)
//		 {
//		case 0:system_data.SetIndex=1;break;
//		case 1:system_data.SetIndex=2;break;
//		case 2:system_data.SetIndex=3;break;
//		case 3:system_data.SetIndex=4;break;
//		case 4:system_data.SetIndex=0;break;
//		default:break;
//		 }
//    if(system_data.turntable_en){system_data.turntable_en=0;}
//    else{system_data.turntable_en=1;} BuzzOn();
}

/**
 * @brief START key long press handler
 * @details Currently disabled - was intended for timer activation
 */
void KeyStartLongPress(void)
{
	// Commented out - reserved for timer functionality
    //system_data.TimerMinutesAct=system_data.TimerHourSet*60+system_data.TimerMinuteSet;BuzzOn();
}

/**
 * @brief PUSH key short press handler
 * @details Currently disabled - was intended for ignitor push button
 */
void KeyPushShortPress(void)
{
	// Commented out - reserved for push to ignitor functionality
    // work_process=start_up;BuzzOn();
}

/**
 * @brief PUSH key long press handler
 * @details Currently disabled - was intended for start/stop toggle
 */
void KeyPushLongPress(void)
{
	// Commented out - reserved for start/stop toggle functionality
//      if(work_process==idle){work_process=start_up;PreHeatCount=0;}
//			else{work_process=idle;}
//			BuzzOn();
}

/**
 * @brief SET key short press handler
 * @details Currently disabled - was intended for entering/cycling through settings menu
 */
void KeySetShortPress(void)
{
	// Commented out - reserved for settings menu navigation
//     if(system_data.SetIndex==0){work_process_backups=work_process;work_process=rtd_temp_set;system_data.SetIndex=1;}
//		 else if(system_data.SetIndex==1){system_data.SetIndex=2;}
//		 else if(system_data.SetIndex==2){system_data.SetIndex=3;}
//		 else if(system_data.SetIndex==3){system_data.SetIndex=4;}
//		 else if(system_data.SetIndex==4){work_process=work_process_backups;SetTimerFlag=1;ArrievedTimeFlag=0;system_data.TimerMinutesAct=system_data.TimerHourSet*60+system_data.TimerMinuteSet;system_data.SetIndex=0;}
//	   BuzzOn();
}

/**
 * @brief SELECT key short press handler
 * @details Currently disabled - was intended for preset menu selection
 *          Was designed to cycle through cooking presets (Neapolitan, New York, Frozen, Manual)
 */
void KeySelectShortPress(void)
{
	// Commented out - reserved for preset menu functionality
//		   system_data.SetIndex=1;
//		   system_data.MenuSet++;if(system_data.MenuSet>4){system_data.MenuSet=1;}
//			 switch(system_data.MenuSet)
//			 {
//				 case 1:system_data.TimerHourSet=0;system_data.TimerMinuteSet=5;system_data.InTempSet=850;break;//neapplitan
//				 case 2:system_data.TimerHourSet=0;system_data.TimerMinuteSet=5;system_data.InTempSet=650;break;//new york
//				 case 3:system_data.TimerHourSet=0;system_data.TimerMinuteSet=5;system_data.InTempSet=750;break;//frozen
//				 case 4:system_data.TimerHourSet=0;system_data.TimerMinuteSet=5;system_data.InTempSet=800;break;//manual
//			 }
//		   BuzzOn();
}

/**
 * @brief UNIT key short press handler (C/F key)
 * @details Toggles temperature display between Celsius and Fahrenheit
 *          Switches system_data.temperature_uints between UnitF and UnitC
 */
void KeyUniteShortPress(void)
{
    // Toggle temperature unit
	   if(system_data.temperature_uints==UnitF)
     {system_data.temperature_uints=UnitC;}  // Switch from Fahrenheit to Celsius
		 else{system_data.temperature_uints=UnitF;}  // Switch from Celsius to Fahrenheit
		// BuzzOn();  // Optional buzzer feedback
}


// Power key detection variables
uint8_t PowerStart = 1;  // Power key state (inverted): 0=pressed, 1=released
uint8_t PowerStart_FallingEdge = 0;  // Falling edge detected flag (press event)

/**
 * @brief Power key scan function
 * @details Scans the power button (PA8) with debounce filtering
 *          Detects falling edge (button press) and updates PowerStart state
 *          Uses 3-count debounce: key must be stable for 3 consecutive reads
 *          Sets PowerStart_FallingEdge flag when button is pressed (1->0 transition)
 */
//void PowerKey_Scan(void)
//{
//	static uint8_t first_scan = 1;  // First scan flag (unused)
//	static uint8_t key_last_state = 1;  // Previous key state
//	static uint8_t debounce_counter = 0;  // Debounce counter
//	uint8_t key_current = PowerStart_Read;  // Read current power key state from hardware

//	// First scan initialization (commented out)
////	if(first_scan) {
////        key_last_state = key_current;
////        PowerStart = key_current;
////        first_scan = 0;
////		    //LCD_POWER_ON;
////        return;  // Skip first scan, return immediately
////    }

//	// Debounce logic: key must be stable for 3 consecutive scans
//	if(key_current == key_last_state)  // Key state unchanged
//	{
//		if(debounce_counter < 3)  // Count up to 3
//		{
//			debounce_counter++;
//		}

//		// Debounce completed after 3 stable reads
//		if(debounce_counter == 3)
//		{
//			// Detect falling edge (button press): transition from 1 to 0
//			if(PowerStart == 1 && key_current == 0)
//			{
//				PowerStart_FallingEdge = 1;  // Set press event flag
//			}

//			PowerStart = key_current;  // Update power key state
//		}
//	}
//	else  // Key state changed
//	{
//		// Reset debounce on state change
//		key_last_state = key_current;
//		debounce_counter = 0;
//	}
//}
//#define SCAN_INTERVAL_MS    10    // 假设10ms扫描一次
//#define LONG_PRESS_TIME     (3000 / SCAN_INTERVAL_MS) // 3秒对应的计数值 (300)

//// 假设该变量由系统电源管理模块控制：1为已开机，0为已关机
//extern uint8_t System_Is_On; 

void PowerKey_Scan(void)
{
    static uint8_t key_last_state = 1;      // 上一次扫描的状态
    static uint8_t debounce_counter = 0;    // 消抖计数
    static uint16_t long_press_counter = 0; // 长按计时器
    
    uint8_t key_current = PowerStart_Read;  // 读取物理引脚：1释放，0按下

    // 1. 基础消抖逻辑（保持原有的3次稳定扫描）
    if(key_current == key_last_state)
    {
        if(debounce_counter < 3) debounce_counter++;
    }
    else
    {
        key_last_state = key_current;
        debounce_counter = 0;
        long_press_counter = 0; // 状态改变，清除长按计数
        return;
    }

    // 2. 当按键状态稳定后 (debounce_counter == 3)
    if(debounce_counter == 3)
    {
        if(key_current == 0) // 按键正被按下
        {
            if(work_process==shutdown) 
            {
                // --- 关机状态：执行长按开机逻辑 ---
                if(long_press_counter < 100)
                {
                    long_press_counter++;
                    if(long_press_counter == 100)
                    {
                        PowerStart_FallingEdge = 1; // 达到2秒，触发开机事件
                    }
                }
            }
            else 
            {
                // --- 开机状态：执行短按关机逻辑 ---
                // 检测下降沿：之前是1(释放)，现在是0(按下)
                if(PowerStart == 1)
                {
                    PowerStart_FallingEdge = 1; // 立即触发关机事件
                }
            }
        }
        else // 按键已释放
        {
            long_press_counter = 0; // 清除计数
        }

        PowerStart = key_current; // 更新当前稳定的逻辑状态
    }
}




