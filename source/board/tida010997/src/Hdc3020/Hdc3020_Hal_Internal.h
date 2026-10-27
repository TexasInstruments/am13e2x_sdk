/*
 * Copyright (c) 2026, Texas Instruments Incorporated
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

/*!****************************************************************************
 *  \internal
 *  @file       Hdc3020_Hal_Internal.h
 *  @brief      HDC3020 HAL Internal Definitions
 *
 *  Internal definitions for HDC3020.
 *
 *  <hr>
 ******************************************************************************/

#ifndef HDC3020_HAL_INTERNAL_H
#define HDC3020_HAL_INTERNAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Hdc3020_Hal.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* HDC3020 Command Codes */
#define HDC3020_CMD_SOFT_RESET     (0x30A2U)
#define HDC3020_CMD_READ_BOTH      (0xE000U)
#define HDC3020_CMD_READ_RH_ONLY   (0xE001U)
#define HDC3020_CMD_EXIT_AUTO_MODE (0x3093U)

/* CRC-8 parameters */
#define HDC3020_CRC_POLYNOMIAL (0x31U)
#define HDC3020_CRC_INIT       (0xFFU)

/* Data sizes */
#define HDC3020_DATA_SIZE_BOTH_BYTES   (6U)
#define HDC3020_DATA_SIZE_SINGLE_BYTES (3U)
#define HDC3020_CMD_SIZE_BYTES         (2U)

/* Invalid data markers for error-check */
#define HDC3020_INVALID_TEMP_RAW (0x0000U)
#define HDC3020_INVALID_RH_RAW   (0xFFFFU)

#ifdef __cplusplus
}
#endif

#endif /* HDC3020_HAL_INTERNAL_H */
