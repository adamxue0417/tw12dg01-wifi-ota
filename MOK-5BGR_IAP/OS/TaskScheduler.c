#include "TaskScheduler.h"
#define RETURN_ERROR 1
#define RETURN_NORMAL 0
#define SCH_REPORT_ERRORS 1 //开启错误检测
sTask SCH_tasks_G[SCH_MAX_TASKS];  //任务队列
SCH_Error_TypeDef Error_Code_G = NOT_ERROR;

void SCH_Go_To_Sleep(void);

//跟踪上次记录错误以来的时间
static uint16_t Error_tick_count_G;

//上次的错误代码（在1 分钟之后复位）
static uint8_t Last_error_code_G = NOT_ERROR;

void SCH_Init(void)
{
    uint16_t i;
    for(i = 0; i < SCH_MAX_TASKS; i++)
    {
        SCH_Delete_Task(i);
    }
    Error_Code_G = NOT_ERROR;
    //systick定时器初始化
}

uint8_t SCH_Update(void) //该函数由systick中断触发
{
	uint16_t Index;
        uint8_t  sleepWakeUpFlag=0;
	for(Index = 0; Index < SCH_MAX_TASKS; Index++)
	{
		if(SCH_tasks_G[Index].pTask)
		{
			if(SCH_tasks_G[Index].Delay == 0)
			{
				//任务需要运行
				SCH_tasks_G[Index].RunMe += 1;
				if(SCH_tasks_G[Index].Preiod)
				{
					//调度周期性的任务再次运行
					SCH_tasks_G[Index].Delay = SCH_tasks_G[Index].Preiod;
				}
                                sleepWakeUpFlag=1;
			}
			else
			{
				//还没准备好运行，延迟减去1
				SCH_tasks_G[Index].Delay -= 1;
			}
		}
	}
        return sleepWakeUpFlag;
}

uint16_t SCH_Add_Task(void(*pFunction)(void), const uint16_t Delay, const uint16_t Period)
{
	uint16_t Index = 0;
	   while((SCH_tasks_G[Index].pTask != 0) && (Index < SCH_MAX_TASKS))
	{
		Index++;
	}
	//是否到达队列结尾？
	if(Index == SCH_MAX_TASKS)
	{
		//任务队列已满
		//
		//设置全局错误变量
		Error_Code_G = ERROR_SCH_TOO_MANY_TASKS;
		return SCH_MAX_TASKS;
	}
	//如果运行到这里说明任务队列中有空间
	SCH_tasks_G[Index].pTask = pFunction;
	SCH_tasks_G[Index].Delay = Delay;
	SCH_tasks_G[Index].Preiod = Period;
	SCH_tasks_G[Index].RunMe = 0;
	return Index; //返回任务的位置（以便以后删除）  
}

void SCH_Dispatch_Tasks(void)
{
	uint16_t Index;
	//调度（运行）下一个任务（如果有任务就绪）
	for(Index = 0; Index < SCH_MAX_TASKS; Index++)
	{
		if(SCH_tasks_G[Index].RunMe > 0)
		{
			(*SCH_tasks_G[Index].pTask)();
			SCH_tasks_G[Index].RunMe -= 1;
			//周期性的任务将自动再次执行
			//如果这是个单次执行的任务，将它从列表中删除
			if(SCH_tasks_G[Index].Preiod == 0)
			{
				SCH_Delete_Task(Index);
			}
		}
	}
	SCH_Report_Status();
	//调度器开始空闲
	SCH_Go_To_Sleep();
}

uint8_t SCH_Delete_Task(const uint16_t Task_Index)
{
	uint8_t Return_code;
	if(SCH_tasks_G[Task_Index].pTask == 0)
	{
		//这里没有任务...
		//
		//设置全局错误变量
		Error_Code_G = ERROR_SCH_CANOT_DELETE_TASK;
		//同时返回错误代码
		Return_code = RETURN_ERROR;
	}
	else
	{
		Return_code = RETURN_NORMAL;
	}
	SCH_tasks_G[Task_Index].pTask = 0x00000000;
	SCH_tasks_G[Task_Index].Delay = 0;
	SCH_tasks_G[Task_Index].Preiod = 0;
	SCH_tasks_G[Task_Index].RunMe = 0;
	return Return_code;
}

void SCH_Report_Status(void)
{
#ifdef SCH_REPORT_ERRORS
	//只在需要报告错误时适用
	//检查新的错误代码
	if(Error_Code_G != Last_error_code_G)
	{
		//LED错误输出
		Last_error_code_G = Error_Code_G;
		
		if(Error_Code_G != 0)
		{
			Error_tick_count_G = 60000;
		}
		else
		{
			Error_tick_count_G = 0;
		}
	}
	else
	{
		if(Error_tick_count_G != 0)
		{
			if(--Error_tick_count_G == 0)
			{
				Error_Code_G = NOT_ERROR;//复位错误
			}
		}
	}
#endif
}
void restartDelay(uint8_t i)
{

	SCH_tasks_G[i].Delay = SCH_tasks_G[i].Preiod;

}
static void SCH_Go_To_Sleep(void)
{

}

