//#include "config.h"
//u8 snd_buf[COM_TX1_Lenth];
//u8 wifi_display_num,wifi_display_type; //Display strength in RED   //wifi_display_num=0;	
//u8 blue_display,BLE_paired;
//u8 BLE_display_type;
//u8 AppComPrime=0;//收到app发送过来的primeon命令

//u8 wifi_Firmware_0=0;
//u8 wifi_Firmware_1=0;
//u8 wifi_Firmware_2=0;
//u8 CodeDisplayFlash=0;
//u16 CodeLow=0;
//u16 CodeHigh=0;
//u8  RX1_Buffer[COM_RX1_Lenth];	//接收缓冲

//void SendStatusDataMessage(u8 command,Temp_GetTypeDef Temperature,_system_data  system_data)
//{
//	snd_buf[0]=0xfe;	 
//	snd_buf[1]=command;	 
//	
//	snd_buf[2]=(system_data.InTempSet)%1000/100;//温度百位  RTD SET
//	snd_buf[3]=(system_data.InTempSet)%100/10;//温度十位
//	snd_buf[4]=(system_data.InTempSet)%10/1;//温度个位

//	snd_buf[5]=(0)%1000/100;//温度百位  probec set  牛
//	snd_buf[6]=(0)%100/10;//温度十位
//	snd_buf[7]=(0)%10/1;//温度个位
//	
//	snd_buf[8]=(0)%1000/100;//温度百位  probec set  牛
//	snd_buf[9]=(0)%100/10;//温度十位
//	snd_buf[10]=(0)%10/1;//温度个位	
//	
//	snd_buf[11]=(0)%1000/100;//温度百位  probec set  牛
//	snd_buf[12]=(0)%100/10;//温度十位
//	snd_buf[13]=(0)%10/1;//温度个位	
//	
//	snd_buf[14]=(0)%1000/100;//温度百位  probec set  牛
//	snd_buf[15]=(0)%100/10;//温度十位
//	snd_buf[16]=(0)%10/1;//温度个位		
//	
//	snd_buf[17]=(Temperature.InTtempCalDis)%1000/100;//温度百位  RTD act
//	snd_buf[18]=(Temperature.InTtempCalDis)%100/10;//温度十位
//	snd_buf[19]=(Temperature.InTtempCalDis)%10/1;//温度个位
//	
//	if(TempUnplugeErr[Probe4Temp_ADC]==HaveTempErr)    
//	{
//		snd_buf[20] = TempNop%1000/100;;
//		snd_buf[21] = TempNop%100/10;
//		snd_buf[22] = TempNop%10/1;
//	}
//	else
//	{
//		snd_buf[20]=(Temperature.Proble4)%1000/100;//温度百位  probe1 act
//		snd_buf[21]=(Temperature.Proble4)%100/10;//温度十位
//		snd_buf[22]=(Temperature.Proble4)%10/1;//温度个位
//	}
//	
//	if(TempUnplugeErr[Probe1Temp_ADC]==HaveTempErr)
//	{
//		snd_buf[23] = TempNop%1000/100;;
//		snd_buf[24] = TempNop%100/10;
//		snd_buf[25] = TempNop%10/1;
//	}
//	else
//	{
//		snd_buf[23]=(Temperature.Proble1)%1000/100;//温度百位  probe2 act
//		snd_buf[24]=(Temperature.Proble1)%100/10;//温度十位
//		snd_buf[25]=(Temperature.Proble1)%10/1;//温度个位
//	}
//	
//	if(TempUnplugeErr[Probe2Temp_ADC]==HaveTempErr)
//	{
//		snd_buf[26] = TempNop%1000/100;;
//		snd_buf[27] = TempNop%100/10;
//		snd_buf[28] = TempNop%10/1;
//	}
//	else
//	{
//		snd_buf[26]=(Temperature.Proble2)%1000/100;//温度百位  probe2 act
//		snd_buf[27]=(Temperature.Proble2)%100/10;//温度十位
//		snd_buf[28]=(Temperature.Proble2)%10/1;//温度个位
//	}
//	
//	if(TempUnplugeErr[Probe3Temp_ADC]==HaveTempErr)
//	{
//		snd_buf[29] = TempNop%1000/100;;
//		snd_buf[30] = TempNop%100/10;
//		snd_buf[31] = TempNop%10/1;
//	}
//	else
//	{
//		snd_buf[29]=(Temperature.Proble3)%1000/100;//温度百位  probe2 act
//		snd_buf[30]=(Temperature.Proble3)%100/10;//温度十位
//		snd_buf[31]=(Temperature.Proble3)%10/1;//温度个位
//	}
//	
//	if((work_process==idle)||(work_process==shutdown)) snd_buf[32]=2;//power off
//	else snd_buf[32]=1;
//	
//	if(TempUnplugeErr[InTemp_ADC]==HaveTempErr) snd_buf[33]=1;//没有RTD立刻进入ERR
//	else snd_buf[33]=0;
//	
//	if(SystemErrState==ErrL) snd_buf[34]=1;//牛 flamout err
//	else snd_buf[34]=0;
//	
//	if(SystemErrState==ErrL) snd_buf[35]=1;
//	else snd_buf[35]=0;
//	
//	if(SystemErrState==ErrH) snd_buf[36]=1;
//	else snd_buf[36]=0;	
//	
//	if(SystemErrState==ErrFan) snd_buf[37]=1;
//	else snd_buf[37]=0;
//	
////	if(SystemErrMessage.HotErr) snd_buf[38]=1;//牛 hot err
////	else snd_buf[38]=0;
//  snd_buf[38]=0;

//	if(SystemErrState==ErrMot) snd_buf[39]=1;
//	else snd_buf[39]=0;

////	if(SystemErrMessage.NoPellet) snd_buf[40]=1;//牛 pellet err
////	else snd_buf[40]=0;
//   snd_buf[40]=0;
//	 
//	if(system_data.fan_run_state) snd_buf[41]=1;
//	else snd_buf[41]=0;
//	
//	if(system_data.ignitor_run_state) snd_buf[42]=1;
//	else snd_buf[42]=0;	
//	
//	if(system_data.mot_run_state) snd_buf[43]=1;
//	else snd_buf[43]=0;
//	
//	snd_buf[43]=0;

//	if(system_data.prime_run_state) snd_buf[44]=1;
//	else snd_buf[44]=0;
//	
//	if(system_data.temperature_uints) snd_buf[45]=1;
//	else snd_buf[45]=2;
//	
//	snd_buf[46]=0xff;
//	TX1_Send_U8(47, snd_buf);
//}
//void SendShutdownStatus(u8 status)
//{
//	snd_buf[0]=0xfe;	
//	snd_buf[1]=0x41;	 
//	snd_buf[2]=status;	 
//	snd_buf[3]=0xff;	
//	TX1_Send_U8(4, snd_buf);
//}

//void WIFI_Firmware(void) //获取WIFI固件号
//{
// u8 num=0; 
//	snd_buf[0]=0xfe;	
//	snd_buf[1]=0x33;	 
//	snd_buf[2]=01;	 
//	snd_buf[3]=0xff;	
//	TX1_Send_U8(4, snd_buf);
//	
//// if(COM1.RX_TimeOut>0){COM1.RX_TimeOut--;return;}//等待接收完成
//// num=COM1.RX_Cnt;
////	if (RX1_Buffer[0] != 0xfe) {COM1.RX_Cnt=0;return;}
////	if (RX1_Buffer[num-1] != 0xff) {return;}
////	COM1.RX_Cnt=0;//清零，防止下次再进入
//	delay1ms(100);
//	if(RX1_Buffer[2]==0x33){
//  wifi_Firmware_0=RX1_Buffer[3];
//	wifi_Firmware_1=RX1_Buffer[4];
//	wifi_Firmware_2=RX1_Buffer[5];
//	}
//}

//void AppTask(u8 *data,Temp_GetTypeDef Temperature,_system_data  system_data)
//{
//	u8 snd_len = 0;
//	u8 num=0;
//	u8 i;
//	u16 temp;

////  if(COM1.RX_TimeOut>0){COM1.RX_TimeOut--;return;}//等待接收完成
////	num=COM1.RX_Cnt;
////	if (num < 4) {return;}
////	if (data[0] != 0xfe) {COM1.RX_Cnt=0;return;}
////	if (data[num-1] != 0xff) {return;}
////	COM1.RX_Cnt=0;//清零，防止下次再进入
//	
//	snd_len = num;
//	memset(snd_buf, 0, COM_RX1_Lenth);
//	APPFCUnitConversion();//APP传送温度判断是否需要FC转换

//	switch (data[1])
//	{
//		case 0x01:
//			switch(data[2])
//			{
//				case 0x01://startup
//					if((work_process==idle)||(work_process==shutdown)) work_process=start_up;//Allow power on only after shutdown
//				break;
//				case 0x02://shutdown
//					if((work_process!=idle)&&(work_process!=shutdown)) {work_process=shutdown;system_data.ShutdownTimeFill=ShutdownTime;}//Allow power off only after  power on
//				break;
//			}		
//			memcpy(snd_buf, data, num);
//			break;
//		case 0x02:
//			memcpy(snd_buf, data, num);
//			break;
//    case 0x03:
//			switch(data[2])
//			{
//				case 0x01://grill set temp
//					if(SystemDisplaySetTimeState==DisplayIdle)//只有菜单不运行才允许
//					{
//						SystemDisplaySetTempState=DisplaySet;MenuBackTimer=BackTimer;
//						SystemDisplaySetProbeState=DisplayIdle;
//						SetTempUp(&Temperature.InTempSetValue);
//						Temperature.InTempSetValueEdit=Temperature.InTempSetValue;
////						if(Temperature.TempSetSwitch<10) Temperature.TempSetSwitch++;
////						SwitchConverSetTemp();
//						memcpy(snd_buf, data, num);
//					}
//				break;
//				case 0x02://probe1 set temp
//					if(Temperature.ProbleC!=TempErr) //err不起作用
//					{
//						SystemDisplaySetProbeState=DisplaySet;
//						SystemDisplaySetTempState=DisplayIdle;//同时跳出设定grill界面
//						if(Recipe_Start_In) SystemDisplaySetTimeState=DisplayTimeSetRun;//菜单运行一次后，跳入到菜单运行界面，否则跳入到空闲界面
//						else SystemDisplaySetTimeState=DisplayIdle;
//						MenuBackTimer=BackTimer;
//						if(Temperature.TemperatureUnits==TemperatureC) {Temperature.ProbeCSetValue+=18;} else{Temperature.ProbeCSetValue+=50;}//probe set 扩大10倍，保留了一个小数。摄氏度每次加1C（1.8F），华氏度每次加5F
//						if(Temperature.ProbeCSetValue>Temperature.ProbeSetMaxValue) Temperature.ProbeCSetValue=Temperature.ProbeSetMaxValue;
//						Temperature.ProbeCSetTempDone=1;//确定设定
//						memcpy(snd_buf, data, num);
//					}
//				break;
//			}
//			break;
//		case 0x04:
//			switch(data[2])
//			{
//				case 0x01://grill set temp
//					if(SystemDisplaySetTimeState==DisplayIdle)//只有菜单不运行才允许
//					{
//						SystemDisplaySetTempState=DisplaySet;MenuBackTimer=BackTimer;
//						SystemDisplaySetProbeState=DisplayIdle;
////						if(Temperature.TempSetSwitch>1) Temperature.TempSetSwitch--;
////						SwitchConverSetTemp();
//						SetTempDown(&Temperature.InTempSetValue);
//						Temperature.InTempSetValueEdit=Temperature.InTempSetValue;
//						memcpy(snd_buf, data, num);
//					}
//				break;
//				case 0x02://probe1 set temp
//					if(Temperature.ProbleC!=TempErr) //err不起作用
//					{
//						SystemDisplaySetProbeState=DisplaySet;
//						SystemDisplaySetTempState=DisplayIdle;//同时跳出设定grill界面
//						if(Recipe_Start_In) SystemDisplaySetTimeState=DisplayTimeSetRun;//菜单运行一次后，跳入到菜单运行界面，否则跳入到空闲界面
//						else SystemDisplaySetTimeState=DisplayIdle;
//						MenuBackTimer=BackTimer;
//						if(Temperature.TemperatureUnits==TemperatureC) {Temperature.ProbeCSetValue-=18;} else{Temperature.ProbeCSetValue-=50;}//probe set 扩大10倍，保留了一个小数。摄氏度每次加1C（1.8F），华氏度每次加5F
//						if(Temperature.ProbeCSetValue<Temperature.ProbeSetMinValue) Temperature.ProbeCSetValue=Temperature.ProbeSetMinValue;
//						Temperature.ProbeCSetTempDone=1;//确定设定
//						memcpy(snd_buf, data, num);
//					}
//				break;
//			}
//		
//			break;
//		case 0x05:
//			switch(data[2])
//			{
//				case 0x01://grill set temp
//					if(SystemDisplaySetTimeState==DisplayIdle)//只有菜单不运行才允许
//					{
//						SystemDisplaySetTempState=DisplaySet;MenuBackTimer=BackTimer;
//						SystemDisplaySetProbeState=DisplayIdle;
//						temp=data[3]%10*100+data[4]%10*10+data[5]%10;
//						
//						if(Temperature.TemperatureUnits==TemperatureC) {//解决摄氏度和华氏度转换不匹配问题
//						temp=9*temp/5+32;//转换成华氏度
//						if(temp%5<=2) temp=temp-temp%5;//012显示0
//						else temp=temp+(5-temp%5);}//34显示5

//						Temperature.InTempSetValue=temp;
//						Temperature.InTempSetValueEdit=Temperature.InTempSetValue;
//					
//						memcpy(snd_buf, data, num);
//					}
//				break;
//				case 0x02://probe1 set temp
//					if(Temperature.ProbleC!=TempErr) //err不起作用
//					{
//						SystemDisplaySetProbeState=DisplaySet;
//						SystemDisplaySetTempState=DisplayIdle;//同时跳出设定grill界面
//						if(Recipe_Start_In) SystemDisplaySetTimeState=DisplayTimeSetRun;//菜单运行一次后，跳入到菜单运行界面，否则跳入到空闲界面
//						else SystemDisplaySetTimeState=DisplayIdle;
//						MenuBackTimer=BackTimer;
//						
//						temp=data[3]%10*100+data[4]%10*10+data[5]%10;
//						
//						if(Temperature.TemperatureUnits==TemperatureC) Temperature.ProbeCSetValue=temp*9/5+32;//转换成华氏度，扩大10倍
//						else Temperature.ProbeCSetValue=temp;
//						if(Temperature.ProbeCSetValue<Temperature.ProbeSetMinValue) Temperature.ProbeCSetValue=Temperature.ProbeSetMinValue;
//						else if(Temperature.ProbeCSetValue>Temperature.ProbeSetMaxValue) Temperature.ProbeCSetValue=Temperature.ProbeSetMaxValue;
////						Temperature.Probe1SetTempDone=1;//确定设定
//						memcpy(snd_buf, data, num);
//					}
//				break;
//				case 0x03://probe1 set temp
//					if(Temperature.Proble1!=TempErr) //err不起作用
//					{
//						SystemDisplaySetProbeState=DisplaySet;
//						SystemDisplaySetTempState=DisplayIdle;//同时跳出设定grill界面
//						if(Recipe_Start_In) SystemDisplaySetTimeState=DisplayTimeSetRun;//菜单运行一次后，跳入到菜单运行界面，否则跳入到空闲界面
//						else SystemDisplaySetTimeState=DisplayIdle;
//						MenuBackTimer=BackTimer;
//						
//						temp=data[3]%10*100+data[4]%10*10+data[5]%10;
//						
//						if(Temperature.TemperatureUnits==TemperatureC) Temperature.Probe1SetValue=temp*9*10/5+32;//转换成华氏度，扩大10倍
//						else Temperature.Probe1SetValue=temp;
//						if(Temperature.Probe1SetValue<Temperature.ProbeSetMinValue) Temperature.Probe1SetValue=Temperature.ProbeSetMinValue;
//						else if(Temperature.Probe1SetValue>Temperature.ProbeSetMaxValue) Temperature.Probe1SetValue=Temperature.ProbeSetMaxValue;
////						Temperature.Probe1SetTempDone=1;//确定设定
//						memcpy(snd_buf, data, num);
//					}
//				break;
//				case 0x04://probe1 set temp
//					if(Temperature.Proble2!=TempErr) //err不起作用
//					{
//						SystemDisplaySetProbeState=DisplaySet;
//						SystemDisplaySetTempState=DisplayIdle;//同时跳出设定grill界面
//						if(Recipe_Start_In) SystemDisplaySetTimeState=DisplayTimeSetRun;//菜单运行一次后，跳入到菜单运行界面，否则跳入到空闲界面
//						else SystemDisplaySetTimeState=DisplayIdle;
//						MenuBackTimer=BackTimer;
//						
//						temp=data[3]%10*100+data[4]%10*10+data[5]%10;
//						
//						if(Temperature.TemperatureUnits==TemperatureC) Temperature.Probe2SetValue=temp*9*10/5+32;//转换成华氏度，扩大10倍
//						else Temperature.Probe2SetValue=temp;
//						if(Temperature.Probe2SetValue<Temperature.ProbeSetMinValue) Temperature.Probe2SetValue=Temperature.ProbeSetMinValue;
//						else if(Temperature.Probe2SetValue>Temperature.ProbeSetMaxValue) Temperature.Probe2SetValue=Temperature.ProbeSetMaxValue;
////						Temperature.Probe1SetTempDone=1;//确定设定
//						memcpy(snd_buf, data, num);
//					}
//				break;
//				case 0x05://probe1 set temp
//					if(Temperature.Proble3!=TempErr) //err不起作用
//					{
//						SystemDisplaySetProbeState=DisplaySet;
//						SystemDisplaySetTempState=DisplayIdle;//同时跳出设定grill界面
//						if(Recipe_Start_In) SystemDisplaySetTimeState=DisplayTimeSetRun;//菜单运行一次后，跳入到菜单运行界面，否则跳入到空闲界面
//						else SystemDisplaySetTimeState=DisplayIdle;
//						MenuBackTimer=BackTimer;
//						
//						temp=data[3]%10*100+data[4]%10*10+data[5]%10;
//						
//						if(Temperature.TemperatureUnits==TemperatureC) Temperature.Probe3SetValue=temp*9*10/5+32;//转换成华氏度，扩大10倍
//						else Temperature.Probe3SetValue=temp;
//						if(Temperature.Probe3SetValue<Temperature.ProbeSetMinValue) Temperature.Probe3SetValue=Temperature.ProbeSetMinValue;
//						else if(Temperature.Probe3SetValue>Temperature.ProbeSetMaxValue) Temperature.Probe3SetValue=Temperature.ProbeSetMaxValue;
////						Temperature.Probe1SetTempDone=1;//确定设定
//						memcpy(snd_buf, data, num);
//					}
//				break;
//			}		
//			break;
//		case 0x06:
//			switch(data[2])
//			{
//				case 0x01://grill set temp
//					if(SystemDisplaySetTimeState==DisplayIdle)//只有菜单不运行才允许
//					{
//						SystemDisplaySetTempState=DisplaySet;MenuBackTimer=BackTimer;
//						SystemDisplaySetProbeState=DisplayIdle;
//						Temperature.InTempSetValueEdit=Temperature.InTempSetValue;


//						snd_buf[0] = 0xfe;
//						snd_buf[1] = 0x06;
//						snd_buf[2] = 0x01;
//						snd_buf[3] = TemperatureAPP.InTempSetValue/100;
//						snd_buf[4] = TemperatureAPP.InTempSetValue%100/10;
//						snd_buf[5] = TemperatureAPP.InTempSetValue%10;
//						snd_buf[6] = 0xff;
//						snd_len = 7;
//					}
//				break;
//				case 0x02://probe1 set temp
//					if(Temperature.ProbleC!=TempErr) //err不起作用
//					{
//						SystemDisplaySetProbeState=DisplaySet;
//						SystemDisplaySetTempState=DisplayIdle;//同时跳出设定grill界面
//						if(Recipe_Start_In) SystemDisplaySetTimeState=DisplayTimeSetRun;//菜单运行一次后，跳入到菜单运行界面，否则跳入到空闲界面
//						else SystemDisplaySetTimeState=DisplayIdle;
//						MenuBackTimer=BackTimer;
//						snd_buf[0] = 0xfe;
//						snd_buf[1] = 0x06;
//						snd_buf[2] = 0x02;
//						snd_buf[3] = TemperatureAPP.ProbeCSetValue/100;
//						snd_buf[4] = TemperatureAPP.ProbeCSetValue%100/10;
//						snd_buf[5] = TemperatureAPP.ProbeCSetValue%10;
//						snd_buf[6] = 0xff;
//						snd_len = 7;
//					}
//				break;
//			}		
//			break;
//		case 0x07:
//			snd_buf[0] = 0xFE;
//			snd_buf[1] = 0x07;
//			snd_buf[9] = 0xFF;
//			snd_len = 10;	
//			switch(data[2])
//			{
//				case 0x01:
//					snd_buf[2] = 0x01;
//					snd_buf[3] = TemperatureAPP.ProbeCSetValue%1000/100;
//					snd_buf[4] = TemperatureAPP.ProbeCSetValue%100/10;
//					snd_buf[5] = TemperatureAPP.ProbeCSetValue%10/1;
//					if(Temperature.ProbleC==TempErr)
//					{
//						snd_buf[6] = TempNop%1000/100;;
//						snd_buf[7] = TempNop%100/10;
//						snd_buf[8] = TempNop%10/1;
//					}
//					else
//					{
//						snd_buf[6] = TemperatureAPP.ProbleC%1000/100;;
//						snd_buf[7] = TemperatureAPP.ProbleC%100/10;
//						snd_buf[8] = TemperatureAPP.ProbleC%10/1;
//					}
//					break;
//				case 0x02:
//					snd_buf[2] = 0x02;
//					snd_buf[3] = TemperatureAPP.Probe1SetValue%1000/100;
//					snd_buf[4] = TemperatureAPP.Probe1SetValue%100/10;
//					snd_buf[5] = TemperatureAPP.Probe1SetValue%10/1;
//					if(Temperature.Proble1==TempErr)
//					{
//						snd_buf[6] = TempNop%1000/100;;
//						snd_buf[7] = TempNop%100/10;
//						snd_buf[8] = TempNop%10/1;
//					}
//					else
//					{
//						snd_buf[6] = TemperatureAPP.Proble1%1000/100;;
//						snd_buf[7] = TemperatureAPP.Proble1%100/10;
//						snd_buf[8] = TemperatureAPP.Proble1%10/1;
//					}
//					break;
//				case 0x03:
//					snd_buf[2] = 0x03;
//					snd_buf[3] = TemperatureAPP.Probe2SetValue%1000/100;
//					snd_buf[4] = TemperatureAPP.Probe2SetValue%100/10;
//					snd_buf[5] = TemperatureAPP.Probe2SetValue%10/1;
//					if(Temperature.Proble2==TempErr)
//					{
//						snd_buf[6] = TempNop%1000/100;;
//						snd_buf[7] = TempNop%100/10;
//						snd_buf[8] = TempNop%10/1;
//					}
//					else
//					{
//						snd_buf[6] = TemperatureAPP.Proble2%1000/100;;
//						snd_buf[7] = TemperatureAPP.Proble2%100/10;
//						snd_buf[8] = TemperatureAPP.Proble2%10/1;
//					}
//					break;
//				case 0x04:
//					snd_buf[2] = 0x04;
//					snd_buf[3] = TemperatureAPP.Probe3SetValue%1000/100;
//					snd_buf[4] = TemperatureAPP.Probe3SetValue%100/10;
//					snd_buf[5] = TemperatureAPP.Probe3SetValue%10/1;
//					if(Temperature.Proble3==TempErr)
//					{
//						snd_buf[6] = TempNop%1000/100;;
//						snd_buf[7] = TempNop%100/10;
//						snd_buf[8] = TempNop%10/1;
//					}
//					else
//					{
//						snd_buf[6] = TemperatureAPP.Proble3%1000/100;;
//						snd_buf[7] = TemperatureAPP.Proble3%100/10;
//						snd_buf[8] = TemperatureAPP.Proble3%10/1;
//					}
//					break;
//					
//			}
//			break;	
//		case 0x08:
//			if((MODE==StartUp)||(MODE==Run))
//			{
//				if(data[2]) AppComPrime=1;//prime按键
//				else AppComPrime=0;
//			}
//			memcpy(snd_buf, data, num);
//			break;	
//		case 0x09:
//			switch(data[2])
//			{
//				case 0x01:
//					Temperature.TemperatureUnits=TemperatureF;
//					break;
//				case 0x02:
//					Temperature.TemperatureUnits=TemperatureC;
//					break;
//			}
//			APPFCUnitConversion();//先转换温度，再发送
//			SendStatusDataMessage(0x09);
//			snd_len = 0;
//			break;
//		case 0x0b:
//			SendStatusDataMessage(0x0b);
//			snd_len = 0;
//			break;
//		case 0x0c:
//			snd_buf[0]=0xfe;	 
//			snd_buf[1]=0x0c;	
//			
//			snd_buf[2]=TemperatureAPP.InTempSetMinValue%1000/100;//温度百位  GRILL set max
//			snd_buf[3]=TemperatureAPP.InTempSetMinValue%100/10;//温度十位
//			snd_buf[4]=TemperatureAPP.InTempSetMinValue%10/1;//温度个位				

//			snd_buf[5]=TemperatureAPP.InTempSetMaxValue%1000/100;//温度百位  GRILL set max
//			snd_buf[6]=TemperatureAPP.InTempSetMaxValue%100/10;//温度十位
//			snd_buf[7]=TemperatureAPP.InTempSetMaxValue%10/1;//温度个位		
//			
//			snd_buf[8]=TemperatureAPP.ProbeSetMinValue%1000/100;//温度百位  GRILL set max
//			snd_buf[9]=TemperatureAPP.ProbeSetMinValue%100/10;//温度十位
//			snd_buf[10]=TemperatureAPP.ProbeSetMinValue%10/1;//温度个位		
//		
//			snd_buf[11]=TemperatureAPP.ProbeSetMaxValue%1000/100;//温度百位  GRILL set max
//			snd_buf[12]=TemperatureAPP.ProbeSetMaxValue%100/10;//温度十位
//			snd_buf[13]=TemperatureAPP.ProbeSetMaxValue%10/1;//温度个位			
//			snd_buf[14]=0xff;	 
//			snd_len = 15;
//			break;
//		case 0x0d://all set temp
//			snd_buf[0] = 0xFE;
//			snd_buf[1] = 0x0d;
//			snd_buf[2] = TemperatureAPP.InTempSetValue/100;
//			snd_buf[3] = TemperatureAPP.InTempSetValue%100/10;
//			snd_buf[4] = TemperatureAPP.InTempSetValue%10;
//			snd_buf[5] = TemperatureAPP.ProbeCSetValue%1000/100;
//			snd_buf[6] = TemperatureAPP.ProbeCSetValue%100/10;
//			snd_buf[7] = TemperatureAPP.ProbeCSetValue%10/1;
//			snd_buf[8] = 0xff;
//			snd_len = 9;
//			break;
//		case 0x0e://all actual temp
//			snd_buf[0] = 0xFE;
//			snd_buf[1] = 0x0e;
//			snd_buf[2]=SystemRunTimeCounter/10/60%10000/1000;//计时百位
//			snd_buf[3]=SystemRunTimeCounter/10/60%1000/100;//计时百位
//			snd_buf[4]=SystemRunTimeCounter/10/60%100/10;//计时十位
//			snd_buf[5]=SystemRunTimeCounter/10/60%10/1;//计时个位
//		
//			snd_buf[6]=(TemperatureAPP.InTtempCalDis)%1000/100;//温度百位  RTD act
//			snd_buf[7]=(TemperatureAPP.InTtempCalDis)%100/10;//温度十位
//			snd_buf[8]=(TemperatureAPP.InTtempCalDis)%10/1;//温度个位
//				
//			if(Temperature.ProbleC==TempErr)
//			{
//				snd_buf[9] = TempNop%1000/100;;
//				snd_buf[10] = TempNop%100/10;
//				snd_buf[11] = TempNop%10/1;
//			}
//			else
//			{
//				snd_buf[9]=(TemperatureAPP.ProbleC)%1000/100;//温度百位  probec act
//				snd_buf[10]=(TemperatureAPP.ProbleC)%100/10;//温度十位
//				snd_buf[11]=(TemperatureAPP.ProbleC)%10/1;//温度个位
//			}
//			
//			if(Temperature.Proble1==TempErr)
//			{
//				snd_buf[12] = TempNop%1000/100;;
//				snd_buf[13] = TempNop%100/10;
//				snd_buf[14] = TempNop%10/1;
//			}
//			else
//			{
//				snd_buf[12]=(TemperatureAPP.Proble1)%1000/100;//温度百位  probe1 act
//				snd_buf[13]=(TemperatureAPP.Proble1)%100/10;//温度十位
//				snd_buf[14]=(TemperatureAPP.Proble1)%10/1;//温度个位
//			}
//			
//			if(Temperature.Proble2==TempErr)
//			{
//				snd_buf[15] = TempNop%1000/100;;
//				snd_buf[16] = TempNop%100/10;
//				snd_buf[17] = TempNop%10/1;
//			}
//			else
//			{
//				snd_buf[15]=(TemperatureAPP.Proble2)%1000/100;//温度百位  probe2 act
//				snd_buf[16]=(TemperatureAPP.Proble2)%100/10;//温度十位
//				snd_buf[17]=(TemperatureAPP.Proble2)%10/1;//温度个位
//			}
//			
//			if(Temperature.Proble3==TempErr)
//			{
//				snd_buf[18] = TempNop%1000/100;;
//				snd_buf[19] = TempNop%100/10;
//				snd_buf[20] = TempNop%10/1;
//			}
//			else
//			{
//				snd_buf[18]=(TemperatureAPP.Proble3)%1000/100;//温度百位 probe3 act
//				snd_buf[19]=(TemperatureAPP.Proble3)%100/10;//温度十位
//				snd_buf[20]=(TemperatureAPP.Proble3)%10/1;//温度个位
//			}
//			
//			snd_buf[21]=(TemperatureAPP.InTtempCalDis)%1000/100;//温度百位 smoker act temp
//			snd_buf[22]=(TemperatureAPP.InTtempCalDis)%100/10;//温度十位
//			snd_buf[23]=(TemperatureAPP.InTtempCalDis)%10/1;//温度个位
//		
//			snd_buf[24] = 0xff;
//			snd_len = 25;
//			break;
//		case 0x0f://Ask for System run time(min)
//			snd_buf[0] = 0xFE;
//			snd_buf[1] = 0x0f;
//			snd_buf[2]=SystemRunTimeCounter/60%10000/1000;//计时百位
//			snd_buf[3]=SystemRunTimeCounter/60%1000/100;//计时百位
//			snd_buf[4]=SystemRunTimeCounter/60%100/10;//计时十位
//			snd_buf[5]=SystemRunTimeCounter/60%10/1;//计时个位
//			snd_buf[6] = 0xff;
//			snd_len = 7;
//			break;
//    case 0x11:
//			CodeDisplayFlash=1;
//			CodeHigh=data[2]*100+data[3]*10+data[4];
//		  CodeLow=data[5]*100+data[6]*10+data[7];
//		  memcpy(snd_buf, data, num);
//		 break;		
//    case 0x12:
//			if(data[2]==0x01) CodeDisplayFlash=0;
//		  memcpy(snd_buf, data, num);
//		 break;	
//		case 0x23:
//			switch(data[2])
//			{
//				case 0://Not connected via WIFI
//					wifi_display_num=0;
//					wifi_display_type=0;
//					break;
//				case 1://Conntected to AWS
//					wifi_display_num=data[3]; // Signal strength number
//					wifi_display_type=1;
//					break;
//				case 3://Connected to Internet, not AWS (red WIFI icon)
//					wifi_display_num=0;
//					wifi_display_type=3;	
//					break;
//			}
//			snd_len = 0;// No Need to ACK
//			break;
//		case 0x24://实测显示wifi标志
//			switch(data[2])
//			{
//				case 0://No BLE connection
////					blue_display=0;
//					wifi_display_num=0;
//					BLE_display_type=0;
//					break;
//				case 1://BLE connection & paired
////					blue_display=1;//蓝牙不显示
//					wifi_display_num=4; // Signal strength number
//					BLE_display_type=1;
//					break;
//			}
//			snd_len = 0;// No Need to ACK
//			break;

//		case 0x31:
//			if(data[2]==0x02&&data[3]==0xff)
//			{
//				if(Recipe_Start_In==1)//菜单开始运行
//				{
//					MODE=Shutdown;ShutdownTimeFill=GrillModel.ShutdownTime;
//					Recipe_Start_In=0;//进入了一次菜单
//					Recipe_Start=0;
//					memset(Recipe_List,0,sizeof(Recipe_List));
//					Recipe_List[1]=0x01;
//					Recipe_List[8]=0x02;
//					Recipe_List[15]=0x03;
//					Recipe_List[22]=0x04;
//					Recipe_List[29]=0x05;
//					Recipe_List[36]=0x06;
//					Recipe_List[43]=0x07;
//					Recipe_List[50]=0x08;
//					Recipe_List[57]=0x09;
//				}
//				memcpy(snd_buf, data, num);
//			}
//			else
//			{
//			 for(i=0;i<64;i++)
//				{
//					Recipe_List[i]=data[i+2];//元素2是总共步骤，后面每步7个字节：步骤1+温度3+时间3
//				}
//				
//			if(Temperature.TemperatureUnits==TemperatureC)//如果是摄氏度，将摄氏度取出转换成华氏度
//			{
//				for(i=1;i<=Recipe_List[0];i++)
//				{
//					temp=Recipe_List[2+7*(i-1)]*100+Recipe_List[3+7*(i-1)]*10+Recipe_List[4+7*(i-1)];//取出摄氏度
//					
//						temp=9*temp/5+32;//转换成华氏度
//						if(temp%5<=2) temp=temp-temp%5;//012显示0
//						else temp=temp+(5-temp%5);//34显示5

//					
////					if(temp==82) temp=180;//设定温度华氏度和摄氏度之间的转换有小数，只能这样对应
////					else if(temp==93) temp=200;
////					else if(temp==107) temp=225;
////					else if(temp==121) temp=250;
////					else if(temp==148) temp=300;
////					else if(temp==176) temp=350;
////					else if(temp==204) temp=400;
////					else if(temp==232) temp=450;
////					else if(temp==246) temp=475;
////					else if(temp==260) temp=500;
//				
//					Recipe_List[2+7*(i-1)]=temp/100;//存入华氏度
//					Recipe_List[3+7*(i-1)]=temp%100/10;
//					Recipe_List[4+7*(i-1)]=temp%100%10;
//				}
//			}
//				if((MODE==StartUp)||(MODE==Run)) Recipe_Run_Status_Read();//在运行状态才进入菜单
//				snd_buf[0] = 0xFE;
//				snd_buf[1] = 0x31;
//				snd_buf[2] = 0x01;
//				snd_buf[3] = 0xff;
//				snd_len = 4;
//			}	
//			break;
//		case 0x5f://Reads the Current STM Firmware
//			snd_buf[0] = 0xFE;
//			snd_buf[1] = 0x5f;
//			snd_buf[2] = GrillModel.STM32Firmware%1000/100;
//			snd_buf[3] = GrillModel.STM32Firmware%100/10;
//			snd_buf[4] = GrillModel.STM32Firmware%10/1;
//			snd_buf[5] = wifi_Firmware_0;
//			snd_buf[6] = wifi_Firmware_1;
//			snd_buf[7] = wifi_Firmware_2;
//			snd_buf[8] = 0xff;
//			snd_len = 9;
//			break;		

//		default:
//			snd_len = 0;
//			break;
//	}

//	if (snd_len != 0) TX1_Send_U8(snd_len, snd_buf);
//}







