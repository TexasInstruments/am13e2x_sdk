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
 * This file provides packet reception and validation primitives
 * for the MotorVision protocol. UART TX is handled by the solution-layer
 * motorvision_uart_hal.c. The UART RX ISR lives in the solution's isr.c
 * and calls EXPORT_rxCallback() to feed received bytes into this layer.
 */

#ifndef EXPORT_H
#define EXPORT_H

#include <stdbool.h>
#include <stdint.h>

/* RX packet size — must match the HAL buffer and the GUI protocol frame length */
#ifndef EXPORT_RX_BUFFER_SIZE
#define EXPORT_RX_BUFFER_SIZE 16
#endif

/* ========================================================================== */
/*                         Function Prototypes                                */
/* ========================================================================== */

/**
 * @brief Initialize the export layer.
 *
 * Resets the RX buffer and packet counter.
 * Must be called once during system initialization before enabling interrupts.
 */
void EXPORT_init(void);

/**
 * @brief Transmit a single character via UART (blocking at application layer).
 *
 * Calls MV_Uart_Transmit() (non-blocking HAL) in a retry loop until the byte
 * is accepted by the TX FIFO. Blocking is intentional at this application
 * layer to guarantee complete packet framing for the MotorVision protocol.
 *
 * @param data Character to transmit (lower 8 bits used)
 */
void EXPORT_transmitCharBlocking(uint16_t data);

/**
 * @brief Transmit a string of specified length via UART (blocking at application layer).
 *
 * Calls MV_Uart_Transmit() (non-blocking HAL) byte-by-byte, retrying each
 * byte until it is accepted. Stops early if the HAL is not initialised
 * (MV_Uart_Init() was never called).
 *
 * @param data   Pointer to character array
 * @param length Number of characters to transmit
 */
void EXPORT_transmitStringLengthBlocking(char* str, uint16_t strLength); /* no-op stub — not used by this protocol */

/**
 * @brief Callback function invoked when a complete packet is received.
 *
 * Validates packet framing (start/end bytes) and dispatches to the command
 * handler. Called internally by EXPORT_rxCallback().
 *
 * @param receivedData       Pointer to 16-byte packet buffer
 * @param receivedDataLength Length of received data (always 16)
 */
void EXPORT_receivedData(uint16_t* receivedData, uint16_t receivedDataLength);

/**
 * @brief Callback invoked by the solution UART RX ISR when a complete packet arrives.
 *
 * The ISR in isr.c reads EXPORT_RX_BUFFER_SIZE bytes from the UART FIFO and
 * passes them here. This function validates the packet and dispatches to
 * EXPORTPACKAGE_takeActionOnMessage().
 *
 * @param data   Pointer to received byte array (EXPORT_RX_BUFFER_SIZE bytes)
 * @param length Number of bytes received (must equal EXPORT_RX_BUFFER_SIZE)
 */

void EXPORT_rxCallback(uint16_t* data, uint16_t length);

/**
 * @brief Get the total number of received packets (for debugging)
 *
 * @return Count of complete 16-byte packets received since last reset
 */
uint32_t EXPORT_getRxPacketCount(void);

/**
 * @brief Reset the RX buffer (for error recovery)
 */
void EXPORT_resetRxBuffer(void);
#endif  // EXPORT_H
