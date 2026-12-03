/*
 *  Copyright (C) 2026 Texas Instruments Incorporated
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
 * \defgroup UTILS_DELAY Delay API
 * \ingroup UTILS
 *
 * This module provides millisecond, microsecond, and CPU-cycle delay functions
 * that work in both FreeRTOS and bare-metal environments.
 *
 * Notes,
 * - Zero delay returns immediately without blocking.
 *
 * @{
 */

#ifndef UTILS_DELAY_H
#define UTILS_DELAY_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"

/* ========================================================================== */
/*                             Public Functions                               */
/* ========================================================================== */

/**
 * \brief Delay for the specified number of milliseconds
 *
 * FreeRTOS,
 * - Uses \c vTaskDelay() to yield to the scheduler for the delay period.
 * - In case of freertos, the delay resolution is +/- 1 tick period (typically 1 ms).
 *   For example, a 100 ms delay can actually be anywhere between 99 ms and 101 ms.
 *
 * Bare-Metal,
 * - Uses a busy-wait loop with CPU cycle counter.
 * - On baremetal systems, CPU cycle counters are typically 32-bit, which limits the
 *   maximum achievable delay duration. The exact limit depends on the CPU clock frequency.
 *   For example, a 600 MHz CPU can support delays up to approximately 7 seconds.
 *
 * \param[in] ms Number of milliseconds to delay
 */
void Utils_Delay_Ms(uint32_t ms);

/**
 * \brief Delay for the specified number of microseconds
 *
 * Uses a busy-wait loop with CPU cycle counter for microsecond precision.
 *
 * Since this API uses a busy-wait loop even in case of FreeRTOS, use this
 * only for very short delays (< 1 ms). Use \ref Utils_Delay_Ms() for longer delays.
 *
 * \param[in] us Number of microseconds to delay
 */
void Utils_Delay_Us(uint32_t us);

/**
 * \brief Delay for the specified number of CPU cycles
 *
 * Uses a busy-wait loop with the CPU cycle counter.
 *
 * \param[in] cycles Number of CPU cycles to delay
 */
void Utils_Delay_Cycles(uint32_t cycles);

#ifdef __cplusplus
}
#endif

#endif /* UTILS_DELAY_H */

/** @} */
