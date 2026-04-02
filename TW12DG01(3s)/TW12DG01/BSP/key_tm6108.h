#ifndef  __KEY_TM6108_H__
#define   __KEY_TM6108_H__
#include "config.h"
#define Key0  0
#define Key1  1
#define Key2  2
#define Key3  3
#define Key4  4
#define Key5  5
#define Key6  6
#define Key7  7
#define KeyNumber   7

#define KeyUp            0x01
#define KeyDown          0x02
#define KeyStart         0x04
#define PushToIgnitor    0x08
#define KeySet           0x10
#define KeySelect        0x20
#define KeyCF            0x03


//touchkey
#define key_sda          				  HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_10)
#define key_scl_h                 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11,GPIO_PIN_SET)
#define key_scl_l                 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11,GPIO_PIN_RESET)
#define key_sda_h                 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10,GPIO_PIN_SET)

typedef enum KeyState
{
   Idle=0,
   ShortPress,
   LongPress
}_KeyState;
extern _KeyState KeyState[KeyNumber];
void KeyScan(void);
//u8 KeyRespose(void(*Key0ShortPress)(),void(*Key1ShortPress)(),void(*Key2ShortPress)(),void(*Key3ShortPress)(),void(*Key4ShortPress)(),void(*Key5ShortPress)(),void(*Key6ShortPress)(),
//	              void(*Key0LongPress)() ,void(*Key1LongPress)() ,void(*Key2LongPress)(), void(*Key3LongPress)(), void(*Key4LongPress)() ,void(*Key5LongPress)() ,void(*Key6LongPress)() );	
u8 KeyRespose(void(*Key0ShortPress)(),void(*Key1ShortPress)(),void(*Key2ShortPress)(),void(*Key3ShortPress)(),
	              void(*Key0LongPress)() ,void(*Key1LongPress)() ,void(*Key2LongPress)(), void(*Key3LongPress)() );	

void KeyResposeNothing(void);   
void KeyUpShortPress(void);
void KeyDownShortPress(void);
void KeyStartShortPress(void);
void KeyPushShortPress(void);
void KeySetShortPress(void);
void KeySelectShortPress(void);
void KeyUniteShortPress(void);   
void KeyPushLongPress(void);
void KeyStartLongPress(void);
void KeyUpLongPress(void);
void KeyDownLongPress(void);

extern u8 SetTimerFlag;
extern u8 ArrievedTimeFlag;
#endif
