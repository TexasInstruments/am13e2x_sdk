/*
 * Copyright (c) 2026, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * * Redistributions of source code must retain the above copyright notice,
 *   this list of conditions and the following disclaimer.
 *
 * * Redistributions in binary form must reproduce the above copyright notice,
 *   this list of conditions and the following disclaimer in the documentation
 *   and/or other materials provided with the distribution.
 *
 * * Neither the name of Texas Instruments Incorporated nor the names of
 *   its contributors may be used to endorse or promote products derived
 *   from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef ARCH_SYS_ARCH_TYPES_H
#define ARCH_SYS_ARCH_TYPES_H

#include <FreeRTOS.h>
#include <queue.h>
#include <semphr.h>
#include <task.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ================================================================
 * TIER CONSTANTS (for application reference)
 * ================================================================ */

/* Thread stack tiers (words) */

/* Thread stack tier: 512 words */
#define SYS_ARCH_THREAD_TIER_512_WORDS  512U
/* Thread stack tier: 1024 words */
#define SYS_ARCH_THREAD_TIER_1024_WORDS 1024U
/* Thread stack tier: 2048 words */
#define SYS_ARCH_THREAD_TIER_2048_WORDS 2048U
/* Thread stack tier: 4096 words */
#define SYS_ARCH_THREAD_TIER_4096_WORDS 4096U
/* Thread stack tier: 8192 words */
#define SYS_ARCH_THREAD_TIER_8192_WORDS 8192U

/* Mailbox capacity tiers (items) */

/* Mailbox tier: 8 items */
#define SYS_ARCH_MBOX_TIER_8_ITEMS   8U
/* Mailbox tier: 16 items */
#define SYS_ARCH_MBOX_TIER_16_ITEMS  16U
/* Mailbox tier: 32 items */
#define SYS_ARCH_MBOX_TIER_32_ITEMS  32U
/* Mailbox tier: 64 items */
#define SYS_ARCH_MBOX_TIER_64_ITEMS  64U
/* Mailbox tier: 128 items */
#define SYS_ARCH_MBOX_TIER_128_ITEMS 128U

/* Number of thread stack tiers */
#define SYS_ARCH_THREAD_TIER_TYPE_COUNT 5U
/* Number of mailbox capacity tiers */
#define SYS_ARCH_MBOX_TIER_TYPE_COUNT   5U

/* Invalid tier sentinel (UINT8_MAX = 255, well above max tier index of 4) */
#define SYS_ARCH_INVALID_TIER UINT8_MAX

/* Pool names (must match sys_arch.c) - use bare identifiers directly in code.
 * The application declares pools using LWIP_MEMPOOL_DECLARE(pool_name, ...)
 * with the same bare identifier names. No #define needed.
 *
 * Pool naming convention: SYS_ARCH_<POOL>[_<SIZE>_<UNIT>]
 * Example: SYS_ARCH_MBOX_STORE_8_ITEMS, SYS_ARCH_STACK_512_WORDS
 */

#ifdef __cplusplus
}
#endif

#endif /* ARCH_SYS_ARCH_TYPES_H */
