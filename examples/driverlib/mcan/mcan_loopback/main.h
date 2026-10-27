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

#ifndef MAIN_H
#define MAIN_H

#include <Std_Types.h>

/* ========================================================================== */
/*                 Common Test Definitions                                    */
/* ========================================================================== */

#define APP_API_PASS  (0U)
#define APP_API_ERROR (1U)

/* ========================================================================== */
/*                 Common Test Structures                                     */
/* ========================================================================== */

/* ========================================================================== */
/*                 Common Test Buffers                                        */
/* ========================================================================== */

/* ========================================================================== */
/*                 Common Function Prototypes                                 */
/* ========================================================================== */

/**
 * @brief Prepares a CAN FD transmit frame with the specified data
 *
 * Initializes and configures a CAN FD transmit frame buffer element with the
 * provided data payload. The frame is configured for CAN FD transmission with
 * bit rate switching enabled and written to the MCAN Message RAM.
 *
 * @param[in] data      Pointer to the data buffer containing the payload to transmit.
 *                      Must not be NULL.
 * @param[in] lenBytes  Number of bytes to copy from the data buffer. Must be > 0.
 *                      Maximum of 4 bytes will be copied.
 *
 * @return Status of the operation
 * @retval APP_API_PASS  Frame successfully prepared and written to Message RAM
 * @retval APP_API_ERROR Invalid parameters (NULL pointer or zero length)
 *
 * @note Call App_Mcan_SendCanTxFrame() after this function to initiate transmission
 *
 * @see App_Mcan_SendCanTxFrame()
 */
int32_t App_Mcan_ReadyCanTxFrame(uint8_t *data, size_t lenBytes);

/**
 * @brief Initiates transmission of the prepared CAN FD frame
 *
 * Adds a transmission request for the previously prepared CAN frame in the
 * TX buffer. This function should be called after App_Mcan_ReadyCanTxFrame()
 * to trigger the actual transmission.
 *
 * @return Status of the operation
 * @retval APP_API_PASS  Transmission request added successfully
 *
 * @pre App_Mcan_ReadyCanTxFrame() must be called first to prepare the frame
 *
 * @see App_Mcan_ReadyCanTxFrame()
 */
int32_t App_Mcan_SendCanTxFrame(void);

/**
 * @brief Retrieves received CAN frame data from the RX buffer
 *
 * Reads the received CAN frame from MCAN Message RAM and copies the data
 * payload to the provided buffer. Clears the new data status flag after reading.
 *
 * @param[out] data      Pointer to buffer where received data will be copied.
 *                       Must not be NULL.
 * @param[in]  lenBytes  Size of the destination buffer in bytes.
 *                       Must be >= 4 bytes.
 *
 * @return Status of the operation
 * @retval APP_API_PASS  Data successfully retrieved from RX buffer
 * @retval APP_API_ERROR Invalid parameters (NULL pointer or insufficient buffer size)
 *
 * @see App_Mcan_IsNewRxFrame()
 */
int32_t App_Mcan_GetRxFrameData(uint8_t *data, size_t lenBytes);

/**
 * @brief Checks if a new CAN frame has been received or if an error occurred
 *
 * Returns the current state of reception flags set by the MCAN interrupt handler.
 * Use this function to poll for new received frames or transmission/reception errors.
 *
 * @param[out] isNewRxFrame  Pointer to bool that will be set to true if a new
 *                           frame was received successfully. Must not be NULL.
 * @param[out] isRxError     Pointer to bool that will be set to true if an error
 *                           occurred during TX/RX operations. Must not be NULL.
 *
 * @return Status of the operation
 * @retval APP_API_PASS  Status flags retrieved successfully
 * @retval APP_API_ERROR Invalid parameters (NULL pointers)
 *
 * @see App_Mcan_GetRxFrameData()
 */
int32_t App_Mcan_IsNewRxFrame(bool *isNewRxFrame, bool *isRxError);

#endif
