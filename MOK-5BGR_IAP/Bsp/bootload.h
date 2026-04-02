#ifndef _BOOTLOAD_H
#define _BOOTLOAD_H
#include "config.h"

#define UPGRADEaddr1   	0x08005000				//固件更新标识要写入的FLASH的首地址
#define	APP2adress  		0x08009000				//要更新到的地址
#define	APP3adress  		0x08024800				//更新数据暂存的地址

typedef  void (*iapfun)(void);				//定义一个函数类型的参数.

void bootload_task(void);


#endif




