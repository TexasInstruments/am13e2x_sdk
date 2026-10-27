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
 * \defgroup ARCH_M33 M33 Architecture API
 * \ingroup ARCH
 *
 * @{
 */
#ifndef ARCH_M33_H
#define ARCH_M33_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/** \brief MemManage Fault Handler
 *
 * User needs to register this MemManage fault handler as the interrupt handler for `MemoryManagement_IRQn`.
 *
 * This handler supports user callbacks to handle data access violations and instruction access violations.
 *
 * The user callback functions are:
 * - \ref Arch_M33_DataAccessViolationUserCallback for data access violations
 * - \ref Arch_M33_InstructionAccessViolationUserCallback for instruction access violations
 *
 * This handler based on the return value from the user callback functions decides whether to return to the
 * faulting instruction itself or to the next instruction.
 *
 * The advantages of using this handler are:
 * - Application can decide to skip the faulting instruction.
 * - Differentiation between data and instruction access violations.
 *   - \note This handler loops indefinitely if neither a data nor instruction access violation is detected.
 *
 * If this is not desired, the default `MemManage_Handler` can be used instead.
 */
void Arch_M33_MemManageHandler(void);

/**
 * \brief Data Access Violation User callback function
 *
 * Applications can define custom data access violation handling using this callback function.
 *
 * Return zero to exit from the fault handler back to the instruction that generated the fault.
 *
 * Return non-zero to exit to the "next" instruction after that generated the fault.
 *
 * The default weak handler just loops indefinitely.
 */
uint32_t Arch_M33_DataAccessViolationUserCallback(void);

/**
 * \brief Instruction Access Violation User callback function
 *
 * Applications can define custom instruction access violation handling using this callback function.
 *
 * Return zero to exit from the fault handler back to the faulty instruction fetch.
 *
 * Return non-zero to exit to the "next" instruction of the one which prefetched the invalid instruction.
 *
 * The default weak handler just loops indefinitely.
 */
uint32_t Arch_M33_InstructionAccessViolationUserCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* ARCH_M33_H */

/** @} */
