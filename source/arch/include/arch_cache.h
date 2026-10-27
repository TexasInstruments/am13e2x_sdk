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
 * \defgroup ARCH_CACHE CPU Architecture Cache API
 * \ingroup ARCH
 *
 * This includes APIs for various data cache maintenance operations such as invalidation and writeback(cleaning).
 *
 * \note These APIs are intended for data cache management only.
 *       Instruction cache management is typically not required in most applications, if necessary use CPU specific API.
 *
 * **CPU architecture specific notes,**
 *
 * - **C29**,
 *   - Not Supported, All APIs will return gracefully without doing anything.
 *
 * - **R52**,
 *   - All APIs should be used only from a privileged mode.
 *     This is due to access restrictions in User mode to read/modify various system registers.
 *   - The write behavior for the data cache is always write-through whatever the region attribute is write-back or
 *     write-through
 *
 * - **M33**,
 *   - Not Supported, All APIs will return gracefully without doing anything.
 * @{
 */

#ifndef ARCH_CACHE_H
#define ARCH_CACHE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/**
 * \brief  Cache line size for alignment of buffers in bytes.
 *
 * \note Actual CPU cache line can be smaller than this value,
 *       this define is a utility macro to keep application portable across different CPU's.
 *       Refer CPU specific define (ARCH_<cpu>_CACHE_LINE_SIZE_BYTES) for actual cache line size.
 */
#define ARCH_CACHE_CACHELINE_ALIGNMENT_BYTES (64U)

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Writeback (clean) data cache lines for the specified address range.
 *
 * \param[in] addrPtr   Start address of the memory region. Recommended to be cache line aligned.
 * \param[in] sizeBytes Size of the memory region in bytes. Recommended to be a multiple of the cache line size.
 */
void Arch_Cache_Wb(const void *addrPtr, uint32_t sizeBytes);

/**
 * \brief Invalidate data cache lines for the specified address range.
 *
 * \param[in] addrPtr   Start address of the memory region. Recommended to be cache line aligned.
 * \param[in] sizeBytes Size of the memory region in bytes. Recommended to be a multiple of the cache line size.
 */
void Arch_Cache_Inv(const void *addrPtr, uint32_t sizeBytes);

/**
 * \brief Writeback (clean) and invalidate data cache lines for the specified address range.
 *
 * \param[in] addrPtr   Start address of the memory region. Recommended to be cache line aligned.
 * \param[in] sizeBytes Size of the memory region in bytes. Recommended to be a multiple of the cache line size.
 */
void Arch_Cache_WbInv(const void *addrPtr, uint32_t sizeBytes);

#ifdef __cplusplus
}
#endif

#endif /* ARCH_CACHE_H */

/** @} */
