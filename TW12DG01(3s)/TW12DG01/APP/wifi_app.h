/******************************************************************************
 * @file    wifi_app.h
 * @brief   WiFi APP / OTA Protocol Handler Header
 * @details Handles the two frame types sent by the WiFi module to the MCU:
 *
 *   1) APP command frame   header byte = 0xFE
 *      Controls power, temperature set-point, unit conversion, status query.
 *
 *   2) OTA firmware frame  header bytes = 0xFE 0xFE  (per OTA.docx)
 *      Transfers new firmware, stores it in the flash backup region, then
 *      resets the MCU so the bootloader can apply the update.
 *
 * Pin usage (same as Porting project):
 *   USART1 PA9  = TX  (to WiFi module RX)
 *   USART1 PA10 = RX  (from WiFi module TX)
 *   Baud: 115200, 8N1
 ******************************************************************************/
#ifndef __WIFI_APP_H__
#define __WIFI_APP_H__

/* Use only stdint.h here to avoid circular include with config.h */
#include <stdint.h>

/*---------------------------------------------------------------------------
 * Product / version
 *---------------------------------------------------------------------------*/
/** Product identifier sent in the OTA version query response */
#define WIFI_PRODUCT_ID         12001u

/** Firmware version number (matches #define version "100" in config.h) */
#define WIFI_FW_VERSION         99u

/** Number of meat probe channels reported to the phone app (0x5F response byte[7]) */
#define WIFI_PROBE_NUMBER       3u

/*---------------------------------------------------------------------------
 * OTA state structure (FE FE protocol per OTA.docx)
 *---------------------------------------------------------------------------*/
typedef struct
{
    uint8_t  SucessFlag;            /* Set after download_success() called */
    uint32_t g_ota_recv_sum;        /* Total bytes written to backup flash */
    uint16_t g_ota_FW_Buffer_sum;   /* Bytes currently in FW_Buffer (not yet flushed) */
} OTA_State_t;

extern OTA_State_t OTA_State;

/*---------------------------------------------------------------------------
 * Receive buffer size for a single WiFi frame (must be <= COM_RXSIZE=1280)
 *---------------------------------------------------------------------------*/
#define WIFI_RX_BUF_SIZE    1280u
#define WIFI_TX_BUF_SIZE    128u

/** "No probe" temperature value – sent to app when probe is in error */
#define TEMP_NOP            999u

/*---------------------------------------------------------------------------
 * Public function declarations
 *---------------------------------------------------------------------------*/

/**
 * @brief  Periodic WiFi APP/OTA task – call from the main scheduler (10ms).
 *         Checks COM1.rxFlag; if data is available, processes the frame and
 *         sends the appropriate response via USART1.
 */
void WifiAppTask(void);

/**
 * @brief  Build and transmit a 45-byte status message to the WiFi module.
 * @param  command  Command echo byte placed at snd_buf[1]
 */
void WifiSendStatus(uint8_t command);

#endif /* __WIFI_APP_H__ */
