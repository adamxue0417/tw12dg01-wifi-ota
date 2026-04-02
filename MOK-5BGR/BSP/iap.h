/******************************************************************************
 * @file    iap.h
 * @brief   In-Application Programming (IAP / OTA) Header
 * @details Flash memory map and function declarations for OTA firmware update.
 *          Designed for STM32F030CCT6 (256KB flash, 2KB pages).
 *
 * Flash Memory Layout:
 *   0x08000000 - 0x08004FFF  (20KB)   System + App entry
 *   0x08000C00 - 0x08000FFF  (1 page) System parameters (SysParametersAddr)
 *   0x08005000 - 0x08005800  (1 page) OTA upgrade flags  (UPGRADEaddr1)
 *   0x08006000 - 0x08024800  (122KB)  App code (rest of region before backup)
 *   0x08024800 - 0x0803FFFF  (110KB)  OTA firmware backup (FLASH_BAK_ADDR)
 ******************************************************************************/
#ifndef __IAP_H__
#define __IAP_H__

#include "main.h"
#include <stdint.h>

/*---------------------------------------------------------------------------
 * Flash address definitions
 *---------------------------------------------------------------------------*/
/** Start of STM32 flash */
#define STM32_FLASH_BASE            0x08000000UL

/** 1 page (2KB): stores system parameters */
#define SysParametersAddr           0x08000C00UL

/** 1 page (2KB): OTA upgrade flag storage */
#define UPGRADEaddr1                0x08005000UL

/** OTA firmware backup area start (110KB available until end of flash) */
#define SYS_APP_BAK_SAVE_ADDR_BASE  0x08024800UL
#define FLASH_BAK_ADDR              SYS_APP_BAK_SAVE_ADDR_BASE

/** Flash page size for STM32F030CCT6 */
#define IAP_FLASH_PAGE_SIZE         2048UL

/** Maximum supported OTA firmware size sent to phone app.
 *  Must fit in uint16_t (2 response bytes) and match the porting project value.
 *  60*1024 = 61440 = 0xF000, sent as bytes 0xF0 / 0x00.
 *  Physical backup area is 110KB; 60KB is the protocol-level limit. */
#define SUPPORT_FIRMWARE_SIZE       (60U * 1024U)

/*---------------------------------------------------------------------------
 * Public function declarations
 *---------------------------------------------------------------------------*/

/**
 * @brief  Write application binary data to flash backup area
 * @param  appxaddr  Destination flash start address
 * @param  appbuf    Pointer to source data buffer (little-endian byte pairs)
 * @param  appsize   Number of bytes to write (must be even)
 */
void iap_write_appbin(uint32_t appxaddr, uint8_t *appbuf, uint32_t appsize);

/**
 * @brief  Mark OTA download as complete (writes 0x1A1A/0x2B2B flags)
 */
void recv_bin_success(void);

/**
 * @brief  Check if bootloader has confirmed a successful OTA update
 * @return 1 = OTA was applied successfully, 0 = no pending OTA
 */
uint8_t is_ota_success(void);

/**
 * @brief  Called after full firmware download; delegates to recv_bin_success()
 */
void download_success(void);

/**
 * @brief  CRC16/AUG-CCITT (poly=0x1021, init=0x1D0F, no reflection)
 * @param  puchMsg    Data buffer
 * @param  usDataLen  Buffer length in bytes
 * @return 16-bit CRC value
 */
uint16_t CRC16_AUG_CCITT(const uint8_t *puchMsg, uint32_t usDataLen);

#endif /* __IAP_H__ */
