/*
 * Copyright (C) 2025 Texas Instruments Incorporated
 *
 * MotorVision Export Layer for AM13E2309 (Cortex-M33)
 *
 * This file provides packet reception and validation primitives
 * for the MotorVision protocol. UART TX is handled by the solution-layer
 * motorvision_uart_hal.c. The UART RX ISR lives in the solution's isr.c
 * and calls EXPORT_rxCallback() to feed received bytes into this layer.
 */

#ifndef EXPORT_H
#define EXPORT_H

#include <stdint.h>
#include <stdbool.h>

/* ========================================================================== */
/*                           Macro Definitions                                */
/* ========================================================================== */

/* RX buffer size for packet reception (16 bytes per packet) */
#define EXPORT_RX_BUFFER_SIZE 16

/* ========================================================================== */
/*                         Function Prototypes                                */
/* ========================================================================== */

/**
 * @brief Initialize the export layer.
 *
 * Initializes the UART HAL with the given instance and resets the RX buffer.
 * Must be called once during system initialization before enabling interrupts.
 *
 * @param uartInst Opaque pointer to the UART peripheral registers.
 *                 Cast to UART_Regs* by the solution-layer motorvision_uart_hal.c.
 *                 (e.g. APP_UART_0_INST from ti_sdk_dl_config.h)
 */
void EXPORT_init(void* uartInst);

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
void EXPORT_transmitStringLengthBlocking(const char* data, uint16_t length);

/**
 * @brief Check for received data and process complete packets.
 *
 * Stub — RX is interrupt-driven via isr.c calling EXPORT_rxCallback().
 */
void EXPORT_checkReceivedData(void);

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
 * @brief Get the total number of received packets (for debugging).
 *
 * @return Packet reception count since last reset
 */
uint16_t EXPORT_getRxBufferIndex(void);

/**
 * @brief Reset the RX buffer and packet counter (for error recovery).
 */
void EXPORT_resetRxBuffer(void);

#endif /* EXPORT_H */
