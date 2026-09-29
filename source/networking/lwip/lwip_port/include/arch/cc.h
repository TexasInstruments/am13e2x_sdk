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
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef CC_H
#define CC_H

/*
 * 1. Core Toolchain Dependencies & Library Routines
 */
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

/* 2. Hardware-Specific Data Type Definitions */
/* Disable lwIP stdint.h inclusion (use SDK types instead) */
#ifndef LWIP_NO_STDINT_H
#define LWIP_NO_STDINT_H 1U
#endif

/* Enable 64-bit integer support if available */
#if !defined(LWIP_HAVE_INT64) && defined(UINT64_MAX)
#define LWIP_HAVE_INT64 1U
#endif

/* Unsigned 8-bit integer type */
typedef unsigned char  u8_t;
/* Signed 8-bit integer type */
typedef signed char    s8_t;
/* Unsigned 16-bit integer type */
typedef unsigned short u16_t;
/* Signed 16-bit integer type */
typedef signed short   s16_t;
/* Unsigned 32-bit integer type */
typedef uint32_t       u32_t;
/* Signed 32-bit integer type */
typedef int32_t        s32_t;

#ifndef LWIP_RAND
/* Random number generator macro */
#define LWIP_RAND() ((u32_t)rand())
#endif

/* 64-Bit Integer Support Verification */
#if !defined(LWIP_HAVE_INT64) && defined(UINT64_MAX)
#define LWIP_HAVE_INT64 1U
#endif

#if LWIP_HAVE_INT64
/* Unsigned 64-bit integer type */
typedef uint64_t u64_t;
/* Signed 64-bit integer type */
typedef int64_t  s64_t;
#endif

/* Pointer-sized integer type for memory addresses */
typedef uintptr_t mem_ptr_t;

/* Printf Format Macros */

/* Format for 8-bit hex: "02x" */
#ifndef X8_F
#define X8_F "02" PRIx8
#endif

/* Format for uint16_t: "hu" */
#ifndef U16_F
#define U16_F PRIu16
#endif

/* Format for int16_t: "hd" */
#ifndef S16_F
#define S16_F PRId16
#endif

/* Format for 16-bit hex: "hx" */
#ifndef X16_F
#define X16_F PRIx16
#endif

/* Format for uint32_t: "lu" */
#ifndef U32_F
#define U32_F PRIu32
#endif

/* Format for int32_t: "ld" */
#ifndef S32_F
#define S32_F PRId32
#endif

/* Format for 32-bit hex: "lx" */
#ifndef X32_F
#define X32_F PRIx32
#endif

/* Format for size_t: "zu" */
#ifndef SZT_F
#define SZT_F "zu"
#endif

#endif /* CC_H */
