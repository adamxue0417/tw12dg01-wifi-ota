/***************************用于定义各种接口******************************/
#ifndef		__LCD_TM1640_H__
#define		__LCD_TM1640_H__	
#include "config.h"

#define DelayNop(nms)    delay_1us(nms)

#define CLK_H  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,GPIO_PIN_SET)
#define CLK_L  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,GPIO_PIN_RESET)
#define DIN_H  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_SET)
#define DIN_L  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_RESET)



// ??? system_data ????????
typedef struct {
    u8 probe1_reached;
    u8 probe2_reached;
    u8 probe3_reached;
    u8 beep_done;        // ?????? beep ?(??)
} ProbeState;







typedef union 
{
	u8 DisplayMapTable[17];
	struct
	{
    u8 P1Hundred         :7;
	  u8 P1Icon            :1;
		
	  u8 P1Ten             :7;
	  u8 Set1              :1;
		
	  u8 P1Digital         :7;
	 	u8 Act1              :1;
		 
		u8 P2Hundred         :7;
	  u8 P2Icon            :1;//4
		
	  u8 P2Ten             :7;
	  u8 Set2              :1;
		
	  u8 P2Digital         :7;
	 	u8 Act2              :1;
		
		u8 P3Hundred         :7;
	  u8 P3Icon            :1;//7
		
	  u8 P3Ten             :7;
	  u8 Set3              :1;
		
	  u8 P3Digital         :7;
	 	u8 Act3              :1;
		
		u8 ActualThousand    :7; 
	  u8 Up      :1;
		
	  u8 ActualHundred      :7; 
	  u8 Down       :1;
 		
	  u8 ActualTen          :7; 
	  u8 FinishIcon         :1;//12 
		
		u8 ActualThousandX    :4; 
	  u8 ActualHundredX     :4;
 		
	  u8 ActualTenX          :4; 
	  u8 WIFIIcon            :1;
		u8 BluetoothIcon       :1;
		u8 FIcon               :1;
		u8 CIcon               :1;
		
		u8 Logo          :3;
		u8 none1              :5;
		
		u8 ONOFFIcon           :4;//16
		
//	  u8 TimeHour       :7; 
//	  u8 TimeDot        :1; 
//	  u8 TimeMinuteHigh :7; 
//	  u8 TimeIcon1      :1; 
//	  u8 TimeMinuteLow  :7; 
//	  u8 TimeIcon2      :1; 		
//	  u8 ActualThousand    :7; 
//	  u8 PushToIgniteIcon1 :1; 			
//	  u8 ActualHundred        :7; 
//	  u8 PushToIgniteIcon2 :1; 		
//	  u8 ActualTen         :7; 
//	  u8 FinishIcon     :1; 		
//    u8 ActualLow          :7;		
//    u8 PreheatIcon    :1;	
//		
//    u8 NeapplitanDot  :1;
//    u8 NeapplitanIcon :2;	
//    u8 NewYorkDot     :1;		
//    u8 NewYorkIcon    :2;				
//    u8 FrozenDot      :1;	
//    u8 UnitsIcon1     :1;		
//		
//    u8 FrozenIcon     :2;	
//    u8 ManualDot      :1;		
//    u8 ManualIcon     :2;				
//    u8 Up             :2;				
//    u8 Down1           :1;
//		
//    u8 Down2          :1;			
//    u8 StartIcon      :2;			
//    u8 SetIcon        :2;	
//    u8 SelectIcon     :2;	
//    u8 UnitsIcon2     :1;	
//		
//	  u8 MotorSpeedLevel:7; 
//	  u8 Reserved       :1; 		

//    u8 Logo           :1;		
//    u8 PowerIcon      :2;				
//    u8 BatteryLevel   :5;			
//		

//		
//		u8 FanIcon        :1;////U5_Addr1
//		u8 MotIcon        :2;////U5_Addr1	
//		u8 HotIcon        :2;////U5_Addr1	
//		u8 PelletIcon     :2;////U5_Addr1	
//		u8 StepIcon       :1;////U5_Addr1		


//	  u8 BatteryIcon      :1;//U5_Addr2		
//		

//	
//		

//		u8 UnitF_Bit1     :1;//U5_Addr4
//		
//	  u8 StepTen  		  :7;//U5_Addr5
//		u8 UnitC_Bit1     :1;//U5_Addr5		
//		
//	  u8 StepLow		    :7;//U5_Addr6
//		u8 MP1Icon        :1;//U5_Addr6		

//	  u8 BatteryHourHigh		:7;//U5_Addr7
//		u8 Reserved1      :1;//U5_Addr7		
//		
//	  u8 BatteryHourLow		:7;//U5_Addr8
//		u8 UnitF_Bit2     :1;//U5_Addr8		
//		
//	  u8 BatteryMinuteHigh	:7;//U5_Addr9
//		u8 UnitC_Bit2     :1;//U5_Addr9	

//	  u8 BatteryMinuteLow	:7;//U5_Addr10
//		u8 CIcon          :1; //U5_Addr10	

//	  u8 MPCHundred      :7;//U5_Addr11
//		u8 ITIcon         :1; //U5_Addr11			
//		
//	  u8 MPCTen          :7;//U5_Addr12
//		u8 MPIcon         :1;//U5_Addr12				
//	
//	  u8 MPCLow          :7;//U6_Addr1
//		u8 ActualUnitFBit :1;//U6_Addr1		

//	  u8 MP1Hundred      :7;//U6_Addr2
//		u8 ActualUnitCBit :1;//U6_Addr2		
//		
//	  u8 MP1Ten          :7;//U5_Addr3
//		u8 TempSetIcon    :1;//U5_Addr3			
//		
//	  u8 MP1Low          :7;//U6_Addr4
//		u8 TempActIcon    :1;//U6_Addr4			
//		
//	  u8 MP2Hundred      :7;//U6_Addr5
//		u8 Reserved2      :1;//U6_Addr5		
//		
//	  u8 MP2Ten          :7;//U5_Addr6
//		u8 MP2Icon        :1; //U5_Addr6			
//		
//	  u8 MP2Low          :7;//U6_Addr7
//		u8 UnitF_Bit3     :1;//U6_Addr7		  
//		
//	  u8 MP3Hundred      :7;//U6_Addr8
//		u8 UnitC_Bit3     :1;//U6_Addr8		
//		
//	  u8 MP3Ten          :7;//U5_Addr9
//		u8 MP3Icon        :1;//U5_Addr9			
//		
//	  u8 MP3Low          :7;//U6_Addr10
//		u8 Reserved3      :1;//U6_Addr10	


//	  u8 UnitF_Bit4     :1;//U6_Addr11
//		u8 UnitC_Bit4     :1;//U6_Addr11	
//		u8 PowerButtonLed :2;//U6_Addr11	
//		u8 PrimeButtonLed :2;//U6_Addr11	
//		u8 UniteButtonLed :2;//U6_Addr11			
//		
//		u8 RecipeButtonLed :2;//U6_Addr12
//		u8 ShuttingDown    :3;//U6_Addr12		
//		u8 Reserved4       :2;//U6_Addr12
//		
//	  u8 PWMBackLight       :8;
	}DisplayMap;
}_Tm1640B;
extern _Tm1640B Tm1640B;
void Ta6932WrData(u8 Dat);
void Ta6932WrCmd(u8 Com,u8 Cs);
void Ta6932WrAllData(u8 Addr,u8 Cnt,u8 *p,u8 Cs,u8 Light);
void DisplayMapRefresh(void);
void DisplayInit(void);
void AdjustProbeTempMapDate(u16 Prob1,u16 Prob2,u16 Prob3,u16 Prob4);
void AdjustActualTempData(u16 ActualTemp,u8 TempMode,u8 SetMode,const char* String,u8 clear);
void AdjustP1TempData(u16 ActualTemp,u8 TempMode,u8 SetMode,const char* String,u8 clear);
void AdjustP2TempData(u16 ActualTemp,u8 TempMode,u8 SetMode,const char* String,u8 clear);
void AdjustP3TempData(u16 ActualTemp,u8 TempMode,u8 SetMode,const char* String,u8 clear);
void AdjustBleData(u8 BleState);
void AdjustLedBackLightPWMControlData(u8 Level);
//void ProbeReachDisplay(Temp_GetTypeDef temp);
//void DisplayProbeWithSETACT(u8 probe_index, Temp_GetTypeDef temp, u8 show_set, u8 blink);
//void ProbeReachDisplay(Temp_GetTypeDef temp);
void Cleardisplay(void);
#endif

