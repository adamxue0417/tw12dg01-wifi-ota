/******************************************************************************
 * @file    iap.c
 * @brief   In-Application Programming (IAP / OTA) Implementation
 * @details Provides flash erase/write operations using STM32 HAL for OTA
 *          firmware updates on STM32F030CCT6 (256KB flash, 2KB pages).
 *
 *          All FLASH_ErasePage / FLASH_ProgramHalfWord calls from the legacy
 *          STM32F0xx standard library have been replaced with their HAL
 *          equivalents:
 *            HAL_FLASHEx_Erase()             (page erase)
 *            HAL_FLASH_Program(HALFWORD, ...) (16-bit write)
 ******************************************************************************/
#include "iap.h"
#include "stm32f0xx_hal.h"

/*---------------------------------------------------------------------------
 * Private buffer: 1024 halfwords = 2048 bytes = 1 flash page
 *---------------------------------------------------------------------------*/
static uint16_t iapbuf[1024];

/*---------------------------------------------------------------------------
 * Private helper: erase one 2KB page and write iapbuf[] to it
 *---------------------------------------------------------------------------*/
static void _write_page(uint32_t fwaddr, uint16_t *buf, uint16_t count)
{
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t PageError = 0;
    uint16_t j;

    HAL_FLASH_Unlock();

    EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
    EraseInitStruct.PageAddress = fwaddr;
    EraseInitStruct.NbPages     = 1;
    HAL_FLASHEx_Erase(&EraseInitStruct, &PageError);

    for (j = 0; j < count; j++)
    {
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD,
                          fwaddr + (uint32_t)j * 2u,
                          (uint64_t)buf[j]);
    }

    HAL_FLASH_Lock();
}

/*---------------------------------------------------------------------------
 * Public API
 *---------------------------------------------------------------------------*/

/**
 * @brief  Write application binary to flash, 2KB at a time.
 *         Data bytes are packed as little-endian halfwords before writing.
 */
void iap_write_appbin(uint32_t appxaddr, uint8_t *appbuf, uint32_t appsize)
{
    uint16_t i = 0;
    uint32_t t;
    uint32_t fwaddr = appxaddr;

    __disable_irq();

    for (t = 0; t < appsize; t += 2)
    {
        /* Pack two bytes into one halfword (little-endian) */
        iapbuf[i++] = ((uint16_t)appbuf[1] << 8) | (uint16_t)appbuf[0];
        appbuf += 2;

        if (i == 1024)                /* Buffer full – write one full page */
        {
            i = 0;
            _write_page(fwaddr, iapbuf, 1024);
            fwaddr += IAP_FLASH_PAGE_SIZE;
        }
    }

    if (i > 0)                        /* Write any remaining partial page */
    {
        _write_page(fwaddr, iapbuf, i);
    }

    __enable_irq();
}

/**
 * @brief  Mark firmware download complete.
 *         Writes 0x1A1A / 0x2B2B to UPGRADEaddr1 so the bootloader can
 *         detect a pending update on the next reset.
 */
void recv_bin_success(void)
{
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t PageError = 0;
    int i;

    static const uint16_t flashBUF[2] = {0x1A1A, 0x2B2B};

    __disable_irq();

    HAL_FLASH_Unlock();

    EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
    EraseInitStruct.PageAddress = UPGRADEaddr1;
    EraseInitStruct.NbPages     = 1;
    HAL_FLASHEx_Erase(&EraseInitStruct, &PageError);

    for (i = 0; i < 2; i++)
    {
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD,
                          UPGRADEaddr1 + (uint32_t)i * 2u,
                          (uint64_t)flashBUF[i]);
    }

    HAL_FLASH_Lock();

    __enable_irq();
}

/**
 * @brief  Check whether the bootloader confirmed a successful OTA update.
 *         Looks for the magic value 0x5E5E at UPGRADEaddr1+4.
 *         If found, clears the flag and returns 1 so the app can confirm.
 */
uint8_t is_ota_success(void)
{
    uint16_t iapf2;
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t PageError = 0;
    int i;

    static const uint16_t flashBUF[3] = {0x3C3C, 0x4D4D, 0x0000};

    __disable_irq();
    iapf2 = *(volatile uint16_t *)(UPGRADEaddr1 + 4u);
    __enable_irq();

    if (iapf2 == 0x5E5E)
    {
        HAL_FLASH_Unlock();

        EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
        EraseInitStruct.PageAddress = UPGRADEaddr1;
        EraseInitStruct.NbPages     = 1;
        HAL_FLASHEx_Erase(&EraseInitStruct, &PageError);

        for (i = 0; i < 3; i++)
        {
            HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD,
                              UPGRADEaddr1 + (uint32_t)i * 2u,
                              (uint64_t)flashBUF[i]);
        }

        HAL_FLASH_Lock();
        return 1u;
    }

    return 0u;
}

/**
 * @brief  Called after a complete firmware image has been received.
 */
void download_success(void)
{
    recv_bin_success();
}

/*---------------------------------------------------------------------------
 * CRC16 / AUG-CCITT  (poly=0x1021, init=0x1D0F, no bit-reversal)
 * This matches the algorithm used by the WiFi module OTA protocol.
 *---------------------------------------------------------------------------*/
uint16_t CRC16_AUG_CCITT(const uint8_t *puchMsg, uint32_t usDataLen)
{
    uint16_t wCRCin = 0x1D0Fu;
    const uint16_t wCPoly = 0x1021u;
    uint8_t  wChar;
    uint32_t i;
    int      bit;

    for (i = 0; i < usDataLen; i++)
    {
        wChar    = puchMsg[i];
        wCRCin  ^= (uint16_t)((uint16_t)wChar << 8);
        for (bit = 0; bit < 8; bit++)
        {
            if (wCRCin & 0x8000u)
                wCRCin = (uint16_t)((wCRCin << 1) ^ wCPoly);
            else
                wCRCin = (uint16_t)(wCRCin << 1);
        }
    }
    return wCRCin;
}
