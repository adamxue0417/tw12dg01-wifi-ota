/* Task Scheduler Module Interface */
/* Cooperative task scheduler for embedded systems */
/* Provides time-triggered multitasking without RTOS overhead */
#ifndef  __TASKSCHEDULER_H  // Include guard start
#define  __TASKSCHEDULER_H  // Define include guard macro
#include "stdint.h"  // Include standard integer types

#define SCH_MAX_TASKS 32   // Maximum number of tasks in scheduler

/* Scheduler error code enumeration */
/* Defines all possible error states for the task scheduler */
typedef enum
{
	NOT_ERROR = 0,                                   // No error - normal operation
	ERROR_SCH_TOO_MANY_TASKS,                        // Task array is full, cannot add more tasks
	ERROR_SCH_CANOT_DELETE_TASK,                     // Cannot delete task (task slot is empty)
	ERROR_SCH_WAITING_FOR_SLAVE_TO_ACK,              // Waiting for slave acknowledgment
	ERROR_SCH_WAITING_FOR_START_COMMAND_FROM_MASTER, // Waiting for master start command
	ERROR_SCH_ONE_OR_MORE_SLAVES_DID_NOT_START,      // One or more slaves failed to start
	ERROR_SCH_LOST_SLAVE,                            // Lost connection to slave
	ERROR_SCH_CAN_BUS_ERROR,                         // CAN bus error detected
	ERROR_I2C_WRITE_BYTE_AT34C64                     // I2C write error to AT34C64
}SCH_Error_TypeDef;

/* Task structure definition */
/* Each task contains function pointer, timing, and execution control */
typedef struct
{
	void (*pTask)(void);  // Pointer to task function
	uint16_t Delay;       // Initial delay before first run (in ticks)
	uint16_t Preiod;      // Period for repeated execution (0 = one-shot)
	uint8_t RunMe;        // Run flag - incremented when task is ready to execute
}sTask;

/* Function declarations */
void SCH_Init(void);  // Initialize the task scheduler
uint8_t SCH_Delete_Task(uint16_t index);  // Delete a task from scheduler
void SCH_Dispatch_Tasks(void);  // Execute all ready tasks
void SCH_Report_Status(void);  // Report scheduler error status
void SCH_Go_To_Sleep(void);  // Put processor to sleep (power saving)
uint16_t SCH_Add_Task(void(*pFunction)(void), const uint16_t Delay, const uint16_t Period);  // Add new task
uint8_t SCH_Update(void);  // Update task timing (call from SysTick interrupt)
void SCH_SysTick_Init(void);  // Initialize SysTick timer for scheduler
void restartDelay(uint8_t i);  // Restart delay counter for specified task

#endif  // Include guard end
