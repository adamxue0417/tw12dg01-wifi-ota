#include "config.h"
void InvertUint8(unsigned char *DesBuf, unsigned char *SrcBuf)
{
     int i;
     unsigned char temp = 0;

     for(i = 0; i < 8; i++)
     {
         if(SrcBuf[0] & (1 << i))
         {
             temp |= 1<<(7-i);
         }
     }
		 
     DesBuf[0] = temp;
}
void InvertUint16(unsigned short *DesBuf, unsigned short *SrcBuf)  
 {  
     int i;  
     unsigned short temp = 0;    
     
     for(i = 0; i < 16; i++)  
     {  
         if(SrcBuf[0] & (1 << i))
        {          
            temp |= 1<<(15 - i);  
        }
    }  
    DesBuf[0] = temp;  
}



/*****
多项式公式：x8+x2+x+1(107)
初始值INIT(HEX)：0
结果异或值XOROUT(HEX)：0
数据输入反转：No
数据输出反转：No
*****/
unsigned char CRC8_1(unsigned char* vptr, unsigned char len)
{
    const unsigned char *data = vptr;
    unsigned crc = 0;
    int i, j;
    for (j = len; j; j--, data++) {
        crc ^= (*data << 8);
        for (i = 8; i; i--) {
            if (crc & 0x8000)
                crc ^= (0x1070 << 3);
            crc <<= 1;
        }
    }
    return (unsigned char)(crc >> 8);
}

/*****
多项式公式：x8+x7+x6+x4+x2+x+1(1D7)
初始值INIT(HEX)：0xff
结果异或值XOROUT(HEX)：0
数据输入反转：No
数据输出反转：No
*****/
unsigned char CRC8_2(unsigned char* vptr, unsigned char len)
{
    const unsigned char *data = vptr;
    unsigned crc = 0xff00;//初始值
    int i, j;
    for (j = len; j; j--, data++){
        crc ^= (*data << 8);
        for (i = 8; i; i--) {
            if (crc & 0x8000)
                crc ^= (0x1D70 << 3);//多项式
            crc <<= 1;
        }
    }
    return (unsigned char)(crc >> 8);
}

uint16_t CRC16_CCITT(unsigned char *puchMsg, unsigned int usDataLen)  
{  
      unsigned short wCRCin = 0xFFFF;  
      unsigned short wCPoly = 0x1021;  
      unsigned char wChar = 0;  
	    int i;
      while (usDataLen--)     
			{  
					wChar = *(puchMsg++);  
					InvertUint8(&wChar, &wChar);  
					wCRCin ^= (wChar << 8); 
					
					for(i = 0; i < 8; i++)  
					{  
							if(wCRCin & 0x8000)
							{
									wCRCin = (wCRCin << 1) ^ wCPoly; 
							}            
							else 
							{              
									wCRCin = wCRCin << 1;  
							}
					}  
			}  
      InvertUint16(&wCRCin, &wCRCin);  
      return (wCRCin) ;  
} 

uint16_t CRC16_CCITT_FALSE(unsigned char *puchMsg, unsigned int usDataLen)  
{  
      unsigned short wCRCin = 0xFFFF;  
      unsigned short wCPoly = 0x1021;  
      unsigned char wChar = 0;  
	    int i;
      while (usDataLen--)     
			{  
					wChar = *(puchMsg++);  
//					InvertUint8(&wChar, &wChar);  
					wCRCin ^= (wChar << 8); 
					
					for(i = 0; i < 8; i++)  
					{  
							if(wCRCin & 0x8000)
							{
									wCRCin = (wCRCin << 1) ^ wCPoly; 
							}            
							else 
							{              
									wCRCin = wCRCin << 1;  
							}
					}  
			}  
//      InvertUint16(&wCRCin, &wCRCin);  
      return (wCRCin) ;  
} 



