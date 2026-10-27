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

#ifndef APP_MCAN_H
#define APP_MCAN_H

/* ========================================================================== */
/*                 Include Files                                              */
/* ========================================================================== */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* ========================================================================== */
/*                 Definitions                                                */
/* ========================================================================== */

/* API Return Values */
#define APP_API_PASS  (0)
#define APP_API_ERROR (-1)

/* ========================================================================== */
/*                 Function Declarations                                      */
/* ========================================================================== */

/**
 * @brief Initializes the MCAN application module
 *
 * Resets the RX complete and error flags to their initial state.
 * This function should be called once at startup before using other
 * MCAN application functions.
 */
void App_Mcan_Init(void);

/**
 * @brief Prepares and transmits a CAN FD frame with the specified data
 *
 * Initializes and configures a CAN FD transmit frame for the TX FIFO with the
 * provided data payload. The frame is configured for CAN FD transmission with
 * bit rate switching enabled, written to the MCAN Message RAM TX FIFO, and
 * transmission is initiated.
 *
 * @param[in] dataPtr   Pointer to the data buffer containing the payload to transmit.
 *                      Must not be NULL.
 * @param[in] lenBytes  Number of bytes to copy from the data buffer. Must be > 0.
 *                      Maximum of 8 bytes will be copied.
 *
 * @return Status of the operation
 * @retval APP_API_PASS  Frame successfully prepared and transmission initiated
 * @retval APP_API_ERROR Invalid parameters (NULL pointer or zero length)
 */
int32_t App_Mcan_SendCanTxFrame(const uint8_t *dataPtr, size_t lenBytes);

/**
 * @brief Retrieves received CAN frame data from the RX FIFO0
 *
 * Copies the received CAN frame data to the provided buffer.
 *
 * @param[out] dataPtr   Pointer to buffer where received data will be copied.
 *                       Must not be NULL.
 * @param[in]  lenBytes  Size of the destination buffer in bytes.
 *                       Must be >= APP_MCAN_MAX_PAYLOAD_LEN.
 *
 * @return Status of the operation
 * @retval APP_API_PASS  Data successfully retrieved from RX FIFO0
 * @retval APP_API_ERROR Invalid parameters (NULL pointer or insufficient buffer size)
 *
 * @see App_Mcan_IsNewRxFrame()
 */
int32_t App_Mcan_GetRxFrameData(uint8_t *dataPtr, size_t lenBytes);

/**
 * @brief Checks if a new CAN frame has been received in RX FIFO0 or if an error occurred
 *
 * Returns the current state of reception flags set by the MCAN interrupt handler.
 * Use this function to poll for new received frames or transmission/reception errors.
 *
 * @param[out] isNewRxFrame  Pointer to bool that will be set to true if a new
 *                           frame was received successfully in RX FIFO0. Must not be NULL.
 * @param[out] isRxError     Pointer to bool that will be set to true if an error
 *                           occurred during TX/RX operations. Must not be NULL.
 *
 * @return Status of the operation
 * @retval APP_API_PASS  Status flags retrieved successfully
 * @retval APP_API_ERROR Invalid parameters (NULL pointers)
 *
 * @see App_Mcan_GetRxFrameData()
 */
int32_t App_Mcan_IsNewRxFrame(bool *isNewRxFramePtr, bool *isRxErrorPtr);

#endif
