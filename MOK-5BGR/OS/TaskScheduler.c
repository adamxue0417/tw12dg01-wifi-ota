/* Task Scheduler Module */
/* Cooperative task scheduler implementation */
/* Provides time-triggered multitasking for embedded systems */
#include "TaskScheduler.h"  // Include scheduler header

#define RETURN_ERROR 1   // Return code for error condition
#define RETURN_NORMAL 0  // Return code for normal operation
#define SCH_REPORT_ERRORS 1  // Enable error reporting

sTask SCH_tasks_G[SCH_MAX_TASKS];  // Global task array - stores all scheduled tasks
SCH_Error_TypeDef Error_Code_G = NOT_ERROR;  // Global error code

void SCH_Go_To_Sleep(void);  // Forward declaration

/* Error tick counter - tracks time since last error occurred */
static uint16_t Error_tick_count_G;

/* Last error code - stores previous error for change detection */
static uint8_t Last_error_code_G = NOT_ERROR;

/* Scheduler initialization function */
/* Clears all task slots and resets error state */
void SCH_Init(void)
{
    uint16_t i;  // Loop counter
    for(i = 0; i < SCH_MAX_TASKS; i++)  // Loop through all task slots
    {
        SCH_Delete_Task(i);  // Clear each task slot
    }
    Error_Code_G = NOT_ERROR;  // Clear error code
    // SysTick timer initialization happens elsewhere
}

/* Scheduler update function */
/* Called from SysTick interrupt every tick (typically 1ms) */
/* Updates delay counters and sets RunMe flags for tasks ready to execute */
/* @return sleepWakeUpFlag - 1 if any task is ready, 0 if system can sleep */
uint8_t SCH_Update(void)
{
	uint16_t Index;  // Task index counter
    uint8_t  sleepWakeUpFlag=0;  // Flag indicating if system should wake up
	for(Index = 0; Index < SCH_MAX_TASKS; Index++)  // Loop through all tasks
	{
		if(SCH_tasks_G[Index].pTask)  // Check if task slot is in use
		{
			if(SCH_tasks_G[Index].Delay == 0)  // Check if delay has expired
			{
				// Task is ready to run
				SCH_tasks_G[Index].RunMe += 1;  // Increment run flag
				if(SCH_tasks_G[Index].Preiod)  // Check if task is periodic
				{
					// Reload delay for next execution
					SCH_tasks_G[Index].Delay = SCH_tasks_G[Index].Preiod;
				}
                sleepWakeUpFlag=1;  // Set wake up flag
			}
			else
			{
				// Task is not ready yet, decrement delay
				SCH_tasks_G[Index].Delay -= 1;
			}
		}
	}
    return sleepWakeUpFlag;  // Return wake up status
}

/* Add task function */
/* Adds a new task to the scheduler */
/* @param pFunction - Pointer to task function to execute */
/* @param Delay - Initial delay before first execution (in ticks) */
/* @param Period - Period for repeated execution (0 = one-shot task) */
/* @return Task index if successful, SCH_MAX_TASKS if failed */
uint16_t SCH_Add_Task(void(*pFunction)(void), const uint16_t Delay, const uint16_t Period)
{
	uint16_t Index = 0;  // Start from first slot
	// Find first empty task slot
	while((SCH_tasks_G[Index].pTask != 0) && (Index < SCH_MAX_TASKS))
	{
		Index++;  // Move to next slot
	}
	// Check if we reached end of task array
	if(Index == SCH_MAX_TASKS)
	{
		// Task array is full
		// Cannot add new task
		// Set global error code
		Error_Code_G = ERROR_SCH_TOO_MANY_TASKS;
		return SCH_MAX_TASKS;  // Return error code
	}
	// Found empty slot, add task
	SCH_tasks_G[Index].pTask = pFunction;  // Store function pointer
	SCH_tasks_G[Index].Delay = Delay;      // Store initial delay
	SCH_tasks_G[Index].Preiod = Period;    // Store period
	SCH_tasks_G[Index].RunMe = 0;          // Clear run flag
	return Index;  // Return task index for future reference (deletion, etc.)
}

/* Dispatch tasks function */
/* Main scheduler loop - executes all ready tasks */
/* Should be called repeatedly from main loop */
void SCH_Dispatch_Tasks(void)
{
	uint16_t Index;  // Task index counter
	// First pass: dispatch all ready tasks
	for(Index = 0; Index < SCH_MAX_TASKS; Index++)  // Loop through all tasks
	{
		if(SCH_tasks_G[Index].RunMe > 0)  // Check if task is ready to run
		{
			(*SCH_tasks_G[Index].pTask)();  // Execute task function
			SCH_tasks_G[Index].RunMe -= 1;  // Decrement run flag
			// If this is a one-shot task, automatically delete it
			// Periodic tasks will continue running
			if(SCH_tasks_G[Index].Preiod == 0)  // Check if one-shot task
			{
				SCH_Delete_Task(Index);  // Remove from scheduler
			}
		}
	}
	SCH_Report_Status();  // Report any errors
	// Prepare to go to sleep if no tasks ready
	SCH_Go_To_Sleep();
}

/* Delete task function */
/* Removes a task from the scheduler */
/* @param Task_Index - Index of task to delete */
/* @return RETURN_NORMAL if successful, RETURN_ERROR if failed */
uint8_t SCH_Delete_Task(const uint16_t Task_Index)
{
	uint8_t Return_code;  // Return value
	if(SCH_tasks_G[Task_Index].pTask == 0)  // Check if slot is already empty
	{
		// Task slot is empty - cannot delete
		// Set global error code
		Error_Code_G = ERROR_SCH_CANOT_DELETE_TASK;
		// Return error code
		Return_code = RETURN_ERROR;
	}
	else
	{
		Return_code = RETURN_NORMAL;  // Normal deletion
	}
	// Clear task slot
	SCH_tasks_G[Task_Index].pTask = 0x00000000;  // Clear function pointer
	SCH_tasks_G[Task_Index].Delay = 0;           // Clear delay
	SCH_tasks_G[Task_Index].Preiod = 0;          // Clear period
	SCH_tasks_G[Task_Index].RunMe = 0;           // Clear run flag
	return Return_code;  // Return operation result
}

/* Report status function */
/* Reports scheduler error status via LED or other indicator */
/* Automatically clears errors after timeout */
void SCH_Report_Status(void)
{
#ifdef SCH_REPORT_ERRORS  // Only compile if error reporting is enabled
	// Only report when error state changes
	// Detect new error code
	if(Error_Code_G != Last_error_code_G)
	{
		// Error state has changed - update LED indication
		Last_error_code_G = Error_Code_G;  // Store new error code

		if(Error_Code_G != 0)  // If there is an error
		{
			Error_tick_count_G = 60000;  // Set timeout (60 seconds at 1ms tick)
		}
		else  // No error
		{
			Error_tick_count_G = 0;  // Clear timeout counter
		}
	}
	else  // Error code unchanged
	{
		if(Error_tick_count_G != 0)  // If error timeout is active
		{
			if(--Error_tick_count_G == 0)  // Decrement and check if expired
			{
				Error_Code_G = NOT_ERROR;  // Clear error code after timeout
			}
		}
	}
#endif
}

/* Restart delay function */
/* Resets the delay counter for a specific task */
/* @param i - Task index */
void restartDelay(uint8_t i)
{
	SCH_tasks_G[i].Delay = SCH_tasks_G[i].Preiod;  // Reset delay to period value
}

/* Go to sleep function */
/* Puts processor into low power mode when no tasks are ready */
/* Currently a placeholder - can be implemented for power saving */
static void SCH_Go_To_Sleep(void)
{
	// Power saving mode can be implemented here
	// Examples: WFI (Wait For Interrupt), SLEEP mode, etc.
	// Currently does nothing
}
