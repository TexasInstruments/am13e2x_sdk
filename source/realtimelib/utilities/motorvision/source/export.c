/*
 * Copyright (C) 2025 Texas Instruments Incorporated
 *
 * MotorVision Export Layer for AM13E2309 (Cortex-M33)
 *
 * This file provides packet reception and validation for the MotorVision
 * protocol. UART TX is delegated to MV_Uart_TransmitBlocking() (solution HAL
 * layer). The UART RX ISR lives in the solution's isr.c and calls
 * EXPORT_receivedData() directly.
 */

#include "export.h"
#include "export_package.h"
#include "motorvision_uart_hal.h"
#include <string.h>

/* ========================================================================== */
/*                           Global Variables                                 */
/* ========================================================================== */

/* RX buffer for assembling 16-byte packets */
static uint16_t rxBuffer[EXPORT_RX_BUFFER_SIZE];

static volatile uint16_t lastRxPacket[EXPORT_RX_BUFFER_SIZE];
static volatile uint32_t rxPacketCount = 0;

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

void EXPORT_init(void* uartInst)
{
    /* Initialize the UART HAL with the injected instance */
    MV_Uart_Init(uartInst);

    /* Reset RX buffer state */
    memset((void*)rxBuffer, 0, sizeof(rxBuffer));
    memset((void*)lastRxPacket, 0, sizeof(lastRxPacket));
    rxPacketCount = 0;
}

void EXPORT_transmitCharBlocking(uint16_t data)
{
    char    byte = (char)(data & 0xFFU);
    int32_t result;

    /* Retry at the application layer until the byte is accepted.
     * The HAL (MV_Uart_Transmit) is non-blocking and returns -2 when the
     * TX FIFO is full. Spinning here keeps the blocking contract at the
     * correct layer (application) rather than inside the HAL. */
    do
    {
        result = MV_Uart_Transmit(&byte, 1U);
    } while (result == -2);
}

void EXPORT_transmitStringLengthBlocking(const char* data, uint16_t length)
{
    uint16_t sent = 0U;
    int32_t  result;

    /* Send all bytes, retrying each byte individually if the FIFO is full. */
    while (sent < length)
    {
        result = MV_Uart_Transmit(&data[sent], 1U);
        if (result == 0)
        {
            sent++;
        }
        /* result == -2: FIFO full, retry same byte next iteration */
        /* result == -1: HAL not initialised — break to avoid infinite loop */
        if (result == -1)
        {
            break;
        }
    }
}

void EXPORT_receivedData(uint16_t* receivedData, uint16_t receivedDataLength)
{
    bool error = false;

    /* Validate packet length */
    if (receivedDataLength != PACKET_SIZE)
    {
        error = true;
    }

    /* Validate start byte */
    if (receivedData[0] != PACKET_START_BYTE)
    {
        error = true;
    }

    /* Validate end byte */
    if (receivedData[PACKET_SIZE - 1] != PACKET_END_BYTE)
    {
        error = true;
    }

    /* Extract command byte (index 1) */
    uint16_t cmdByte = receivedData[1];

    /* Pass pointer to payload data starting at index 2 (skip START and CMD bytes) */
    EXPORTPACKAGE_takeActionOnMessage(cmdByte, &receivedData[2], error);
}

void EXPORT_checkReceivedData(void)
{
    /* Polling RX not used — RX is interrupt-driven via isr.c */
}

uint16_t EXPORT_getRxBufferIndex(void)
{
    return (uint16_t)rxPacketCount;
}

void EXPORT_resetRxBuffer(void)
{
    memset((void*)rxBuffer, 0, sizeof(rxBuffer));
    memset((void*)lastRxPacket, 0, sizeof(lastRxPacket));
    rxPacketCount = 0;
}

void EXPORT_rxCallback(uint16_t* data, uint16_t length)
{
    uint16_t i;

    /* Save for debugging (watchpoint: lastRxPacket) */
    for (i = 0U; i < length && i < EXPORT_RX_BUFFER_SIZE; i++)
    {
        rxBuffer[i]     = data[i];
        lastRxPacket[i] = data[i];
    }
    rxPacketCount++;

    /* Invoke packet handler */
    EXPORT_receivedData(rxBuffer, EXPORT_RX_BUFFER_SIZE);
}
