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

#ifndef PDI_H
#define PDI_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*               Public Definitions and Macros                               */
/* ========================================================================== */

/** \brief GPIO port for the pass (green) status LED */
#define ESC_PDI_TEST_LED_PASS_PORT (GPIO_GRP_LED_PORT)
/** \brief GPIO pin for the pass (green) status LED */
#define ESC_PDI_TEST_LED_PASS_PIN  (GPIO_GRP_LED_LED_GREEN_PIN)
/** \brief GPIO port for the fail (red) status LED */
#define ESC_PDI_TEST_LED_FAIL_PORT (GPIO_GRP_LED_PORT)
/** \brief GPIO pin for the fail (red) status LED */
#define ESC_PDI_TEST_LED_FAIL_PIN  (GPIO_GRP_LED_LED_RED_PIN)

/** \brief ESC PDI Control ASYNC value */
#define ESC_PDI_CONTROL_ASYNC16 (0x8U)

/** \brief ESC PDI RAM start address offset */
#define ESC_PDI_RAM_START_ADDRESS_OFFSET (0x1000U)
/** \brief ESC PDI RAM end address offset */
#define ESC_PDI_RAM_END_ADDRESS_OFFSET   (0x4FFFU)

/** \brief Block test length in bytes */
#define ESC_TEST_BLOCK_LENGTH (40U)

/** \brief Read/write block test passed */
#define ESC_BLOCK_TEST_PASS (0U)
/** \brief Read/write block test failed */
#define ESC_BLOCK_TEST_FAIL (0xFFFFU)

/**
 * \anchor ESC_pdi_test_status
 * \name PDI Test Status Codes
 * @{
 */

/** \brief PDI test succeeded */
#define ESC_PDI_TEST_SUCCESS          (0U)
/** \brief PDI test failed: incorrect PDI control type configured */
#define ESC_PDI_TEST_FAIL_PDI_CONTROL (1U)
/** \brief PDI test failed: DWord read/write mismatch */
#define ESC_PDI_TEST_FAIL_DWORD       (2U)
/** \brief PDI test failed: Word read/write mismatch */
#define ESC_PDI_TEST_FAIL_WORD        (3U)
/** \brief PDI test failed: Byte read/write mismatch */
#define ESC_PDI_TEST_FAIL_BYTE        (4U)
/** \brief PDI test failed: even length block read/write mismatch */
#define ESC_PDI_TEST_FAIL_BLOCK       (5U)
/** \brief PDI test failed: odd length block read/write mismatch */
#define ESC_PDI_TEST_FAIL_BLOCK_ODD   (6U)

/** @} */

/* ========================================================================== */
/*                         Public Functions                                  */
/* ========================================================================== */

/**
 * \brief Setup and run tests on the PDI Interface
 *
 * Reads the PDI control registers, initializes an array of ESC registers to
 * monitor, and performs read/write tests on ESC PDI RAM using the ESC Hooks
 * APIs.
 *
 * \return ESC_PDI_TEST_SUCCESS on success, or one of the other
 *         \ref ESC_pdi_test_status codes on failure
 */
uint16_t ESC_SetupPDITestInterface(void);

/**
 * \brief Signal pass status on the user LEDs
 */
void ESC_SignalPass(void);

/**
 * \brief Signal fail status on the user LEDs
 */
void ESC_SignalFail(void);

#ifdef __cplusplus
}
#endif

#endif /* PDI_H */
