#ifndef _CRC_H
#define _CRC_H
#include "config.h"
unsigned char CRC8_2(unsigned char* vptr, unsigned char len);
uint16_t CRC16_CCITT_FALSE(unsigned char *puchMsg, unsigned int usDataLen);  


#endif


