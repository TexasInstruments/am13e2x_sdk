/*
 * Copyright (c) 2025 Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * MotorVision Export Layer for AM13E2309 (Cortex-M33)
 *
 * This file provides packet reception and validation for the MotorVision
 * protocol. UART TX is delegated to MV_Uart_TransmitBlocking() (solution HAL
 * layer). The UART RX ISR lives in the solution's isr.c and calls
 * EXPORT_receivedData() directly.
 */

#include "export.h"
#include "export_package.h"
#include "comm_int.h"
#include <string.h>

/* Debug snapshot of the most recently received packet (watchpoint target). */
static volatile uint16_t lastRxPacket[EXPORT_RX_BUFFER_SIZE];
static volatile uint32_t rxPacketCount = 0;

/* CRC-8/SMBUS (polynomial 0x07, init 0x00, no reflection).
 * Computed over bytes 0-13 of every GUI→firmware packet; stored in byte 14. */
static uint8_t EXPORT_crc8(const uint16_t* data, uint16_t length)
{
    uint8_t  crc = 0U;
    uint16_t i, bit;
    for (i = 0U; i < length; i++)
    {
        crc ^= (uint8_t)(data[i] & 0xFFU);
        for (bit = 0U; bit < 8U; bit++)
        {
            crc = (crc & 0x80U) ? (uint8_t)((crc << 1U) ^ 0x07U) : (uint8_t)(crc << 1U);
        }
    }
    return crc;
}

//*****************************************************************************

void EXPORT_init(void)
{
    uint16_t rxIndex = 0;
    for (rxIndex = 0; rxIndex < EXPORT_RX_BUFFER_SIZE; rxIndex++)
    {
        lastRxPacket[rxIndex] = 0;
    }
    rxPacketCount = 0;
}

//*****************************************************************************

void EXPORT_transmitCharBlocking(uint16_t data)
{
    MV_CommInterface_transmitChar(data);
}

void EXPORT_transmitStringLengthBlocking(char* str, uint16_t strLength)
{
    /* Intentional no-op: string transmission is not used by the MotorVision protocol. */
    (void)str;
    (void)strLength;
}

void EXPORT_receivedData(uint16_t* receivedData, uint16_t receivedDataLength)
{
    if (receivedDataLength < EXPORT_RX_BUFFER_SIZE)
    {
        return;
    }

    uint16_t cmdByte = receivedData[1];

    /* Verify frame integrity: START/END markers plus CRC-8 over bytes 0-13
     * (GUI inserts the CRC in byte 14; END_BYTE remains at byte 15). */
    bool frame_ok = (receivedData[0] == PACKET_START_BYTE) && (receivedData[15] == PACKET_END_BYTE);
    bool crc_ok   = (EXPORT_crc8(receivedData, 14U) == (uint8_t)(receivedData[14] & 0xFFU));

    if (!frame_ok || !crc_ok)
    {
        EXPORTPACKAGE_takeActionOnMessage(cmdByte, &receivedData[2], true);
    }
    else
    {
        EXPORTPACKAGE_takeActionOnMessage(cmdByte, &receivedData[2], false);
    }
}

uint32_t EXPORT_getRxPacketCount(void)
{
    return rxPacketCount;
}

void EXPORT_resetRxBuffer(void)
{
    uint16_t rxIndex = 0;
    for (rxIndex = 0; rxIndex < EXPORT_RX_BUFFER_SIZE; rxIndex++)
    {
        lastRxPacket[rxIndex] = 0;
    }
    rxPacketCount = 0;
}

void EXPORT_rxCallback(uint16_t* data, uint16_t length)
{
    /* The HAL is now responsible for reading the data and calling this
     * callback with the populated buffer. */

    /* Save for debugging (watchpoint: lastRxPacket) */
    memcpy((void*)lastRxPacket, (const void*)data, length * sizeof(uint16_t));
    rxPacketCount++;

    /* Invoke callback with complete packet */
    EXPORT_receivedData(data, length);
}
