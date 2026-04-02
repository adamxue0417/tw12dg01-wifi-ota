#ifndef		__CONFIG_H__
#define		__CONFIG_H__
/***************************单片机的头文件******************************/
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "stdint.h"
#include "stdio.h"
#include "stm32f030xc.h"
/******************数据类型定义********************************/
#include "gpio.h"
//#include "bh66f5242.h"
#include "delay.h"
//#include "PID.h"
#include "crc.h"
//#include "led.h"
//#include "fan.h"
//#include "touch_screen.h"
//#include "rtd_temp_control.h"
//#include "rtd_temp_set.h"
//#include "shutdown.h"
//#include "warning.h"
#include "main_control.h"
//#include "battery_level.h"
//#include "TaskScheduler.h"
//#include "key.h"
//#include "LIS2DH12_ACC_driver.h"
//#include "radio_controller.h"
#include "bootload.h"
//#include "esp32.h"
//系统参数的定义
#define ShutdownTime                30*60    //30min   
//#define InTempSetMin                500
//#define InTempSetMax                1200
#define WarningTemp_ErH             900
#define WarningTemp_ErL             -30
#define UnitF                       0
#define UnitC                       1
#define fan_speed_percent           5  //0~10值  代表0% ~ 100%
#define mot_speed_percent           4  //0~10值  代表0% ~ 100%
#define mot_dir_cw                  1  //0 反转   1正转
#define adjust_mot_speed_percent    10  //0~10值  代表0% ~ 100%
#define adjust_mot_dir_cw           1  //0 反转   1正转
#define adjust_mot_dir_ccw          0  //0 反转   1正转
#define IGNITOR_CONTROL_PERCENT     8
#define VALVE_CONTROL_PERCENT       8
#define ThermocoupleWarningValue    120
#define InTemp_channel              0
#define Thermocouple1_channel       1
#define Thermocouple2_channel       2
#define Thermocouple3_channel       3
#define Thermocouple4_channel       4
#define Thermocouple5_channel       5

#define system_version               129

#define VOLSET         TIM1->CCR4
#define delay_ms(X)    HAL_Delay(X);   
#define SDA_read       HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8)
#define SCL_L          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9,GPIO_PIN_SET)
#define SDA_L          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,GPIO_PIN_SET)
#define SCL_H          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9,GPIO_PIN_SET)
#define SDA_H          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,GPIO_PIN_SET)
#define LEDBLINK       HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_2)
#define CHnEN(X)       if(X){HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,GPIO_PIN_SET);}else{HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,GPIO_PIN_RESET);}
#define WIFI_EN(X)     if(X){HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_SET);}else{HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_RESET);}
#define POWER(X)       if(X){HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14,GPIO_PIN_SET);}else{HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14,GPIO_PIN_RESET);}
#define DCINT          HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12)
#define POWER_Detect   HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1)
#define FANDEC         HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8)
#define STAT           HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15)
#define BUZZ_EN(X)     		 if(X){HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0,GPIO_PIN_SET);}else{HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0,GPIO_PIN_RESET);}
#define KEY_DETECT     		 HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1)
#define DISP_power_en(X)   if(X){HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12,GPIO_PIN_SET);}else{HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12,GPIO_PIN_RESET);}
#define FAN_RUN_LED(X)     if(X){HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15,GPIO_PIN_SET);}else{HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15,GPIO_PIN_RESET);}

typedef enum 
{
	idle,	
	charge,
	rtd_temp_control,
	shutdown,
	warning,
	ota
}_work_process;
extern _work_process work_process,work_process_backup;


typedef struct 
{
  int	InTempSet;
	uint16_t Timer1MinutesAct;
	uint16_t Timer2MinutesAct;
  uint16_t shutdown_process;
	uint16_t fan_frequency;
	uint8_t fan_run_state;
	uint16_t proble1_set_temp;
	uint16_t proble2_set_temp;
	uint16_t proble3_set_temp;
	uint16_t proble4_set_temp;	
	uint8_t lowfuel_tip_flag;
	uint8_t proble1_tip_flag;	
	uint8_t proble2_tip_flag;		
	uint8_t proble3_tip_flag;		
	uint8_t proble4_tip_flag;	
  uint8_t settings_unites_act;	
	uint8_t first_pluge_flag;
	uint16_t reset_wifi_bluetooth;            



}_system_data;   
extern _system_data system_data;   



#endif

