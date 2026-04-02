/******************************************************************************
 * @file    wifi_app.c
 * @brief   WiFi APP / OTA Protocol Handler
 * @details Ported from TW11AW12-GD-DS-V1.55 / Program / App.c.
 *
 * Variable mapping (porting source → TW12DG01):
 *   Temperature.Proble1/2/3       → Temperature.Thermocouple1/2/3
 *   Temperature.InTtempCalDis     → Temperature.InTtempCalDis  (same)
 *   Temperature.InTempSetValue    → system_data.InTempSet
 *   Temperature.TemperatureUnits  → system_data.temperature_uints (UnitF/UnitC)
 *   Temperature.Probe1/2SetValue  → system_data.probe_set_temp[0/1/2]
 *   SystemErrMessage.*            → SystemErrState (_ErrState enum)
 *   MODE == Sleep/Shutdown        → work_process == idle/shutdown
 *   MODE = StartUpInit            → work_process = start_up
 *   TX1_Send_U8(len, buf)         → USART1_SendData(buf, len)
 *   GrillModel.STM32Firmware      → WIFI_FW_VERSION
 *   GrillModel.ProbeNumber        → WIFI_PROBE_NUMBER
 *
 * UART: USART1  PA9(TX) / PA10(RX)  115200 8N1
 ******************************************************************************/
/* config.h must come first so all project types are defined */
#include "config.h"
#include "wifi_app.h"
#include "iap.h"
#include "stm32f0xx_hal.h"
#include <string.h>

/*---------------------------------------------------------------------------
 * Global OTA state
 *---------------------------------------------------------------------------*/
OTA_State_t OTA_State;

/*---------------------------------------------------------------------------
 * Private buffers
 *---------------------------------------------------------------------------*/
/** Working copy of the received frame (avoids operating on DMA buffer) */
static uint8_t  rx_work_buf[WIFI_RX_BUF_SIZE];
static uint16_t rx_work_len;

/** Transmission buffer */
static uint8_t snd_buf[WIFI_TX_BUF_SIZE];

/** 2KB intermediate buffer: accumulate firmware before writing to flash */
static uint8_t FW_Buffer[2048];

/*---------------------------------------------------------------------------
 * Private helpers
 *---------------------------------------------------------------------------*/
static void _wifi_send(uint8_t *buf, uint16_t len)
{
    USART1_SendData(buf, len);
}

static void _soft_reset(void)
{
    __disable_irq();
    NVIC_SystemReset();
}

/*---------------------------------------------------------------------------
 * CRC-8  (poly=0x07, init=0x00) – used by the FE FE OTA protocol
 *---------------------------------------------------------------------------*/
static uint8_t _crc8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0x00u;
    uint8_t i, bit;
    for (i = 0u; i < len; i++)
    {
        crc ^= data[i];
        for (bit = 0u; bit < 8u; bit++)
        {
            if (crc & 0x80u)
                crc = (uint8_t)((crc << 1u) ^ 0x07u);
            else
                crc = (uint8_t)(crc << 1u);
        }
    }
    return crc;
}

/*---------------------------------------------------------------------------
 * Build and transmit a FE FE OTA response frame
 * Format: [FE][FE][LEN][CRC8_payload][PAYLOAD(LEN)][CRC16_H][CRC16_L]
 *---------------------------------------------------------------------------*/
static void _send_fefe(const uint8_t *payload, uint8_t len)
{
    uint16_t c16 = CRC16_AUG_CCITT(payload, (uint32_t)len);
    snd_buf[0] = 0xFEu;
    snd_buf[1] = 0xFEu;
    snd_buf[2] = len;
    snd_buf[3] = _crc8(payload, len);
    memcpy(&snd_buf[4], payload, len);
    snd_buf[4u + len] = (uint8_t)(c16 >> 8);
    snd_buf[5u + len] = (uint8_t)(c16 & 0xFFu);
    _wifi_send(snd_buf, (uint16_t)(6u + len));
}

/*===========================================================================
 * WifiSendStatus()
 * Build and transmit the 37-byte status message (0xFE command frame).
 * Frame layout matches TW11AW12-GD-DS-V1.55 SendStatusDataMessage().
 *===========================================================================*/
void WifiSendStatus(uint8_t command)
{
    uint16_t probe1 = (Temperature.Thermocouple1 == (int)TempErr)
                          ? TEMP_NOP : (uint16_t)Temperature.Thermocouple1;
    uint16_t probe2 = (Temperature.Thermocouple2 == (int)TempErr)
                          ? TEMP_NOP : (uint16_t)Temperature.Thermocouple2;
    uint16_t probe3 = (Temperature.Thermocouple3 == (int)TempErr)
                          ? TEMP_NOP : (uint16_t)Temperature.Thermocouple3;
    //uint16_t settemp = (uint16_t)system_data.InTempSet;
		uint16_t settemp = (uint16_t)TEMP_NOP ;

    snd_buf[0]  = 0xFEu;
    snd_buf[1]  = command;

    /* [2-4] ProbeC set — unused, always 0 */
    snd_buf[2]  = 0u;
    snd_buf[3]  = 0u;
    snd_buf[4]  = 0u;

    /* [5-7] Probe 1 actual */
    snd_buf[5]  = (uint8_t)(probe1 / 100u);
    snd_buf[6]  = (uint8_t)(probe1 % 100u / 10u);
    snd_buf[7]  = (uint8_t)(probe1 % 10u);

    /* [8-10] Probe 2 actual */
    snd_buf[8]  = (uint8_t)(probe2 / 100u);
    snd_buf[9]  = (uint8_t)(probe2 % 100u / 10u);
    snd_buf[10] = (uint8_t)(probe2 % 10u);

    /* [11-13] Probe 3 actual */
    snd_buf[11] = (uint8_t)(probe3 / 100u);
    snd_buf[12] = (uint8_t)(probe3 % 100u / 10u);
    snd_buf[13] = (uint8_t)(probe3 % 10u);

    /* [14-16] RTD set temperature (always show set) */
    snd_buf[14] = (uint8_t)(settemp / 100u);
    snd_buf[15] = (uint8_t)(settemp % 100u / 10u);
    snd_buf[16] = (uint8_t)(settemp % 10u);

    /* [17] Display state: 1 = showing set temp */
    //snd_buf[17] = 1u;
      snd_buf[17] = 2u;
    /* [18] Power state: 1=on  2=off */
    snd_buf[18] = (work_process == idle || work_process == shutdown) ? 2u : 1u;

    /* [19-26] Error flags */
    snd_buf[19] = (SystemErrState == ErrP)   ? 1u : 0u;  /* RTD probe error */
    snd_buf[20] = (SystemErrState == ErrL)   ? 1u : 0u;  /* Flame-out / ERL */
    snd_buf[21] = 0u;
    snd_buf[22] = (SystemErrState == ErrH)   ? 1u : 0u;  /* Over-temp */
    snd_buf[23] = (SystemErrState == ErrFan) ? 1u : 0u;  /* Fan error */
    snd_buf[24] = (SystemErrState == ErrHot) ? 1u : 0u;  /* Heater error */
    snd_buf[25] = (SystemErrState == ErrMot) ? 1u : 0u;  /* Motor error */
    snd_buf[26] = 0u;                                      /* No-pellet (not supported) */

    /* [27-30] Actuator states */
    snd_buf[27] = system_data.fan_run_state  ? 1u : 0u;   /* Fan running */
    snd_buf[28] = 0u;                                       /* Heater (not tracked separately) */
    snd_buf[29] = system_data.mot_run_state  ? 1u : 0u;   /* Auger/motor running */
    snd_buf[30] = 0u;                                       /* Smoke mode */

    /* [31] Temperature unit: 1=°F  2=°C */
    snd_buf[31] = (system_data.temperature_uints == UnitF) ? 1u : 2u;

    /* [32-35] Recipe/timer steps — not implemented */
    snd_buf[32] = 0u;
    snd_buf[33] = 0u;
    snd_buf[34] = 0u;
    snd_buf[35] = 0u;

    /* [36] End marker */
    snd_buf[36] = 0xFFu;

    _wifi_send(snd_buf, 37u);
}

/*===========================================================================
 * _process_fe_frame()
 * Handle APP commands (header byte 0xFE).
 * Matches TW11AW12-GD-DS-V1.55 AppTask() command handling.
 *===========================================================================*/
static void _process_fe_frame(uint8_t *data, uint16_t num)
{
    uint8_t  snd_len = 0;
    uint16_t temp;

    /* Validate end marker */
    if (data[num - 1u] != 0xFFu) return;

    switch (data[1])
    {
        /*----------------------------------------------------------
         * 0x01: Power on / off
         *----------------------------------------------------------*/
        case 0x01u:
            switch (data[2])
            {
                case 0x01u: /* Power ON */
                    if (work_process == idle || work_process == shutdown)
                        work_process = start_up;
                    break;
                case 0x02u: /* Power OFF */
                    if (work_process != idle && work_process != shutdown)
                        work_process = shutdown;
                    break;
            }
            memcpy(snd_buf, data, num);
            snd_len = (uint8_t)num;
            break;

        /*----------------------------------------------------------
         * 0x02: Echo
         *----------------------------------------------------------*/
        case 0x02u:
            memcpy(snd_buf, data, num);
            snd_len = (uint8_t)num;
            break;

        /*----------------------------------------------------------
         * 0x03: Grill set-temp UP by data[3] degrees
         *----------------------------------------------------------*/
        case 0x03u:
            if (data[2] == 0x01u)
            {
                if (system_data.InTempSet < InTempSetMax)
                {
                    system_data.InTempSet += (int)data[3];
                    if (system_data.InTempSet > InTempSetMax)
                        system_data.InTempSet = InTempSetMax;
                }
                system_data.probe_set_temp[0] = (uint16_t)system_data.InTempSet;
                system_data.probe_set_temp[1] = (uint16_t)system_data.InTempSet;
                system_data.probe_set_temp[2] = (uint16_t)system_data.InTempSet;
                snd_buf[0] = 0xFEu;
                snd_buf[1] = 0x03u;
                snd_buf[2] = 0x01u;
                snd_buf[3] = (uint8_t)((uint16_t)system_data.InTempSet / 100u);
                snd_buf[4] = (uint8_t)((uint16_t)system_data.InTempSet % 100u / 10u);
                snd_buf[5] = (uint8_t)((uint16_t)system_data.InTempSet % 10u);
                snd_buf[6] = 0xFFu;
                snd_len = 7u;
            }
            break;

        /*----------------------------------------------------------
         * 0x04: Grill set-temp DOWN by data[3] degrees
         *----------------------------------------------------------*/
        case 0x04u:
            if (data[2] == 0x01u)
            {
                if (system_data.InTempSet > InTempSetMin)
                {
                    system_data.InTempSet -= (int)data[3];
                    if (system_data.InTempSet < InTempSetMin)
                        system_data.InTempSet = InTempSetMin;
                }
                system_data.probe_set_temp[0] = (uint16_t)system_data.InTempSet;
                system_data.probe_set_temp[1] = (uint16_t)system_data.InTempSet;
                system_data.probe_set_temp[2] = (uint16_t)system_data.InTempSet;
                snd_buf[0] = 0xFEu;
                snd_buf[1] = 0x04u;
                snd_buf[2] = 0x01u;
                snd_buf[3] = (uint8_t)((uint16_t)system_data.InTempSet / 100u);
                snd_buf[4] = (uint8_t)((uint16_t)system_data.InTempSet % 100u / 10u);
                snd_buf[5] = (uint8_t)((uint16_t)system_data.InTempSet % 10u);
                snd_buf[6] = 0xFFu;
                snd_len = 7u;
            }
            break;

        /*----------------------------------------------------------
         * 0x05: Direct temperature set
         *   data[2]=0x01  grill set temp   → echo original frame
         *   data[2]=0x02  probe 1 set temp
         *   data[2]=0x03  probe 2 set temp
         *   data[2]=0x04  probe 3 set temp
         *----------------------------------------------------------*/
        case 0x05u:
            switch (data[2])
            {
                case 0x01u: /* Grill direct set — echo original frame */
                    if (num >= 6u)
                    {
                        temp = (uint16_t)(data[3] % 10u) * 100u
                             + (uint16_t)(data[4] % 10u) * 10u
                             + (uint16_t)(data[5] % 10u);
                        if (temp > (uint16_t)InTempSetMax) temp = (uint16_t)InTempSetMax;
                        if (temp < (uint16_t)InTempSetMin) temp = (uint16_t)InTempSetMin;
                        system_data.InTempSet = (int)temp;
                        system_data.probe_set_temp[0] = temp;
                        system_data.probe_set_temp[1] = temp;
                        system_data.probe_set_temp[2] = temp;
                        memcpy(snd_buf, data, num);
                        snd_len = (uint8_t)num;
                    }
                    break;

                case 0x02u: /* Probe 1 direct set */
                case 0x03u: /* Probe 2 direct set */
                case 0x04u: /* Probe 3 direct set */
                    if (num >= 6u)
                    {
                        uint8_t pidx = data[2] - 0x02u;  /* 0x02→0, 0x03→1, 0x04→2 */
                        temp = (uint16_t)(data[3] % 10u) * 100u
                             + (uint16_t)(data[4] % 10u) * 10u
                             + (uint16_t)(data[5] % 10u);
                        if (temp > TEMP_NOP - 1u) temp = TEMP_NOP - 1u;
                        system_data.probe_set_temp[pidx] = temp;
                        snd_buf[0] = 0xFEu;
                        snd_buf[1] = 0x05u;
                        snd_buf[2] = data[2];
                        snd_buf[3] = (uint8_t)(system_data.probe_set_temp[pidx] / 100u);
                        snd_buf[4] = (uint8_t)(system_data.probe_set_temp[pidx] % 100u / 10u);
                        snd_buf[5] = (uint8_t)(system_data.probe_set_temp[pidx] % 10u);
                        snd_buf[6] = 0xFFu;
                        snd_len = 7u;
                    }
                    break;
            }
            break;

        /*----------------------------------------------------------
         * 0x06: Query current grill set temperature
         *----------------------------------------------------------*/
        case 0x06u:
            if (data[2] == 0x01u)
            {
                snd_buf[0] = 0xFEu;
                snd_buf[1] = 0x06u;
                snd_buf[2] = 0x01u;
                snd_buf[3] = (uint8_t)((uint16_t)system_data.InTempSet / 100u);
                snd_buf[4] = (uint8_t)((uint16_t)system_data.InTempSet % 100u / 10u);
                snd_buf[5] = (uint8_t)((uint16_t)system_data.InTempSet % 10u);
                snd_buf[6] = 0xFFu;
                snd_len = 7u;
            }
            break;

        /*----------------------------------------------------------
         * 0x07: Probe set+actual query
         *   data[2]=0x01  probe 1
         *   data[2]=0x02  probe 2
         *   data[2]=0x03  probe 3
         * Response: FE 07 [num] [set_H][M][L] [act_H][M][L] FF
         *----------------------------------------------------------*/
//        case 0x07u:
//        {
//            uint8_t  pidx;
//            uint16_t pset, pact;
//            int      pact_raw;

//            if (data[2] < 0x01u || data[2] > 0x03u) break;
//            pidx = data[2] - 0x01u;
//            pset = system_data.probe_set_temp[pidx];
//            pact_raw = (pidx == 0u) ? Temperature.Thermocouple1 :
//                       (pidx == 1u) ? Temperature.Thermocouple2 :
//                                      Temperature.Thermocouple3;
//            pact = (pact_raw == (int)TempErr) ? TEMP_NOP : (uint16_t)pact_raw;

//            snd_buf[0] = 0xFEu;
//            snd_buf[1] = 0x07u;
//            snd_buf[2] = data[2];
//            snd_buf[3] = (uint8_t)(pset / 100u);
//            snd_buf[4] = (uint8_t)(pset % 100u / 10u);
//            snd_buf[5] = (uint8_t)(pset % 10u);
//            snd_buf[6] = (uint8_t)(pact / 100u);
//            snd_buf[7] = (uint8_t)(pact % 100u / 10u);
//            snd_buf[8] = (uint8_t)(pact % 10u);
//            snd_buf[9] = 0xFFu;
//            snd_len = 10u;
//            break;
//        }
case 0x07u:
{
    snd_buf[0] = 0xFEu;
    snd_buf[1] = 0x07u;
    snd_buf[9] = 0xFFu;
    snd_len    = 10u;

    switch (data[2])
    {
        case 0x01u:
        {
            uint16_t pset = system_data.probe_set_temp[0];
            uint16_t pact = (Temperature.Thermocouple1 == TempErr) ? TEMP_NOP : (uint16_t)Temperature.Thermocouple1;

            snd_buf[2] = 0x01u;
            snd_buf[3] = (uint8_t)(pset % 1000u / 100u);
            snd_buf[4] = (uint8_t)(pset % 100u  / 10u);
            snd_buf[5] = (uint8_t)(pset % 10u);
            snd_buf[6] = (uint8_t)(pact % 1000u / 100u);
            snd_buf[7] = (uint8_t)(pact % 100u  / 10u);
            snd_buf[8] = (uint8_t)(pact % 10u);
            break;
        }

        case 0x02u:
        {
            uint16_t pset = system_data.probe_set_temp[1];
            uint16_t pact = (Temperature.Thermocouple2 == TempErr) ? TEMP_NOP : (uint16_t)Temperature.Thermocouple2;

            snd_buf[2] = 0x02u;
            snd_buf[3] = (uint8_t)(pset % 1000u / 100u);
            snd_buf[4] = (uint8_t)(pset % 100u  / 10u);
            snd_buf[5] = (uint8_t)(pset % 10u);
            snd_buf[6] = (uint8_t)(pact % 1000u / 100u);
            snd_buf[7] = (uint8_t)(pact % 100u  / 10u);
            snd_buf[8] = (uint8_t)(pact % 10u);
            break;
        }

        case 0x03u:
        {
            uint16_t pset = system_data.probe_set_temp[2];
            uint16_t pact = (Temperature.Thermocouple3 == TempErr) ? TEMP_NOP : (uint16_t)Temperature.Thermocouple3;

            snd_buf[2] = 0x03u;
            snd_buf[3] = (uint8_t)(pset % 1000u / 100u);
            snd_buf[4] = (uint8_t)(pset % 100u  / 10u);
            snd_buf[5] = (uint8_t)(pset % 10u);
            snd_buf[6] = (uint8_t)(pact % 1000u / 100u);
            snd_buf[7] = (uint8_t)(pact % 100u  / 10u);
            snd_buf[8] = (uint8_t)(pact % 10u);
            break;
        }

        default:
            /* 与你给的下面代码保持一致：不额外处理 */
            break;
    }
    break;
}

        /*----------------------------------------------------------
         * 0x09: Temperature unit conversion  (1=°F, 2=°C)
         *----------------------------------------------------------*/
        case 0x09u:
            switch (data[2])
            {
                case 0x01u: system_data.temperature_uints = UnitF; break;
                case 0x02u: system_data.temperature_uints = UnitC; break;
            }
            WifiSendStatus(0x09u);
            snd_len = 0u;
            break;

        /*----------------------------------------------------------
         * 0x0B: Full status query (37-byte response)
         *----------------------------------------------------------*/
        case 0x0Bu:
            WifiSendStatus(0x0Bu);
            snd_len = 0u;
            break;

        /*----------------------------------------------------------
         * 0x0C: Probe + RTD detail status (22-byte response)
         *----------------------------------------------------------*/
        case 0x0Cu:
        {
            uint16_t p1 = (Temperature.Thermocouple1 == (int)TempErr)
                              ? TEMP_NOP : (uint16_t)Temperature.Thermocouple1;
            uint16_t p2 = (Temperature.Thermocouple2 == (int)TempErr)
                              ? TEMP_NOP : (uint16_t)Temperature.Thermocouple2;
            uint16_t st = (uint16_t)system_data.InTempSet;
            uint16_t rt = (uint16_t)Temperature.InTtempCalDis;

            snd_buf[0]  = 0xFEu;
            snd_buf[1]  = 0x0Cu;
            snd_buf[2]  = 0u; snd_buf[3] = 0u; snd_buf[4] = 0u;   /* ProbeC set */
            snd_buf[5]  = (uint8_t)(p1 / 100u);
            snd_buf[6]  = (uint8_t)(p1 % 100u / 10u);
            snd_buf[7]  = (uint8_t)(p1 % 10u);
            snd_buf[8]  = (uint8_t)(p2 / 100u);
            snd_buf[9]  = (uint8_t)(p2 % 100u / 10u);
            snd_buf[10] = (uint8_t)(p2 % 10u);
            snd_buf[11] = 0u; snd_buf[12] = 0u; snd_buf[13] = 0u; /* Probe3 unused */
            snd_buf[14] = (uint8_t)(st / 100u);
            snd_buf[15] = (uint8_t)(st % 100u / 10u);
            snd_buf[16] = (uint8_t)(st % 10u);
            snd_buf[17] = (uint8_t)(rt / 100u);
            snd_buf[18] = (uint8_t)(rt % 100u / 10u);
            snd_buf[19] = (uint8_t)(rt % 10u);
            snd_buf[20] = (system_data.temperature_uints == UnitF) ? 1u : 2u;
            snd_buf[21] = 0xFFu;
            snd_len = 22u;
            break;
        }

        /*----------------------------------------------------------
         * 0x0D: All set temperatures query (9-byte response)
         *----------------------------------------------------------*/
        case 0x0Du:
        {
            uint16_t st = (uint16_t)system_data.InTempSet;
            snd_buf[0] = 0xFEu;
            snd_buf[1] = 0x0Du;
            snd_buf[2] = (uint8_t)(st / 100u);
            snd_buf[3] = (uint8_t)(st % 100u / 10u);
            snd_buf[4] = (uint8_t)(st % 10u);
            snd_buf[5] = 0u; snd_buf[6] = 0u; snd_buf[7] = 0u;    /* ProbeCSetValue=0 */
            snd_buf[8] = 0xFFu;
            snd_len = 9u;
            break;
        }

        /*----------------------------------------------------------
         * 0x0E: All actual temperatures query (19-byte response)
         *----------------------------------------------------------*/
        case 0x0Eu:
        {
            uint16_t p1 = (Temperature.Thermocouple1 == (int)TempErr)
                              ? TEMP_NOP : (uint16_t)Temperature.Thermocouple1;
            uint16_t p2 = (Temperature.Thermocouple2 == (int)TempErr)
                              ? TEMP_NOP : (uint16_t)Temperature.Thermocouple2;
            uint16_t p3 = (Temperature.Thermocouple3 == (int)TempErr)
                              ? TEMP_NOP : (uint16_t)Temperature.Thermocouple3;
            uint16_t rt = (uint16_t)Temperature.InTtempCalDis;

            snd_buf[0]  = 0xFEu;
            snd_buf[1]  = 0x0Eu;
            snd_buf[2]  = 0u; snd_buf[3] = 0u; /* run time (not tracked) */
            snd_buf[4]  = 0u; snd_buf[5] = 0u;
            snd_buf[6]  = (uint8_t)(rt / 100u);
            snd_buf[7]  = (uint8_t)(rt % 100u / 10u);
            snd_buf[8]  = (uint8_t)(rt % 10u);
            snd_buf[9]  = (uint8_t)(p1 / 100u);
            snd_buf[10] = (uint8_t)(p1 % 100u / 10u);
            snd_buf[11] = (uint8_t)(p1 % 10u);
            snd_buf[12] = (uint8_t)(p2 / 100u);
            snd_buf[13] = (uint8_t)(p2 % 100u / 10u);
            snd_buf[14] = (uint8_t)(p2 % 10u);
            snd_buf[15] = (uint8_t)(p3 / 100u);
            snd_buf[16] = (uint8_t)(p3 % 100u / 10u);
            snd_buf[17] = (uint8_t)(p3 % 10u);
            snd_buf[18] = 0xFFu;
            snd_len = 19u;
            break;
        }

        /*----------------------------------------------------------
         * 0x0F: System run time query (always 0 — not tracked)
         *----------------------------------------------------------*/
        case 0x0Fu:
            snd_buf[0] = 0xFEu;
            snd_buf[1] = 0x0Fu;
            snd_buf[2] = 0u; snd_buf[3] = 0u; snd_buf[4] = 0u; snd_buf[5] = 0u;
            snd_buf[6] = 0xFFu;
            snd_len = 7u;
            break;

        /*----------------------------------------------------------
         * 0x23: WiFi display status notification (no response)
         * 0x24: BLE display status notification  (no response)
         *----------------------------------------------------------*/
        case 0x23u:
        case 0x24u:
            snd_len = 0u;
            break;

        /*----------------------------------------------------------
         * 0x5F: Firmware version query (10-byte response)
         *       Matches TW11AW12 format including probe count
         *----------------------------------------------------------*/
        case 0x5Fu:
            snd_buf[0] = 0xFEu;
            snd_buf[1] = 0x5Fu;
            snd_buf[2] = (uint8_t)(WIFI_FW_VERSION / 100u);
            snd_buf[3] = (uint8_t)(WIFI_FW_VERSION % 100u / 10u);
            snd_buf[4] = (uint8_t)(WIFI_FW_VERSION % 10u);
            snd_buf[5] = 0x0Au;
            snd_buf[6] = 0x01u;
            snd_buf[7] = WIFI_PROBE_NUMBER;
            snd_buf[8] = 0x04u;
            snd_buf[9] = 0xFFu;
            snd_len = 10u;
            break;

        default:
            snd_len = 0u;
            break;
    }

    if (snd_len > 0u)
        _wifi_send(snd_buf, snd_len);
}

/*===========================================================================
 * _process_fefe_ota_frame()
 * Handle OTA firmware update commands per customer OTA protocol (OTA.docx).
 *
 * Frame structure (host → MCU):
 *   [0]     0xFE
 *   [1]     0xFE
 *   [2]     LEN      – payload length in bytes
 *   [3]     CRC8     – CRC-8 (poly=0x07, init=0x00) over payload
 *   [4..4+LEN-1]  PAYLOAD
 *   [4+LEN]  CRC16_H  – CRC16/AUG-CCITT over payload
 *   [5+LEN]  CRC16_L
 *
 * Supported function codes (first 2 bytes of payload):
 *   0x9001  Handshake / version check
 *   0x9002  Firmware data chunk (128 bytes, last chunk LEN < 0x84)
 *   0x9003  Transfer complete / exit bootloader
 *===========================================================================*/
static void _process_fefe_ota_frame(uint8_t *data, uint16_t rxLen)
{
    uint8_t  payload_len;
    uint8_t  *payload;
    uint16_t func_code;
    uint16_t crc16_rx;
    uint16_t crc16_calc;

    /* Minimum: FE FE LEN CRC8 [2-byte func code] CRC16_H CRC16_L = 8 bytes */
    if (rxLen < 8u) return;

    payload_len = data[2];
    payload     = &data[4];

    /* Check total frame fits in received data */
    if ((uint16_t)payload_len + 6u > rxLen) return;

    if (payload_len < 2u) return;
    func_code = ((uint16_t)payload[0] << 8) | (uint16_t)payload[1];

    /* Compute CRC16 over payload */
    crc16_rx   = ((uint16_t)data[4u + payload_len] << 8) | (uint16_t)data[5u + payload_len];
    crc16_calc = CRC16_AUG_CCITT(payload, (uint32_t)payload_len);

    /* CRC8 check:
     *   0x9002 data frame: CRC mismatch → respond E=0x01 so host retransmits same seq
     *   All other frames:  CRC mismatch → silently discard (host retries on timeout)
     */
    if (_crc8(payload, payload_len) != data[3])
    {
        if (func_code == 0x9002u && payload_len >= 4u)
        {
            uint8_t err[5];
            err[0] = 0x91u; err[1] = 0x02u;
            err[2] = payload[2]; err[3] = payload[3];
            err[4] = 0x01u;
            _send_fefe(err, 5u);
        }
        return;
    }

    switch (func_code)
    {
        /*------------------------------------------------------------------
         * 0x9001: Handshake / version check
         *
         * Request payload (LEN=9, per OTA.docx):
         *   [90][01][addr(1B)][FW_H][FW_L][size_3][size_2][size_1][size_0]
         *
         * Response payload (LEN=6):
         *   [91][01][addr][FW_H][FW_L][M]
         *   M=0x00 → start transfer,  M=0x01 → version match, skip
         *------------------------------------------------------------------*/
        case 0x9001u:
        {
            uint8_t  resp[6];
            uint16_t host_fw;

            if (payload_len < 9u || crc16_rx != crc16_calc) return;

            /* payload[2]=addr, payload[3]=FW_H, payload[4]=FW_L, payload[5-8]=size */
            host_fw = ((uint16_t)payload[3] << 8) | (uint16_t)payload[4];

            if (host_fw == (uint16_t)WIFI_FW_VERSION)
            {
                resp[5] = 0x01u;   /* Same version – no update needed */
            }
            else
            {
                resp[5] = 0x00u;   /* Different version – start OTA */
                OTA_State.g_ota_recv_sum      = 0u;
                OTA_State.g_ota_FW_Buffer_sum = 0u;
                OTA_State.SucessFlag          = 0u;
            }

            resp[0] = 0x91u;
            resp[1] = 0x01u;
            resp[2] = payload[2];   /* addr  echoed */
            resp[3] = payload[3];   /* FW_H  echoed */
            resp[4] = payload[4];   /* FW_L  echoed */
            _send_fefe(resp, 6u);
            break;
        }

        /*------------------------------------------------------------------
         * 0x9002: Firmware data chunk
         *
         * Request payload:
         *   [90][02][seq_H][seq_L][data...]
         *   LEN = 4 + N  where N <= 128
         *   N < 128 (LEN < 0x84) indicates the final chunk
         *
         * Response payload (LEN=5):
         *   [91][02][seq_H][seq_L][E]
         *   E=0x00 success,  E=0x01 CRC error (host retransmits same seq)
         *------------------------------------------------------------------*/
        case 0x9002u:
        {
            uint8_t resp[5];
            uint8_t chunk_len;
            uint8_t is_last;

            if (payload_len < 4u) return;

            resp[0] = 0x91u;
            resp[1] = 0x02u;
            resp[2] = payload[2];   /* seq_H echoed */
            resp[3] = payload[3];   /* seq_L echoed */

            if (crc16_rx != crc16_calc)
            {
                resp[4] = 0x01u;    /* CRC error – request retransmission */
                _send_fefe(resp, 5u);
                break;
            }

            chunk_len = payload_len - 4u;
            /* Last chunk: payload_len < 0x84 (data < 128B), OR chunk_len == 0 (zero-data end marker) */
            is_last   = (payload_len < 0x84u) ? 1u : 0u;

            if (chunk_len > 0u)
            {
                memcpy(FW_Buffer + OTA_State.g_ota_FW_Buffer_sum,
                       &payload[4],
                       chunk_len);
                OTA_State.g_ota_recv_sum      += (uint32_t)chunk_len;
                OTA_State.g_ota_FW_Buffer_sum += chunk_len;

                if (OTA_State.g_ota_FW_Buffer_sum == 2048u || is_last)
                {
                    iap_write_appbin(
                        FLASH_BAK_ADDR
                            + OTA_State.g_ota_recv_sum
                            - (uint32_t)OTA_State.g_ota_FW_Buffer_sum,
                        FW_Buffer,
                        OTA_State.g_ota_FW_Buffer_sum);
                    OTA_State.g_ota_FW_Buffer_sum = 0u;

                    if (is_last)
                        download_success();
                }
            }
            else
            {
                /* chunk_len == 0: zero-data end marker (handles file size = exact multiple of 128) */
                if (OTA_State.g_ota_FW_Buffer_sum > 0u)
                {
                    iap_write_appbin(
                        FLASH_BAK_ADDR
                            + OTA_State.g_ota_recv_sum
                            - (uint32_t)OTA_State.g_ota_FW_Buffer_sum,
                        FW_Buffer,
                        OTA_State.g_ota_FW_Buffer_sum);
                    OTA_State.g_ota_FW_Buffer_sum = 0u;
                }
                download_success();
            }

            resp[4] = 0x00u;    /* Success */
            _send_fefe(resp, 5u);
            break;
        }

        /*------------------------------------------------------------------
         * 0x9003: Transfer complete / exit bootloader
         *
         * Response payload (LEN=2):  [91][03]
         * MCU waits 500ms then soft-resets into bootloader.
         *------------------------------------------------------------------*/
        case 0x9003u:
        {
            uint8_t resp[2];
            if (crc16_rx != crc16_calc) return;
            resp[0] = 0x91u;
            resp[1] = 0x03u;
            _send_fefe(resp, 2u);
            HAL_Delay(500u);
            _soft_reset();
            break;
        }

        default:
            break;
    }
}

/*===========================================================================
 * WifiAppTask()
 * Main entry point — called every 10ms from the cooperative scheduler.
 *===========================================================================*/
void WifiAppTask(void)
{
    if (COM1.rxFlag == 0u) return;

    rx_work_len = COM1.rxLen;
    if (rx_work_len > WIFI_RX_BUF_SIZE)
        rx_work_len = WIFI_RX_BUF_SIZE;
    memcpy(rx_work_buf, COM1.rxBuf, rx_work_len);
    COM1.rxFlag = 0u;

    if (rx_work_len < 4u) return;

    if (rx_work_buf[0] == 0xFEu && rx_work_buf[1] == 0xFEu)
        _process_fefe_ota_frame(rx_work_buf, rx_work_len);  /* OTA.docx protocol */
    else if (rx_work_buf[0] == 0xFEu)
        _process_fe_frame(rx_work_buf, rx_work_len);        /* APP control protocol */
}
