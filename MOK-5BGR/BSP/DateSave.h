/******************************************************************************
 * @file    DateSave.h
 * @brief   Data Save/Flash Programming Module Header File
 * @details This module provides functions for In-Application Programming (IAP)
 *          to read, write, and erase flash memory for persistent data storage
 ******************************************************************************/
#ifndef __DATESAVE_H
#define __DATESAVE_H
#include "config.h"

/* IAP Command Definitions */
#define CMD_IDLE    0		 /* Idle mode (no operation) */
#define CMD_READ    1		 /* IAP byte read command */
#define CMD_PROGRAM 2		 /* IAP byte program/write command */
#define CMD_ERASE   3		 /* IAP byte erase command */

/* IAP Configuration */
#define ENABLE_IAP  0X82     /* Enable IAP operation (use when SYSCLK < 20MHz) */
#define IAP_ADDRESS 0X0400	 /* Flash test/storage address (1KB offset) */

/* Data Buffer Size */
#define DateNumMax 512       /* Maximum data buffer size in bytes */

/* External Variables */
extern u8 UpdateDateBuffer[DateNumMax];  /* Data buffer for flash read/write operations */

/**
 * @brief Initialize data save module
 * @details Prepares flash memory interface for IAP operations
 */
void DateSaveInit(void);

/**
 * @brief Data save task handler
 * @details Manages periodic or triggered flash save operations
 */
void DateSaveTask(void);

#endif
