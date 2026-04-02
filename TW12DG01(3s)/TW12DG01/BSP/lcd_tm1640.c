/******************************************************************************
 * File: lcd_tm1640.c
 * Description: TM1640 LCD Display Driver Module
 *
 * This file implements the driver for TM1640 LED display controller chip.
 * The TM1640 uses a serial interface (CLK, DIN, STB) to control LED segments.
 *
 * Features:
 * - Serial communication protocol (similar to SPI)
 * - 7-segment display digit mapping (0-9, A-Z, symbols)
 * - Temperature display with Fahrenheit/Celsius units
 * - Multiple probe temperature display (P1, P2, P3)
 * - Brightness control (8 levels)
 * - Icon and status indicators
 *
 * Author: [Original Author]
 * Date: [Creation Date]
 * Version: [Version]
 ******************************************************************************/

#include "config.h"

/* Address mapping table for TM1640 display segments (16 bytes) */
u8 AddrTable[16];

/* 7-segment digit encoding table for numbers 0-9 and blank
 * Index:  0     1     2     3     4     5     6     7     8     9    10(blank)
 * Segments encode which LED segments are lit for each digit */
u8 DigitalTubeDisplayTable[20]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x00};

/* Global TM1640 display control structure */
_Tm1640B Tm1640B;

/* Delay counter for timing control */
u16 num=1;

/******************************************************************************
 * Function: TM_1640_Start
 * Description: Generate START condition for TM1640 communication
 *
 * The START condition is:
 * 1. CLK goes HIGH
 * 2. DIN goes HIGH
 * 3. DIN goes LOW (while CLK is HIGH)
 * 4. CLK goes LOW
 *
 * Parameters: None
 * Returns: None
 ******************************************************************************/
void TM_1640_Start(void)
{
    CLK_H; DelayNop(num);  /* Set clock high */
    DIN_H; DelayNop(num);  /* Set data high */
    DIN_L; DelayNop(num);  /* Pull data low to signal start */
    CLK_L; DelayNop(num);  /* Set clock low */
}

/******************************************************************************
 * Function: TM_1640_Stop
 * Description: Generate STOP condition for TM1640 communication
 *
 * The STOP condition is:
 * 1. DIN goes LOW
 * 2. CLK goes HIGH
 * 3. DIN goes HIGH (while CLK is HIGH)
 * 4. CLK goes LOW
 *
 * Parameters: None
 * Returns: None
 ******************************************************************************/
void TM_1640_Stop(void)
{
    DIN_L; DelayNop(num);  /* Set data low */
    CLK_H; DelayNop(num);  /* Set clock high */
    DIN_H; DelayNop(num);  /* Pull data high to signal stop */
    CLK_L; DelayNop(num);  /* Set clock low */
}

/******************************************************************************
 * Function: TM_1640_Send_data
 * Description: Send one byte of data to TM1640 chip
 *
 * Sends 8 bits LSB first via serial protocol:
 * - Data is clocked out on DIN pin
 * - Clock signal controls timing on CLK pin
 *
 * Parameters:
 *   i - Byte to send
 * Returns: None
 ******************************************************************************/
void TM_1640_Send_data(u8 i)
{
    u8 ii;
    u8 data;
    data = i;
    DIN_L; DelayNop(num);  /* Initialize data line low */
    CLK_L;                 /* Initialize clock low */

    /* Send 8 bits, LSB first */
    for(ii=0; ii<8; ii++)
    {
        CLK_L; DelayNop(num);  /* Clock low */

        if(data & 0X01)        /* Check LSB */
        {
            DIN_H; DelayNop(num);  /* Send logic 1 */
        }
        else
        {
            DIN_L; DelayNop(num);  /* Send logic 0 */
        }

        CLK_H;                 /* Clock high to latch data */
        data = data >> 1;      /* Shift to next bit */
    }
    CLK_L; DelayNop(num);      /* Return clock to low */
    DIN_L;                     /* Return data to low */
}

/******************************************************************************
 * Function: TM_1640_Send
 * Description: Send complete display buffer to TM1640 chip
 *
 * This function performs three operations:
 * 1. Set write mode (auto-increment address)
 * 2. Write display data starting from address 0xC0
 * 3. Set display brightness/control
 *
 * Parameters: None
 * Returns: None
 *
 * Global Variables:
 *   BrightLevel - Brightness control byte (0x88-0x8F)
 *   Tm1640B.DisplayMapTable[] - 16-byte display buffer
 ******************************************************************************/
u8 BrightLevel=0x8F;  /* Default brightness level (maximum) */

void TM_1640_Send(void)
{
    unsigned char i=0;

    /* Command 1: Set data write mode */
    TM_1640_Start();
    TM_1640_Send_data(0X40);  /* Write to display register, auto-increment address */
    TM_1640_Stop();

    /* Command 2: Write display data starting at address 0xC0 */
    TM_1640_Start();
    TM_1640_Send_data(0XC0);  /* Start address 0x00 (command byte 0xC0) */

    /* Send all 16 bytes of display data */
    for(i=0; i<16; ++i)
    {
        TM_1640_Send_data(Tm1640B.DisplayMapTable[i]);
    }
    TM_1640_Stop();

    /* Command 3: Set brightness and display on/off */
    TM_1640_Start();
    TM_1640_Send_data(BrightLevel);  /* Display control: brightness level and ON/OFF */
    TM_1640_Stop();
}

/******************************************************************************
 * Function: DisplayInit
 * Description: Initialize LCD display with test pattern
 *
 * Initialization sequence:
 * 1. Set backlight brightness
 * 2. Turn on all segments (test pattern)
 * 3. Wait 1 second
 * 4. Clear all segments
 *
 * Parameters: None
 * Returns: None
 ******************************************************************************/
void DisplayInit(void)
{
    u8 i;

    /* Set backlight PWM to level 8 (maximum) */
    AdjustLedBackLightPWMControlData(8);

    /* Turn on all segments for display test */
    for(i=0; i<16; i++)
    {
        Tm1640B.DisplayMapTable[i]=0xFF;
    }
    DisplayMapRefresh();
    HAL_Delay(1000);  /* Display test pattern for 1 second */

    /* Clear all display segments */
    for(i=0; i<16; i++)
    {
        Tm1640B.DisplayMapTable[i]=0x00;
    }

    DisplayMapRefresh();
}

/******************************************************************************
 * Function: DisplayMapRefresh
 * Description: Refresh the display by sending current buffer to TM1640
 *
 * This function should be called after updating Tm1640B.DisplayMapTable
 * to make changes visible on the display.
 *
 * Parameters: None
 * Returns: None
 ******************************************************************************/
void DisplayMapRefresh(void)
{
    TM_1640_Send();
}

/******************************************************************************
 * Function: LogoDisplay
 * Description: Display logo and status icons
 *
 * Turns on various status indicators:
 * - Up/Down arrows
 * - Finish icon
 * - Logo segments
 * - ON/OFF icon
 * - WiFi icon
 * - Bluetooth icon
 *
 * Parameters: None
 * Returns: None
 ******************************************************************************/
void LogoDisplay(void)
{
    Tm1640B.DisplayMap.Up=1;
    Tm1640B.DisplayMap.Down=1;
    Tm1640B.DisplayMap.FinishIcon=1;
   // Tm1640B.DisplayMap.Logo=0x07;//changed
	  Tm1640B.DisplayMap.Logo=0;
    Tm1640B.DisplayMap.ONOFFIcon=0x0f;
    Tm1640B.DisplayMap.WIFIIcon=1;
    Tm1640B.DisplayMap.BluetoothIcon=1;
}

/******************************************************************************
 * Function: TimerDisplay
 * Description: Display timer value in hours and minutes
 *
 * Note: This function is currently not implemented (commented out).
 * It would display time in format H:MM with optional blinking.
 *
 * Parameters:
 *   minutes - Time value in minutes to display
 * Returns: None
 ******************************************************************************/
void TimerDisplay(uint16_t minutes)
{
    /* Timer display functionality is not currently active */
}

/******************************************************************************
 * Function: AdjustActualTempData
 * Description: Display actual temperature on main display area
 *
 * This function handles:
 * - Temperature value display with leading zero suppression
 * - Temperature unit display (F or C)
 * - String display mode for special messages (e.g., "SEt")
 * - Blinking mode for setting adjustments
 * - Temperature range: 0-999
 *
 * Parameters:
 *   ActualTemp - Temperature value to display (in current unit)
 *   TempMode   - Temperature unit: 0=Fahrenheit, 1=Celsius
 *   SetMode    - Display mode: 0=normal, 1=blinking (for settings)
 *   String     - String to display, if length > 3 then display ActualTemp instead
 *   clear      - Flag to reset flash timer
 *
 * Returns: None
 ******************************************************************************/
void AdjustActualTempData(u16 ActualTemp, u8 TempMode, u8 SetMode, const char* String, u8 clear)
{
    u8 DisplayTable[10];
    u8 Length=0;
    u8 i=0;
    static u8 flash_timer=0;

    Length=strlen(String);

    if(Length>3)  /* Numeric temperature display mode */
    {
        /* Limit temperature to 999 */
        if(ActualTemp>999) ActualTemp=999;

        if(SetMode==1)  /* Blinking mode for setting adjustment */
        {
            if(clear){flash_timer=0;}
            flash_timer++;

            if(flash_timer<5)  /* Display ON phase */
            {
                if(TempMode==UnitC) ActualTemp=(ActualTemp-32)*5/9;  /* Convert F to C if needed */

                /* Format temperature based on number of digits */
                if(((ActualTemp/1000)==0)&&((ActualTemp%1000/100)==0)&&((ActualTemp%1000%100/10)==0))
                {
                    /* Single digit (0-9) */
                    Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[10];  /* Blank */
                    Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[10];  /* Blank */
                    Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
                }
                else if(((ActualTemp/1000)==0)&&((ActualTemp%1000/100)==0))
                {
                    /* Two digits (10-99) */
                    Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[10];  /* Blank */
                    Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[ActualTemp%1000%100/10];
                    Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
                }
                else if((ActualTemp/1000)==0)
                {
                    /* Three digits (100-999) */
                    Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[ActualTemp / 100];
                    Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[(ActualTemp % 100) / 10];
                    Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%10];
                }
                else
                {
                    /* Over-range: display 999 */
                    Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[9];
                    Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[9];
                    Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[9];
                }
            }
            else if(flash_timer<10)  /* Display OFF phase (blinking) */
            {
                Tm1640B.DisplayMap.ActualThousand=DigitalTubeDisplayTable[10];  /* Blank */
                Tm1640B.DisplayMap.ActualHundred =DigitalTubeDisplayTable[10];  /* Blank */
                Tm1640B.DisplayMap.ActualTen     =DigitalTubeDisplayTable[10];  /* Blank */
                Tm1640B.DisplayMap.FIcon         =DigitalTubeDisplayTable[10];  /* Blank */
                Tm1640B.DisplayMap.CIcon         =DigitalTubeDisplayTable[10];  /* Blank */
            }
            else
            {
                flash_timer=0;  /* Reset flash timer */
            }
        }
        else  /* Normal display mode (no blinking) */
        {
            flash_timer=0;

            /* Format temperature based on number of digits */
            if(((ActualTemp/1000)==0)&&((ActualTemp%1000/100)==0)&&((ActualTemp%1000%100/10)==0))
            {
                /* Single digit */
                Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
            }
            else if(((ActualTemp/100)==0)&&((ActualTemp%100/10)==0))
            {
                /* Two digits */
                Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[ActualTemp%1000%100/10];
                Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
            }
            else if((ActualTemp/100)==0)
            {
                /* Three digits */
                Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[ActualTemp%1000/100];
                Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[ActualTemp%1000%100/10];
                Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
            }
            else
            {
                /* Over-range: display 999 */
                Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[9];
                Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[9];
                Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[9];
            }
        }
    }
    else if(Length==3)  /* String display mode (e.g., "SEt", "OFF") */
    {
        /* Convert each character to segment encoding */
        for(i=0; i<3; i++)
        {
            switch(*String)
            {
                case '0':DisplayTable[i]=0x3F;break;
                case '1':DisplayTable[i]=0x06;break;
                case '2':DisplayTable[i]=0x5B;break;
                case '3':DisplayTable[i]=0x4F;break;
                case '4':DisplayTable[i]=0x66;break;
                case '5':DisplayTable[i]=0x6D;break;
                case '6':DisplayTable[i]=0x7D;break;
                case '7':DisplayTable[i]=0x07;break;
                case '8':DisplayTable[i]=0x7F;break;
                case '9':DisplayTable[i]=0x6F;break;
                case 'A':DisplayTable[i]=0x77;break;
                case 'b':DisplayTable[i]=0x7C;break;
                case 'C':DisplayTable[i]=0x39;break;
                case 'c':DisplayTable[i]=0x58;break;
                case 'd':DisplayTable[i]=0x5E;break;
                case 'E':DisplayTable[i]=0x79;break;
                case 'F':DisplayTable[i]=0x71;break;
                case 'H':DisplayTable[i]=0x76;break;
                case 'h':DisplayTable[i]=0x74;break;
                case 'I':DisplayTable[i]=0x06;break;
                case 'J':DisplayTable[i]=0x0E;break;
                case 'L':DisplayTable[i]=0x38;break;
                case 'n':DisplayTable[i]=0x54;break;
                case 'N':DisplayTable[i]=0x37;break;
                case 'o':DisplayTable[i]=0x5C;break;
                case 'P':DisplayTable[i]=0x73;break;
                case 'r':DisplayTable[i]=0x50;break;
                case 'S':DisplayTable[i]=0x6D;break;
                case 't':DisplayTable[i]=0x78;break;
                case 'U':DisplayTable[i]=0x3E;break;
                case 'y':DisplayTable[i]=0x6E;break;
                case '-':DisplayTable[i]=0x40;break;
                case ' ':DisplayTable[i]=0x00;break;

                default:break;
            }
            String++;
        }

        /* Update display with converted characters */
        Tm1640B.DisplayMap.ActualThousand=DisplayTable[0];
        Tm1640B.DisplayMap.ActualHundred=DisplayTable[1];
        Tm1640B.DisplayMap.ActualTen=DisplayTable[2];
    }

    /* Set temperature unit indicator */
    if(TempMode==0)      /* Fahrenheit */
    {
        Tm1640B.DisplayMap.FIcon=1;
        Tm1640B.DisplayMap.CIcon=0;
    }
    else if(TempMode==1) /* Celsius */
    {
        Tm1640B.DisplayMap.FIcon=0;
        Tm1640B.DisplayMap.CIcon=1;
    }
    else
    {
        /* No unit indicator */
    }
}

/******************************************************************************
 * Function: AdjustP1TempData
 * Description: Display Probe 1 temperature value
 *
 * Similar to AdjustActualTempData but for Probe 1 display area.
 * Handles numeric and string display with optional blinking.
 *
 * Parameters:
 *   ActualTemp - Temperature value to display
 *   TempMode   - Temperature unit: 0=F, 1=C
 *   SetMode    - Display mode: 0=normal, 1=blinking
 *   String     - String to display (if length > 3, display numeric value)
 *   clear      - Flag to reset flash timer
 *
 * Returns: None
 ******************************************************************************/
void AdjustP1TempData(u16 ActualTemp, u8 TempMode, u8 SetMode, const char* String, u8 clear)
{
    u8 DisplayTable[10];
    u8 Length=0;
    u8 i=0;
    static u8 flash_timer=0;

    Length=strlen(String);

    if(Length>3)  /* Numeric display mode */
    {
        if(ActualTemp>999) ActualTemp=999;

        if(SetMode==1)  /* Blinking mode */
        {
            if(clear){flash_timer=0;}
            flash_timer++;

            if(flash_timer<5)  /* Display ON */
            {
                if(TempMode==UnitC) ActualTemp=(ActualTemp-32)*5/9;  /* Convert F to C */

                if(ActualTemp < 10) /* Single digit */
                {
                    Tm1640B.DisplayMap.P1Hundred = DigitalTubeDisplayTable[10];
                    Tm1640B.DisplayMap.P1Ten = DigitalTubeDisplayTable[10];
                    Tm1640B.DisplayMap.P1Digital = DigitalTubeDisplayTable[ActualTemp];
                }
                else if(ActualTemp < 100) /* Two digits */
                {
                    Tm1640B.DisplayMap.P1Hundred = DigitalTubeDisplayTable[10];
                    Tm1640B.DisplayMap.P1Ten = DigitalTubeDisplayTable[(ActualTemp / 10) % 10];
                    Tm1640B.DisplayMap.P1Digital = DigitalTubeDisplayTable[ActualTemp % 10];
                }
                else /* Three digits (100-999) */
                {
                    Tm1640B.DisplayMap.P1Hundred = DigitalTubeDisplayTable[ActualTemp / 100];
                    Tm1640B.DisplayMap.P1Ten = DigitalTubeDisplayTable[(ActualTemp % 100) / 10];
                    Tm1640B.DisplayMap.P1Digital = DigitalTubeDisplayTable[ActualTemp % 10];
                }
            }
            else if(flash_timer < 10)  /* Display OFF (blinking) */
            {
                Tm1640B.DisplayMap.P1Hundred = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P1Ten = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P1Digital = DigitalTubeDisplayTable[10];
            }
            else
            {
                flash_timer = 0;
            }
        }
        else  /* Normal display mode */
        {
            flash_timer = 0;
            if(TempMode==UnitC) ActualTemp=(ActualTemp-32)*5/9;

            if(ActualTemp < 10)
            {
                Tm1640B.DisplayMap.P1Hundred = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P1Ten = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P1Digital = DigitalTubeDisplayTable[ActualTemp];
            }
            else if(ActualTemp < 100)
            {
                Tm1640B.DisplayMap.P1Hundred = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P1Ten = DigitalTubeDisplayTable[(ActualTemp / 10) % 10];
                Tm1640B.DisplayMap.P1Digital = DigitalTubeDisplayTable[ActualTemp % 10];
            }
            else
            {
                Tm1640B.DisplayMap.P1Hundred = DigitalTubeDisplayTable[ActualTemp / 100];
                Tm1640B.DisplayMap.P1Ten = DigitalTubeDisplayTable[(ActualTemp % 100) / 10];
                Tm1640B.DisplayMap.P1Digital = DigitalTubeDisplayTable[ActualTemp % 10];
            }
        }
    }
    else if(Length==3)  /* String display mode */
    {
        /* Character to segment encoding conversion */
        for(i=0; i<3; i++)
        {
            switch(*String)
            {
                case '0':DisplayTable[i]=0x3F;break;
                case '1':DisplayTable[i]=0x06;break;
                case '2':DisplayTable[i]=0x5B;break;
                case '3':DisplayTable[i]=0x4F;break;
                case '4':DisplayTable[i]=0x66;break;
                case '5':DisplayTable[i]=0x6D;break;
                case '6':DisplayTable[i]=0x7D;break;
                case '7':DisplayTable[i]=0x07;break;
                case '8':DisplayTable[i]=0x7F;break;
                case '9':DisplayTable[i]=0x6F;break;
                case 'A':DisplayTable[i]=0x77;break;
                case 'b':DisplayTable[i]=0x7C;break;
                case 'C':DisplayTable[i]=0x39;break;
                case 'c':DisplayTable[i]=0x58;break;
                case 'd':DisplayTable[i]=0x5E;break;
                case 'E':DisplayTable[i]=0x79;break;
                case 'F':DisplayTable[i]=0x71;break;
                case 'H':DisplayTable[i]=0x76;break;
                case 'h':DisplayTable[i]=0x74;break;
                case 'I':DisplayTable[i]=0x06;break;
                case 'J':DisplayTable[i]=0x0E;break;
                case 'L':DisplayTable[i]=0x38;break;
                case 'n':DisplayTable[i]=0x54;break;
                case 'N':DisplayTable[i]=0x37;break;
                case 'o':DisplayTable[i]=0x5C;break;
                case 'P':DisplayTable[i]=0x73;break;
                case 'r':DisplayTable[i]=0x50;break;
                case 'S':DisplayTable[i]=0x6D;break;
                case 't':DisplayTable[i]=0x78;break;
                case 'U':DisplayTable[i]=0x3E;break;
                case 'y':DisplayTable[i]=0x6E;break;
                case '-':DisplayTable[i]=0x40;break;
                case ' ':DisplayTable[i]=0x00;break;

                default:break;
            }
            String++;
        }

        Tm1640B.DisplayMap.P1Hundred=DisplayTable[0];
        Tm1640B.DisplayMap.P1Ten=DisplayTable[1];
        Tm1640B.DisplayMap.P1Digital=DisplayTable[2];
    }
}

/******************************************************************************
 * Function: AdjustP2TempData
 * Description: Display Probe 2 temperature value
 *
 * Similar to AdjustP1TempData but for Probe 2 display area.
 *
 * Parameters:
 *   ActualTemp - Temperature value to display
 *   TempMode   - Temperature unit: 0=F, 1=C
 *   SetMode    - Display mode: 0=normal, 1=blinking
 *   String     - String to display (if length > 3, display numeric value)
 *   clear      - Flag to reset flash timer
 *
 * Returns: None
 ******************************************************************************/
void AdjustP2TempData(u16 ActualTemp, u8 TempMode, u8 SetMode, const char* String, u8 clear)
{
    u8 DisplayTable[10];
    u8 Length=0;
    u8 i=0;
    static u8 flash_timer=0;

    Length=strlen(String);

    if(Length>3)
    {
        if(ActualTemp>999) ActualTemp=999;

        if(SetMode==1)
        {
            if(clear){flash_timer=0;}
            flash_timer++;

            if(flash_timer<5)
            {
                if(TempMode==UnitC) ActualTemp=(ActualTemp-32)*5/9;

                if(ActualTemp < 10)
                {
                    Tm1640B.DisplayMap.P2Hundred = DigitalTubeDisplayTable[10];
                    Tm1640B.DisplayMap.P2Ten = DigitalTubeDisplayTable[10];
                    Tm1640B.DisplayMap.P2Digital = DigitalTubeDisplayTable[ActualTemp];
                }
                else if(ActualTemp < 100)
                {
                    Tm1640B.DisplayMap.P2Hundred = DigitalTubeDisplayTable[10];
                    Tm1640B.DisplayMap.P2Ten = DigitalTubeDisplayTable[(ActualTemp / 10) % 10];
                    Tm1640B.DisplayMap.P2Digital = DigitalTubeDisplayTable[ActualTemp % 10];
                }
                else
                {
                    Tm1640B.DisplayMap.P2Hundred = DigitalTubeDisplayTable[ActualTemp / 100];
                    Tm1640B.DisplayMap.P2Ten = DigitalTubeDisplayTable[(ActualTemp % 100) / 10];
                    Tm1640B.DisplayMap.P2Digital = DigitalTubeDisplayTable[ActualTemp % 10];
                }
            }
            else if(flash_timer < 10)
            {
                Tm1640B.DisplayMap.P2Hundred = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P2Ten = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P2Digital = DigitalTubeDisplayTable[10];
            }
            else
            {
                flash_timer = 0;
            }
        }
        else
        {
            flash_timer = 0;
            if(TempMode==UnitC) ActualTemp=(ActualTemp-32)*5/9;

            if(ActualTemp < 10)
            {
                Tm1640B.DisplayMap.P2Hundred = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P2Ten = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P2Digital = DigitalTubeDisplayTable[ActualTemp];
            }
            else if(ActualTemp < 100)
            {
                Tm1640B.DisplayMap.P2Hundred = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P2Ten = DigitalTubeDisplayTable[(ActualTemp / 10) % 10];
                Tm1640B.DisplayMap.P2Digital = DigitalTubeDisplayTable[ActualTemp % 10];
            }
            else
            {
                Tm1640B.DisplayMap.P2Hundred = DigitalTubeDisplayTable[ActualTemp / 100];
                Tm1640B.DisplayMap.P2Ten = DigitalTubeDisplayTable[(ActualTemp % 100) / 10];
                Tm1640B.DisplayMap.P2Digital = DigitalTubeDisplayTable[ActualTemp % 10];
            }
        }
    }
    else if(Length==3)
    {
        for(i=0; i<3; i++)
        {
            switch(*String)
            {
                case '0':DisplayTable[i]=0x3F;break;
                case '1':DisplayTable[i]=0x06;break;
                case '2':DisplayTable[i]=0x5B;break;
                case '3':DisplayTable[i]=0x4F;break;
                case '4':DisplayTable[i]=0x66;break;
                case '5':DisplayTable[i]=0x6D;break;
                case '6':DisplayTable[i]=0x7D;break;
                case '7':DisplayTable[i]=0x07;break;
                case '8':DisplayTable[i]=0x7F;break;
                case '9':DisplayTable[i]=0x6F;break;
                case 'A':DisplayTable[i]=0x77;break;
                case 'b':DisplayTable[i]=0x7C;break;
                case 'C':DisplayTable[i]=0x39;break;
                case 'c':DisplayTable[i]=0x58;break;
                case 'd':DisplayTable[i]=0x5E;break;
                case 'E':DisplayTable[i]=0x79;break;
                case 'F':DisplayTable[i]=0x71;break;
                case 'H':DisplayTable[i]=0x76;break;
                case 'h':DisplayTable[i]=0x74;break;
                case 'I':DisplayTable[i]=0x06;break;
                case 'J':DisplayTable[i]=0x0E;break;
                case 'L':DisplayTable[i]=0x38;break;
                case 'n':DisplayTable[i]=0x54;break;
                case 'N':DisplayTable[i]=0x37;break;
                case 'o':DisplayTable[i]=0x5C;break;
                case 'P':DisplayTable[i]=0x73;break;
                case 'r':DisplayTable[i]=0x50;break;
                case 'S':DisplayTable[i]=0x6D;break;
                case 't':DisplayTable[i]=0x78;break;
                case 'U':DisplayTable[i]=0x3E;break;
                case 'y':DisplayTable[i]=0x6E;break;
                case '-':DisplayTable[i]=0x40;break;
                case ' ':DisplayTable[i]=0x00;break;

                default:break;
            }
            String++;
        }

        Tm1640B.DisplayMap.P2Hundred=DisplayTable[0];
        Tm1640B.DisplayMap.P2Ten=DisplayTable[1];
        Tm1640B.DisplayMap.P2Digital=DisplayTable[2];
    }
}

/******************************************************************************
 * Function: AdjustP3TempData
 * Description: Display Probe 3 temperature value
 *
 * Similar to AdjustP1TempData but for Probe 3 display area.
 *
 * Parameters:
 *   ActualTemp - Temperature value to display
 *   TempMode   - Temperature unit: 0=F, 1=C
 *   SetMode    - Display mode: 0=normal, 1=blinking
 *   String     - String to display (if length > 3, display numeric value)
 *   clear      - Flag to reset flash timer
 *
 * Returns: None
 ******************************************************************************/
void AdjustP3TempData(u16 ActualTemp, u8 TempMode, u8 SetMode, const char* String, u8 clear)
{
    u8 DisplayTable[10];
    u8 Length=0;
    u8 i=0;
    static u8 flash_timer=0;

    Length=strlen(String);

    if(Length>3)
    {
        if(ActualTemp>999) ActualTemp=999;

        if(SetMode==1)
        {
            if(clear){flash_timer=0;}
            flash_timer++;

            if(flash_timer<5)
            {
                if(TempMode==UnitC) ActualTemp=(ActualTemp-32)*5/9;

                if(ActualTemp < 10)
                {
                    Tm1640B.DisplayMap.P3Hundred = DigitalTubeDisplayTable[10];
                    Tm1640B.DisplayMap.P3Ten = DigitalTubeDisplayTable[10];
                    Tm1640B.DisplayMap.P3Digital = DigitalTubeDisplayTable[ActualTemp];
                }
                else if(ActualTemp < 100)
                {
                    Tm1640B.DisplayMap.P3Hundred = DigitalTubeDisplayTable[10];
                    Tm1640B.DisplayMap.P3Ten = DigitalTubeDisplayTable[(ActualTemp / 10) % 10];
                    Tm1640B.DisplayMap.P3Digital = DigitalTubeDisplayTable[ActualTemp % 10];
                }
                else
                {
                    Tm1640B.DisplayMap.P3Hundred = DigitalTubeDisplayTable[ActualTemp / 100];
                    Tm1640B.DisplayMap.P3Ten = DigitalTubeDisplayTable[(ActualTemp % 100) / 10];
                    Tm1640B.DisplayMap.P3Digital = DigitalTubeDisplayTable[ActualTemp % 10];
                }
            }
            else if(flash_timer < 10)
            {
                Tm1640B.DisplayMap.P3Hundred = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P3Ten = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P3Digital = DigitalTubeDisplayTable[10];
            }
            else
            {
                flash_timer = 0;
            }
        }
        else
        {
            flash_timer = 0;
            if(TempMode==UnitC) ActualTemp=(ActualTemp-32)*5/9;

            if(ActualTemp < 10)
            {
                Tm1640B.DisplayMap.P3Hundred = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P3Ten = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P3Digital = DigitalTubeDisplayTable[ActualTemp];
            }
            else if(ActualTemp < 100)
            {
                Tm1640B.DisplayMap.P3Hundred = DigitalTubeDisplayTable[10];
                Tm1640B.DisplayMap.P3Ten = DigitalTubeDisplayTable[(ActualTemp / 10) % 10];
                Tm1640B.DisplayMap.P3Digital = DigitalTubeDisplayTable[ActualTemp % 10];
            }
            else
            {
                Tm1640B.DisplayMap.P3Hundred = DigitalTubeDisplayTable[ActualTemp / 100];
                Tm1640B.DisplayMap.P3Ten = DigitalTubeDisplayTable[(ActualTemp % 100) / 10];
                Tm1640B.DisplayMap.P3Digital = DigitalTubeDisplayTable[ActualTemp % 10];
            }
        }
    }
    else if(Length==3)
    {
        for(i=0; i<3; i++)
        {
            switch(*String)
            {
                case '0':DisplayTable[i]=0x3F;break;
                case '1':DisplayTable[i]=0x06;break;
                case '2':DisplayTable[i]=0x5B;break;
                case '3':DisplayTable[i]=0x4F;break;
                case '4':DisplayTable[i]=0x66;break;
                case '5':DisplayTable[i]=0x6D;break;
                case '6':DisplayTable[i]=0x7D;break;
                case '7':DisplayTable[i]=0x07;break;
                case '8':DisplayTable[i]=0x7F;break;
                case '9':DisplayTable[i]=0x6F;break;
                case 'A':DisplayTable[i]=0x77;break;
                case 'b':DisplayTable[i]=0x7C;break;
                case 'C':DisplayTable[i]=0x39;break;
                case 'c':DisplayTable[i]=0x58;break;
                case 'd':DisplayTable[i]=0x5E;break;
                case 'E':DisplayTable[i]=0x79;break;
                case 'F':DisplayTable[i]=0x71;break;
                case 'H':DisplayTable[i]=0x76;break;
                case 'h':DisplayTable[i]=0x74;break;
                case 'I':DisplayTable[i]=0x06;break;
                case 'J':DisplayTable[i]=0x0E;break;
                case 'L':DisplayTable[i]=0x38;break;
                case 'n':DisplayTable[i]=0x54;break;
                case 'N':DisplayTable[i]=0x37;break;
                case 'o':DisplayTable[i]=0x5C;break;
                case 'P':DisplayTable[i]=0x73;break;
                case 'r':DisplayTable[i]=0x50;break;
                case 'S':DisplayTable[i]=0x6D;break;
                case 't':DisplayTable[i]=0x78;break;
                case 'U':DisplayTable[i]=0x3E;break;
                case 'y':DisplayTable[i]=0x6E;break;
                case '-':DisplayTable[i]=0x40;break;
                case ' ':DisplayTable[i]=0x00;break;

                default:break;
            }
            String++;
        }

        Tm1640B.DisplayMap.P3Hundred=DisplayTable[0];
        Tm1640B.DisplayMap.P3Ten=DisplayTable[1];
        Tm1640B.DisplayMap.P3Digital=DisplayTable[2];
    }
}

/******************************************************************************
 * Function: AdjustLedBackLightPWMControlData
 * Description: Adjust LED backlight brightness
 *
 * Sets the backlight brightness level (0-8).
 * Level 0 = dimmest, Level 8 = brightest
 *
 * Note: Function currently has no implementation (empty body).
 * Brightness control is handled via BrightLevel variable in TM_1640_Send().
 *
 * Parameters:
 *   Level - Brightness level (0-8)
 * Returns: None
 ******************************************************************************/
void AdjustLedBackLightPWMControlData(u8 Level)
{
    /* Brightness control implementation placeholder */
    /* Actual brightness is controlled by BrightLevel variable */
}

/******************************************************************************
 * Function: PushToIgniteDisplay
 * Description: Display push-to-ignite indicator icons
 *
 * Note: Function currently disabled (commented out).
 * Would control push-to-ignite status indicators.
 *
 * Parameters:
 *   display_mode - 1=show icons, 0=hide icons
 * Returns: None
 ******************************************************************************/
void PushToIgniteDisplay(u8 display_mode)
{
    /* Push-to-ignite display functionality is not currently active */
}

/******************************************************************************
 * Function: batteryDisplay
 * Description: Display battery level indicator
 *
 * Note: Function currently disabled (commented out).
 * Would display battery charge level (0-5 bars).
 *
 * Parameters:
 *   battery_level - Battery level (0-5)
 * Returns: None
 ******************************************************************************/
void batteryDisplay(uint8_t battery_level)
{
    /* Battery display functionality is not currently active */
}

/******************************************************************************
 * Function: MenuDisplay
 * Description: Display menu selection indicators
 *
 * Note: Function currently disabled (commented out).
 * Would display menu mode icons (Neapolitan, New York, Frozen, Manual).
 *
 * Parameters:
 *   menu_mode - Menu selection (0-4)
 * Returns: None
 ******************************************************************************/
void MenuDisplay(uint8_t menu_mode)
{
    /* Menu display functionality is not currently active */
}

/******************************************************************************
 * Function: WorkStateDisplay
 * Description: Display work state indicators
 *
 * Note: Function currently disabled (commented out).
 * Would display work mode icons (Finish, Preheat).
 *
 * Parameters:
 *   work_mode - Work mode (0=idle, 1=finish, 2=preheat)
 * Returns: None
 ******************************************************************************/
void WorkStateDisplay(uint8_t work_mode)
{
    /* Work state display functionality is not currently active */
}

/******************************************************************************
 * Function: MotorSpeedDisplay
 * Description: Display motor speed level
 *
 * Note: Function currently disabled (commented out).
 * Would display motor speed as a digit.
 *
 * Parameters:
 *   motor_speed - Motor speed level (0-9)
 * Returns: None
 ******************************************************************************/
void MotorSpeedDisplay(uint8_t motor_speed)
{
    /* Motor speed display functionality is not currently active */
}

/******************************************************************************
 * Function: ProbeDisplay
 * Description: Display probe temperatures based on current settings
 *
 * This function displays all three probe temperatures and their status.
 * It handles different display modes based on system_data.SetIndex:
 * - Case 0: Display all probes in ACT mode (showing actual temperatures)
 * - Case 1: Display P1 in SET mode (blinking), P2 and P3 in ACT mode
 * - Case 2: Display P2 in SET mode (blinking), P1 and P3 in ACT mode
 * - Case 3: Display P3 in SET mode (blinking), P1 and P2 in ACT mode
 * - Case 4: Display all probes in ACT mode
 *
 * For each probe, if TempUnplugeErr indicates probe is unplugged,
 * display is blanked and icons are turned off.
 *
 * Parameters:
 *   temp - Temperature structure containing all probe readings
 * Returns: None
 ******************************************************************************/
void ProbeDisplay(Temp_GetTypeDef temp)
{
    switch(system_data.SetIndex)
    {
        case 0:  /* All probes in ACT mode */
            /* Probe 1 */
            if(TempUnplugeErr[1]==1)  /* Probe 1 unplugged */
            {
                AdjustP1TempData(temp.Thermocouple1, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act1=0;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P1Icon=0;
            }
            else  /* Probe 1 connected */
            {
                AdjustP1TempData(temp.Thermocouple1, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Act1=1;  /* Show ACT indicator */
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P1Icon=1;
            }

            /* Probe 2 */
            if(TempUnplugeErr[2]==1)  /* Probe 2 unplugged */
            {
                AdjustP2TempData(temp.Thermocouple2, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act2=0;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P2Icon=0;
            }
            else  /* Probe 2 connected */
            {
                AdjustP2TempData(temp.Thermocouple2, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Act2=1;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P2Icon=1;
            }

            /* Probe 3 */
            if(TempUnplugeErr[3]==1)  /* Probe 3 unplugged */
            {
                AdjustP3TempData(temp.Thermocouple3, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act3=0;
                Tm1640B.DisplayMap.Set3=0;
                Tm1640B.DisplayMap.P3Icon=0;
            }
            else  /* Probe 3 connected */
            {
                AdjustP3TempData(temp.Thermocouple3, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Act3=1;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P3Icon=1;
            }
            break;

        case 1:  /* Setting Probe 1 target temperature */
            /* Probe 1: Display SET value with blinking */
            if(TempUnplugeErr[1]==1)
            {
                AdjustP1TempData(temp.Thermocouple1, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act1=0;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P1Icon=0;
            }
            else
            {
                AdjustP1TempData(system_data.Probe1Set, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Set1=1;  /* Show SET indicator (blinking) */
                Tm1640B.DisplayMap.Act1=0;
                Tm1640B.DisplayMap.P1Icon=1;
            }

            /* Probe 2: Display actual temperature */
            if(TempUnplugeErr[2]==1)
            {
                AdjustP2TempData(temp.Thermocouple2, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act2=0;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P2Icon=0;
            }
            else
            {
                AdjustP2TempData(temp.Thermocouple2, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Act2=1;
                Tm1640B.DisplayMap.Set2=0;
                Tm1640B.DisplayMap.P2Icon=1;
            }

            /* Probe 3: Display actual temperature */
            if(TempUnplugeErr[3]==1)
            {
                AdjustP3TempData(temp.Thermocouple3, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act3=0;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P3Icon=0;
            }
            else
            {
                AdjustP3TempData(temp.Thermocouple3, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Act3=1;
                Tm1640B.DisplayMap.Set3=0;
                Tm1640B.DisplayMap.P3Icon=1;
            }
            break;

        case 2:  /* Setting Probe 2 target temperature */
            /* Probe 1: Display actual temperature */
            if(TempUnplugeErr[1]==1)
            {
                AdjustP1TempData(temp.Thermocouple1, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act1=0;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P1Icon=0;
            }
            else
            {
                AdjustP1TempData(temp.Thermocouple1, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.Act1=1;
                Tm1640B.DisplayMap.P1Icon=1;
            }

            /* Probe 2: Display SET value with blinking */
            if(TempUnplugeErr[2]==1)
            {
                AdjustP2TempData(temp.Thermocouple2, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act2=0;
                Tm1640B.DisplayMap.Set2=0;
                Tm1640B.DisplayMap.P2Icon=0;
            }
            else
            {
                AdjustP2TempData(system_data.Probe2Set, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Set2=1;  /* Show SET indicator (blinking) */
                Tm1640B.DisplayMap.Act2=0;
                Tm1640B.DisplayMap.P2Icon=1;
            }

            /* Probe 3: Display actual temperature */
            if(TempUnplugeErr[3]==1)
            {
                AdjustP3TempData(temp.Thermocouple3, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act3=0;
                Tm1640B.DisplayMap.Set3=0;
                Tm1640B.DisplayMap.P3Icon=0;
            }
            else
            {
                AdjustP3TempData(temp.Thermocouple3, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Act3=1;
                Tm1640B.DisplayMap.Set3=0;
                Tm1640B.DisplayMap.P3Icon=1;
            }
            break;

        case 3:  /* Setting Probe 3 target temperature */
            /* Probe 1: Display actual temperature */
            if(TempUnplugeErr[1]==1)
            {
                AdjustP1TempData(temp.Thermocouple1, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act1=0;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P1Icon=0;
            }
            else
            {
                AdjustP1TempData(temp.Thermocouple1, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.Act1=1;
                Tm1640B.DisplayMap.P1Icon=1;
            }

            /* Probe 2: Display actual temperature */
            if(TempUnplugeErr[2]==1)
            {
                AdjustP2TempData(temp.Thermocouple2, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act2=0;
                Tm1640B.DisplayMap.Set2=0;
                Tm1640B.DisplayMap.P2Icon=0;
            }
            else
            {
                AdjustP2TempData(temp.Thermocouple2, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Set2=0;
                Tm1640B.DisplayMap.Act2=1;
                Tm1640B.DisplayMap.P2Icon=1;
            }

            /* Probe 3: Display SET value with blinking */
            if(TempUnplugeErr[3]==1)
            {
                AdjustP3TempData(temp.Thermocouple3, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act3=0;
                Tm1640B.DisplayMap.Set3=0;
                Tm1640B.DisplayMap.P3Icon=0;
            }
            else
            {
                AdjustP3TempData(system_data.Probe3Set, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Act3=0;
                Tm1640B.DisplayMap.Set3=1;  /* Show SET indicator (blinking) */
                Tm1640B.DisplayMap.P3Icon=1;
            }
            break;

        case 4:  /* All probes in ACT mode (same as case 0) */
            /* Probe 1 */
            if(TempUnplugeErr[1]==1)
            {
                AdjustP1TempData(temp.Thermocouple1, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act1=0;
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.P1Icon=0;
            }
            else
            {
                AdjustP1TempData(temp.Thermocouple1, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Set1=0;
                Tm1640B.DisplayMap.Act1=1;
                Tm1640B.DisplayMap.P1Icon=1;
            }

            /* Probe 2 */
            if(TempUnplugeErr[2]==1)
            {
                AdjustP2TempData(temp.Thermocouple2, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act2=0;
                Tm1640B.DisplayMap.Set2=0;
                Tm1640B.DisplayMap.P2Icon=0;
            }
            else
            {
                AdjustP2TempData(temp.Thermocouple2, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Set2=0;
                Tm1640B.DisplayMap.Act2=1;
                Tm1640B.DisplayMap.P2Icon=1;
            }

            /* Probe 3 */
            if(TempUnplugeErr[3]==1)
            {
                AdjustP3TempData(temp.Thermocouple3, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.Act3=0;
                Tm1640B.DisplayMap.Set3=0;
                Tm1640B.DisplayMap.P3Icon=0;
            }
            else
            {
                AdjustP3TempData(temp.Thermocouple3, system_data.temperature_uints, 1, "noting", 1);
                Tm1640B.DisplayMap.Act3=1;
                Tm1640B.DisplayMap.Set3=0;
                Tm1640B.DisplayMap.P3Icon=1;
            }
            break;
    }
}

/******************************************************************************
 * Function: SetDisplay
 * Description: Display settings being adjusted with blinking
 *
 * This function displays the current setting being adjusted with a
 * blinking effect. Currently only handles temperature setting (case 1).
 *
 * Parameters:
 *   temp  - Temperature structure (not used in current implementation)
 *   clear - Flag to reset flash timer
 * Returns: None
 ******************************************************************************/
void SetDisplay(Temp_GetTypeDef temp, u8 clear)
{
    static u8 flash_timer=0;
    flash_timer++;

    if(clear)
    {
        flash_timer=0;
    }

    switch(system_data.SetIndex)
    {
        case 0:
            /* No setting adjustment active */
            break;

        case 1:  /* Temperature setting adjustment */
            if(flash_timer<5)
            {
                /* Display ON phase */
                AdjustActualTempData(system_data.InTempSet, system_data.temperature_uints, 1, "nothing", 1);
            }
            else if(flash_timer<10)
            {
                /* Display OFF phase (blinking) */
                AdjustActualTempData(system_data.InTempSet, system_data.temperature_uints, 1, "   ", 1);
                Tm1640B.DisplayMap.ActualThousand = DigitalTubeDisplayTable[10];
            }
            else
            {
                flash_timer=0;
            }
            break;
    }
}

/******************************************************************************
 * Function: DisplayProbeWithSETACT
 * Description: Display individual probe with SET or ACT indicator
 *
 * This function displays a single probe's temperature with proper
 * SET/ACT indicator based on the display mode. It handles:
 * - Probe error detection (unplugged)
 * - SET mode: Display target temperature
 * - ACT mode: Display actual temperature
 * - Optional blinking for setting adjustment
 *
 * Parameters:
 *   probe_index - Probe number (0=P1, 1=P2, 2=P3)
 *   temp        - Temperature structure with all probe readings
 *   show_set    - 0=show actual temp (ACT), 1=show set temp (SET)
 *   blink       - 0=steady display, 1=blinking display
 * Returns: None
 ******************************************************************************/
void DisplayProbeWithSETACT(u8 probe_index, Temp_GetTypeDef temp, u8 show_set, u8 blink)
{
    u16 temp_value;
    u8 temp_err = 0;

    /* Get probe error status */
    switch(probe_index)
    {
        case 0: temp_err = TempUnplugeErr[1]; break;
        case 1: temp_err = TempUnplugeErr[2]; break;
        case 2: temp_err = TempUnplugeErr[3]; break;
    }

    if(temp_err == 1)  /* Probe is unplugged or has error */
    {
        /* Blank the display for this probe */
        switch(probe_index)
        {
            case 0:
                AdjustP1TempData(0, system_data.temperature_uints, 0, "   ", 0);
                Tm1640B.DisplayMap.P1Icon = 0;  /* Turn off P1 icon */
                Tm1640B.DisplayMap.Set1 = 0;    /* Turn off SET indicator */
                Tm1640B.DisplayMap.Act1 = 0;    /* Turn off ACT indicator */
                break;
            case 1:
                AdjustP2TempData(0, system_data.temperature_uints, 0, "   ", 0);
                Tm1640B.DisplayMap.P2Icon = 0;  /* Turn off P2 icon */
                Tm1640B.DisplayMap.Set2 = 0;
                Tm1640B.DisplayMap.Act2 = 0;
                break;
            case 2:
                AdjustP3TempData(0, system_data.temperature_uints, 0, "   ", 0);
                Tm1640B.DisplayMap.P3Icon = 0;  /* Turn off P3 icon */
                Tm1640B.DisplayMap.Set3 = 0;
                Tm1640B.DisplayMap.Act3 = 0;
                break;
        }
        return;  /* Exit early if probe has error */
    }

    /* Get temperature value to display */
    if(show_set)
    {
        /* Display set point temperature */
        temp_value = system_data.probe_set_temp[probe_index];
    }
    else
    {
        /* Display actual measured temperature */
        switch(probe_index)
        {
            case 0: temp_value = temp.Thermocouple1; break;
            case 1: temp_value = temp.Thermocouple2; break;
            case 2: temp_value = temp.Thermocouple3; break;
        }
    }

    /* Display the temperature value and update indicators */
    switch(probe_index)
    {
        case 0:  /* Probe 1 */
            AdjustP1TempData(temp_value, system_data.temperature_uints, blink, "nothing", 0);
Tm1640B.DisplayMap.P1Icon = 1;//changed
            /* Set SET/ACT indicators */
            if(show_set)
            {
                Tm1640B.DisplayMap.Set1 = 1;  /* Show SET */
                Tm1640B.DisplayMap.Act1 = 0;
            }
            else
            {
                Tm1640B.DisplayMap.Set1 = 0;
                Tm1640B.DisplayMap.Act1 = 1;  /* Show ACT */
            }
            break;

        case 1:  /* Probe 2 */
            AdjustP2TempData(temp_value, system_data.temperature_uints, blink, "nothing", 0);
Tm1640B.DisplayMap.P2Icon = 1;//changed
            if(show_set)
            {
                Tm1640B.DisplayMap.Set2 = 1;
                Tm1640B.DisplayMap.Act2 = 0;
            }
            else
            {
                Tm1640B.DisplayMap.Set2 = 0;
                Tm1640B.DisplayMap.Act2 = 1;
            }
            break;

        case 2:  /* Probe 3 */
            AdjustP3TempData(temp_value, system_data.temperature_uints, blink, "nothing", 0);
Tm1640B.DisplayMap.P3Icon = 1;
            if(show_set)
            {
                Tm1640B.DisplayMap.Set3 = 1;
                Tm1640B.DisplayMap.Act3 = 0;
            }
            else
            {
                Tm1640B.DisplayMap.Set3 = 0;
                Tm1640B.DisplayMap.Act3 = 1;
            }
            break;
    }
}

/******************************************************************************
 * Function: ProbeReachDisplay
 * Description: Handle display when probe reaches target temperature
 *
 * This function monitors all three probes and:
 * - Detects when a probe reaches its target temperature
 * - Triggers beep alert when target is reached (up to 3 beeps)
 * - Blinks the probe display when at target temperature
 * - Manages beep timing and counting
 *
 * The blinking is handled by alternating between showing the temperature
 * and blanking it every 5 cycles (controlled by warning_timer).
 *
 * Parameters:
 *   temp - Temperature structure with current probe readings
 * Returns: None
 *
 * Global Variables Modified:
 *   BeepOnFlag - Set to 1 to trigger beep
 ******************************************************************************/
void ProbeReachDisplay(Temp_GetTypeDef temp)
{
    static u8 warning_timer = 0;
    static u8 probe1_reached = 0, probe2_reached = 0, probe3_reached = 0;
    static u8 beep_counter = 0;
    static u8 beep_delay = 0;

    /* Check if each probe has reached target (only if probe is connected) */
    u8 p1_reached = 0, p2_reached = 0, p3_reached = 0;

    if(TempUnplugeErr[1] == 0)  /* Probe 1 connected */
    {
        p1_reached = (system_data.probe_set_temp[0] == temp.Thermocouple1);
    }

    if(TempUnplugeErr[2] == 0)  /* Probe 2 connected */
    {
        p2_reached = (system_data.probe_set_temp[1] == temp.Thermocouple2);
    }

    if(TempUnplugeErr[3] == 0)  /* Probe 3 connected */
    {
        p3_reached = (system_data.probe_set_temp[2] == temp.Thermocouple3);
    }

    /* Detect newly reached targets (transition from not-reached to reached) */
    u8 any_newly_reached =
        (!probe1_reached && p1_reached) ||
        (!probe2_reached && p2_reached) ||
        (!probe3_reached && p3_reached);

    /* Trigger beep when target is newly reached (max 3 beeps) */
    if(any_newly_reached && beep_counter < 3)
    {
        BeepOnFlag = 1;
        beep_counter++;
        beep_delay = 0;
    }

    /* Manage beep timing */
    if(BeepOnFlag)
    {
        beep_delay++;
        if(beep_delay >= 10)  /* Beep duration: 10 cycles */
        {
            beep_delay = 0;
            if(beep_counter >= 3)
            {
                BeepOnFlag = 0;
                beep_counter = 0;
            }
        }
    }

    /* Update previous state */
    probe1_reached = p1_reached;
    probe2_reached = p2_reached;
    probe3_reached = p3_reached;

    /* Blink warning display for probes at target temperature */
    warning_timer++;
    if(warning_timer > 10) warning_timer = 0;

    /* Probe 1: Blink if at target */
    if(p1_reached && TempUnplugeErr[1] == 0)
    {
        if(warning_timer < 5)
        {
            /* Display ON phase: Show temperature */
            AdjustP1TempData(system_data.probe_set_temp[0], system_data.temperature_uints, 1, "nothing", 0);
        }
        else
        {
            /* Display OFF phase: Blank display */
            AdjustP1TempData(system_data.probe_set_temp[0], system_data.temperature_uints, 1, "   ", 0);
        }
    }

    /* Probe 2: Blink if at target */
    if(p2_reached && TempUnplugeErr[2] == 0)
    {
        if(warning_timer < 5)
        {
            AdjustP2TempData(system_data.probe_set_temp[1], system_data.temperature_uints, 1, "nothing", 0);
        }
        else
        {
            AdjustP2TempData(system_data.probe_set_temp[1], system_data.temperature_uints, 1, "   ", 0);
        }
    }

    /* Probe 3: Blink if at target */
    if(p3_reached && TempUnplugeErr[3] == 0)
    {
        if(warning_timer < 5)
        {
            AdjustP3TempData(system_data.probe_set_temp[2], system_data.temperature_uints, 1, "nothing", 0);
        }
        else
        {
            AdjustP3TempData(system_data.probe_set_temp[2], system_data.temperature_uints, 1, "   ", 0);
        }
    }
}
void Cleardisplay(void){
	  u8 i;
    for(i = 0; i < 16; i++)
            {
                Tm1640B.DisplayMapTable[i] = 0x00;
            }

//						Tm1640B.DisplayMap.ONOFFIcon=0x0f;
}

/******************************************************************************
 * Function: WorkDisplay
 * Description: Main display handler for different work modes
 *
 * This function manages the entire display based on current work process state:
 * - idle: Blank display, wait for power button
 * - start_up: Show logo, temperatures, and auto-cycle between SET/ACT display
 * - rtd_temp_set: Temperature setting mode with probe selection
 * - shutdown: Clear display
 * - warning: Show error messages with blinking
 *
 * The function also handles automatic display mode cycling:
 * In start_up mode, it cycles between showing SET values (3 sec) and
 * ACT values (1 sec) automatically.
 *
 * Parameters:
 *   work_process_display - Current work process state
 *   temp                 - Temperature structure with all readings
 *   clear                - Flag to reset timers
 * Returns: None
 ******************************************************************************/
void WorkDisplay(_work_process work_process_display, Temp_GetTypeDef temp, u8 clear)
{
    u8 i;
    static u8 warning_timer = 0;
    static u8 flash_timer = 0;
    static _work_process last_work_process = idle;
    static u8 shutdown_icon_ticks = 0;
    flash_timer++;

    if(clear)
    {
        flash_timer = 0;
        system_data.display_timer = 0;
    }

    if(work_process_display != last_work_process)
    {
        if(work_process_display == shutdown)
        {
            shutdown_icon_ticks = 30; // 3 seconds at 100ms tick
            PowerStart_ShortPress = 0;
        }
        else
        {
            shutdown_icon_ticks = 0;
            PowerStart_ShortPress = 0;
        }
        last_work_process = work_process_display;
    }

    /* Auto-cycle display mode in start_up and rtd_temp_set states */
//    if(work_process_display == start_up || work_process_display == rtd_temp_set)
//    {
//        system_data.display_timer++;

//        /* Display cycle: SET for 3 sec (30 * 100ms), then ACT for 1 sec (10 * 100ms) */
//        if(system_data.display_timer < 30)
//        {
//            system_data.display_mode = 0;  /* Show SET values */
//        }
//        else if(system_data.display_timer < 40)
//        {
//            system_data.display_mode = 1;  /* Show ACT values */
//        }
//        else
//        {
//            system_data.display_timer = 0;  /* Restart cycle */
//        }
//			
//    }
if(work_process_display == start_up || work_process_display == rtd_temp_set) {
    system_data.display_timer++;
    
    // 修改后：SET显示3秒（30*100ms），ACT显示3秒（30*100ms）
    if(system_data.display_timer < 30) {
        system_data.display_mode = 0; // 显示SET
    } else if(system_data.display_timer < 60) {
        system_data.display_mode = 1; // 显示ACT
    } else {
        system_data.display_timer = 0; // 满6秒重置，重新循环
    }
}
    /* Handle display based on work process state */
    switch(work_process_display)
    {
        case test:
            /* Test mode - no display action */
            break;

        case rtd_temp_control:
            /* RTD temperature control mode - no display action */
            break;

        case idle:  /* Idle state - system off */
            /* Clear entire display */
            Cleardisplay();
            /* Check for power button press to start */
//				HAL_Delay(800);//changed
            if(PowerStart_FallingEdge)
            {
                PowerStart_FallingEdge = 0;
                work_process = start_up;
                system_data.SetIndex = 0;
                system_data.display_mode = 0;
                system_data.display_timer = 0;
            }
            break;

        case start_up:  /* Normal operation mode */
            /* Display logo and status icons */
            LogoDisplay();

            /* Display internal temperature */
            AdjustActualTempData(temp.InTtempCalDis, system_data.temperature_uints, 1, "nothing", 1);

            /* Auto-cycle between SET and ACT display modes */
            if(system_data.display_mode == 0)
            {
                /* Display SET values for all probes */
                for(i = 0; i < 3; i++)
                {
                    DisplayProbeWithSETACT(i, temp, 1, 0);  /* 1 = show SET */
                }
            }
            else
            {
                /* Display ACT values for all probes */
                for(i = 0; i < 3; i++)
                {
                    DisplayProbeWithSETACT(i, temp, 0, 0);  /* 0 = show ACT */
                }
            }

            /* Check and display probes at target temperature */
            ProbeReachDisplay(temp);

            /* Check for power button press to shutdown */
            if(PowerStart_FallingEdge)
            {
                PowerStart_FallingEdge = 0;
                work_process = shutdown;
            }

            knob_en;  /* Enable rotary encoder */
            break;

        case rtd_temp_set:  /* Temperature setting mode */
            LogoDisplay();
            AdjustActualTempData(temp.InTtempCalDis, system_data.temperature_uints, 1, "nothing", 1);

            /* Display based on which probe is being set */
            switch(system_data.SetIndex)
            {
                case 0:  /* No probe selected - auto-cycle display */
                    if(system_data.display_mode == 0)
                    {
                        /* Show SET values for all probes */
                        for(i = 0; i < 3; i++)
                        {
                            DisplayProbeWithSETACT(i, temp, 1, 0);  /* Show SET, no blink */
                        }
                    }
                    else
                    {
                        /* Show ACT values for all probes */
                        for(i = 0; i < 3; i++)
                        {
                            DisplayProbeWithSETACT(i, temp, 0, 0);  /* Show ACT, no blink */
                        }
                    }
                    break;

                case 1:  /* Setting Probe 1 */
                    /* P1: Show SET value with blinking */
                    DisplayProbeWithSETACT(0, temp, 1, 1);  /* Show SET, blink */
                    /* P2, P3: Show ACT values */
                    DisplayProbeWithSETACT(1, temp, 0, 0);  /* Show ACT, no blink */
                    DisplayProbeWithSETACT(2, temp, 0, 0);
                    break;

                case 2:  /* Setting Probe 2 */
                    DisplayProbeWithSETACT(0, temp, 0, 0);  /* P1: ACT */
                    DisplayProbeWithSETACT(1, temp, 1, 1);  /* P2: SET, blink */
                    DisplayProbeWithSETACT(2, temp, 0, 0);  /* P3: ACT */
                    break;

                case 3:  /* Setting Probe 3 */
                    DisplayProbeWithSETACT(0, temp, 0, 0);  /* P1: ACT */
                    DisplayProbeWithSETACT(1, temp, 0, 0);  /* P2: ACT */
                    DisplayProbeWithSETACT(2, temp, 1, 1);  /* P3: SET, blink */
                    break;
            }

            /* Check for power button press to shutdown */
            if(PowerStart_FallingEdge)
            {
                PowerStart_FallingEdge = 0;
                work_process = shutdown;
            }

            knob_en;  /* Enable rotary encoder */
            break;

        case shutdown:  /* Shutdown mode */
            /* Clear entire display */
            for(i = 0; i < 16; i++)
            {
                Tm1640B.DisplayMapTable[i] = 0x00;
            }

            if(shutdown_icon_ticks > 0)
            {
                PowerStart_ShortPress = 0;
            }

            if(PowerStart_ShortPress && shutdown_icon_ticks == 0)
            {
                shutdown_icon_ticks = 10; // 1 second at 100ms tick
                PowerStart_ShortPress = 0;
            }

            if(shutdown_icon_ticks > 0)
            {
                Tm1640B.DisplayMap.ONOFFIcon = 0x0f;
                shutdown_icon_ticks--;
            }

            SystemErrState = NoErr;  /* Clear any error state */

            /* Check for power button press to restart */
            if(PowerStart_FallingEdge)
            {
                PowerStart_FallingEdge = 0;
                work_process = start_up;
                system_data.SetIndex = 0;
                system_data.display_mode = 0;
                system_data.display_timer = 0;
            }

            knob_off;  /* Disable rotary encoder */
            break;

        case warning:  /* Error/Warning state */
            warning_timer++;
            if(warning_timer > 10)
            {
                warning_timer = 0;
            }

            /* Allow long-press power key to shut down only for ErP */
//            if(SystemErrState == ErrP && PowerStart_FallingEdge)
//            {
//                PowerStart_FallingEdge = 0;
//                work_process = shutdown;
//                system_data.SetIndex = 0;
//                system_data.display_mode = 0;
//                system_data.display_timer = 0;
//            }

/* Clear probe display area */
            for(i = 0; i < 12; i++)
            {
                Tm1640B.DisplayMapTable[i] = 0x00;
            }

            /* Display error message with blinking */
            if(SystemErrState == ErrP)
            {
                if(warning_timer < 5)
                {
                    /* Display "ErP" error code */
                    AdjustActualTempData(system_data.InTempSetBackup, 2, 0, "ErP", 0);//changed
									
                }
                else
                {
                    /* Blank display (blinking effect) */
                    AdjustActualTempData(system_data.InTempSetBackup, 2, 0, "   ", 0);
                }
                break;
            }

            /* Check for power button press to shutdown */
            if(PowerStart_FallingEdge)
            {
                PowerStart_FallingEdge = 0;
                work_process = shutdown;
            }
            break;
    }
}
