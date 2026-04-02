#include "config.h"	
#include "stm32f0xx_hal_flash.h"	

#define VECTOR_SIZE    46*4
//u8  UPGRADE[4]={0x1A,0x1A,0x2B,0x2B}; //固件需要更新标志0x1A 0x1A 0x2B 0x2B
uint16_t	IAPBUF[1030];				  //2K字节		
uint8_t   Send[]={0x01,0x02};
uint16_t	flashBUF[512]; //定义FLASH存储参数缓存;1K字节存储。因为STM32内部FLASH存取为半字(u16)读写，参数为功率和定时组合
iapfun jump2app; 
//跳转到应用程序段
//appxaddr:用户代码起始地址.
void iap_load_app(uint32_t appxaddr)
{
	if(((*(volatile uint32_t*)appxaddr)&0x2FFE0000)==0x20000000)	//检查栈顶地址是否合法.
	{ 
		jump2app=(iapfun)*(volatile uint32_t*)(appxaddr+4);		//用户代码区第二个字为程序开始地址(复位地址)		
		__set_MSP(*(volatile uint32_t*)appxaddr);					//初始化APP堆栈指针(用户代码区的第一个字用于存放栈顶地址)
		jump2app();									        //跳转到APP.
	}
}
void FLASH_ErasePage(uint32_t addr)
{
    uint32_t PageError = 0;
    
    FLASH_EraseInitTypeDef  FlashEraseInit = 
    {
        .TypeErase = FLASH_TYPEERASE_PAGES,
        .PageAddress = addr,
        .NbPages = 1,
    };
    HAL_FLASHEx_Erase(&FlashEraseInit,&PageError);
}
void UP_success(void)//搬运成功之后
{
	uint8_t i;
	uint32_t j,k=0;
	flashBUF[0] = 0x3c3c;
	flashBUF[1] = 0x4d4d;
	flashBUF[2] = 0x5e5e;	//标志位
	__disable_irq();   // 关闭总中断
	HAL_FLASH_Unlock();
//清楚所有挂起标志位
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP|FLASH_FLAG_PGERR|FLASH_FLAG_WRPERR);
	FLASH_ErasePage(UPGRADEaddr1);												//先擦后写
	for(i=0;i<3;i++)															//u8变成u16后的字节数据					   
	{
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD,(UPGRADEaddr1+i*2),flashBUF[i]);//flash  为一个字节存储，16位数据必须地址加2
	}
	HAL_FLASH_Lock();
	__enable_irq();    // 开启总中断
}
void VECT_TAB_OFFSET(uint32_t offset_addr)
{
     memcpy((void*)0x20000000,(void*)offset_addr,VECTOR_SIZE);
		 __HAL_SYSCFG_REMAPMEMORY_SRAM();
	   //__HAL_RCC_PWR_CLK_ENABLE();

}
void bootload_task(void)
{
	uint8_t i;
	uint32_t j;
	uint16_t iapf0,iapf1;		
	//uart_init(115200);	 //串口初始化为9600
  //IO_Init();
	__disable_irq();   // 关闭总中断
	iapf0 = *(uint16_t*)(UPGRADEaddr1);				//读取固件更新标志位
	iapf1 = *(uint16_t*)(UPGRADEaddr1+2);			//读取固件更新标志位
	__enable_irq();    // 开启总中断
//	USART_SendData(USART1, Send[0]);//向串口1发送数据
//	while(USART_GetFlagStatus(USART1,USART_FLAG_TC)!=SET);//等待发送结束
//	printf("\r\nSTART\r\n\r\n");
//OTA流程，MCU主程序存在B区 接收OTA程序数据包存入A区 存入完成之后重启将A区数据搬运到B区
	
	if((iapf0==0x1A1A)&&(iapf1==0x2B2B)) 	//读出的是1A 1A 2B 2B 用的是新的版本号
	{
		for(i=0;i<55;i++)										//不超过110K程序
		{
			__disable_irq();   // 关闭总中断
			for(j=0;j<1024;j++)								//u8变成u16后的字节数据					   
			{
				IAPBUF[j] = *(uint16_t*)(APP3adress+j*2+i*2048); 	//将临时Flash里的数据读出来	 每次读2K字节
			}
			HAL_FLASH_Unlock();
			__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP|FLASH_FLAG_PGERR|FLASH_FLAG_WRPERR);  
			FLASH_ErasePage(APP2adress+i*2048);			//先擦后写，每次擦除一页地址(2K); //FLASH_Erase_Sector(sect,FLASH_VOLTAGE_RANGE_3);   

			for(j=0;j<1024;j++)											//u8变成u16后的字节数据					   
			{
				HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD,(APP2adress+j*2+i*2048),IAPBUF[j]);//flash  为一个字节存储，16位数据必须地址加2
			}
			HAL_FLASH_Lock();
			__enable_irq();    // 开启总中断
			delay_ms(2);
		}
		delay_ms(30);
		UP_success();		   // 更新标志,下次直接从APP分区启动
		VECT_TAB_OFFSET(0x08009000);
		if (((*(volatile uint32_t*)(APP2adress+4))&0xFF000000) == 0x08000000) 
		{// 判断是否为0X08XXXXXX.
			iap_load_app(APP2adress);// 执行更新后的APP代码
		}
	}
	else 
	{
		VECT_TAB_OFFSET(0x08009000);
	  // 否则执行跳转到出厂的APP
		if (((*(volatile uint32_t*)(APP2adress+4))&0xFF000000) == 0x08000000) 
			{// 判断是否为0X08XXXXXX.
			   iap_load_app(APP2adress);// 执行出厂时的APP代码
		  }
	}
}	 











 




























