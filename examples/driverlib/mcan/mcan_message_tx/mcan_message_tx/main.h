/*
 *  Copyright (C) 2025 Texas Instruments Incorporated
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *    Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 *    Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the
 *    distribution.
 *
 *    Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 *  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 *  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 *  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 *  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 *  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 *  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 *  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
/**
 * \file main.h
 * \brief MCAN Message TX Example - Main Application Header
 *
 * This header defines the generic application interface for the MCAN
 * message transmit example. The functions declared here are implemented
 * in device-specific source files (e.g., app_mcan.c).
 */

#ifndef MAIN_H
#define MAIN_H

#include <stdbool.h>
#include <stdint.h>

/**
 * \defgroup MCAN_MESSAGE_TX_APP MCAN Message TX Application APIs
 * \brief Generic application interface for MCAN message transmission
 *
 * These functions provide a device-independent interface for transmitting
 * CAN messages. Each function must be implemented in the device-specific
 * app_mcan.c file.
 * @{
 */

/**
 * \brief Initialize the MCAN application
 *
 * This function performs all necessary initialization for the MCAN
 * peripheral, including:
 * - System configuration initialization
 * - Interrupt configuration and enabling
 * - Waiting for MCAN to enter normal operation mode
 *
 * \return 0 on success, negative error code on failure
 *
 * \note This function must be called before any other App_McanTx_* functions.
 */
int32_t App_McanTx_Init(void);

/**
 * \brief Transmit the prepared message
 *
 * This function prepares the CAN message to be transmitted by setting up:
 * - Message ID (Standard 11-bit or Extended 29-bit)
 * - Data Length Code (DLC)
 * - Data bytes
 * This function writes the prepared message to the MCAN TX buffer
 * and triggers the transmission.
 *
 * \return 0 on success, negative error code on failure
 *
 * \note This function should be called after \ref App_McanTx_PrepareTxMsg().
 */
int32_t App_McanTx_TransmitMsg(void);

/**
 * \brief Wait for TX completion event (blocking)
 *
 * This function blocks execution until an MCAN interrupt indicates
 * that the message has been successfully transmitted.
 *
 * \return 0 on success, negative error code on failure
 *
 * After returning, the caller should verify transmission success
 * by checking the interrupt status.
 */
int32_t App_McanTx_WaitForTxComplete(void);

/**
 * \brief Delay between transmissions
 *
 * This function provides a delay between consecutive message
 * transmissions to avoid flooding the CAN bus.
 */
void App_McanTx_Delay(void);

/** @} */ /* End of MCAN_MESSAGE_TX_APP */

#endif /* MAIN_H */
