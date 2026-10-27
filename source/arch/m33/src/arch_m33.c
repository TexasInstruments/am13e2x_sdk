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

#include "arch_m33.h"
#include "arch_cmsis_cfg.h"
#include "core_cm33.h"
#include "stdbool.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* Refer "B3.19. Exception entry, context stacking" in
 * Armv8-M Architecture Reference Manual - https://developer.arm.com/documentation/ddi0553/by
 *
 * Note: On taking an exception, excluding tail-chaining that requires a transition from Secure to Non-secure state,
 *       "Additional state context registers" also gets pushed onto the stack frame.
 *       The implementation in this file doesn't account for these additional registers.
 */
#define ARCH_M33_EXCEPTION_STACK_FRAME_STATE_CONTEXT_PC     (6U)
#define ARCH_M33_EXCEPTION_STACK_FRAME_STATE_CONTEXT_LR_R14 (5U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void Arch_M33_HandleInstrAccessViolation(uint32_t *faultStackFramePtr);
static void Arch_M33_HandleDataAccessViolation(uint32_t *faultStackFramePtr);

static inline void Arch_M33_LoopForever(void);

static void __attribute__((used)) Arch_M33_MemManageHandlerC(uint32_t *faultStackFramePtr);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void Arch_M33_HandleInstrAccessViolation(uint32_t *faultStackFramePtr)
{
    /* Call the user callback to handle the Instruction Access Violation MemManage fault.
     * Non-zero return value indicates the handler should advance PC to the next instruction. */
    if (Arch_M33_InstructionAccessViolationUserCallback() != 0U)
    {
        /* Adjust return address in stack frame to exit to the instruction after the one which fetched faulty instr
         * - use the LR/R14 (return address) from the stack frame */
        faultStackFramePtr[ARCH_M33_EXCEPTION_STACK_FRAME_STATE_CONTEXT_PC] =
            faultStackFramePtr[ARCH_M33_EXCEPTION_STACK_FRAME_STATE_CONTEXT_LR_R14];
    }

    /* Clear the Instruction Access Violation flag - write-one-to-clear Reg */
    SCB->CFSR = (uint32_t)SCB_CFSR_IACCVIOL_Msk;
}

static void Arch_M33_HandleDataAccessViolation(uint32_t *faultStackFramePtr)
{
    /* Call the user callback to handle the Data Access Violation MemManage fault.
     * Non-zero return value indicates the handler should advance PC to the next instruction. */
    if (Arch_M33_DataAccessViolationUserCallback() != 0U)
    {
        /** Adjust return address in stack frame to exit to next instruction */
        uint32_t *returnAddrPtr = &faultStackFramePtr[ARCH_M33_EXCEPTION_STACK_FRAME_STATE_CONTEXT_PC];

        /* Check for 16-bit vs 32-bit Thumb2 instruction
         * - The bits [15:11] of this first half-word are 0b11101, 0b11110, or 0b11111 if its a 32-bit Thumb-2
         *   instruction.
         * - Otherwise, it is a 16-bit Thumb instruction. */
        uint16_t instrHalfWordMasked = *((uint16_t *)(*returnAddrPtr)) & 0xF800U;

        if ((instrHalfWordMasked == 0xF800U) || (instrHalfWordMasked == 0xF000U) || (instrHalfWordMasked == 0xE800U))
        {
            /* 32-bit Thumb2 instruction */
            *returnAddrPtr += 4U;
        }
        else
        {
            /* 16-bit Thumb2 instruction */
            *returnAddrPtr += 2U;
        }
    }

    /* Clear the Data Access Violation flag - write-one-to-clear register */
    SCB->CFSR = (uint32_t)SCB_CFSR_DACCVIOL_Msk;
}

static void __attribute__((used)) Arch_M33_MemManageHandlerC(uint32_t *faultStackFramePtr)
{
    /* Check if Instruction Access Violation */
    if ((SCB->CFSR & SCB_CFSR_IACCVIOL_Msk) != 0U)
    {
        Arch_M33_HandleInstrAccessViolation(faultStackFramePtr);
    }
    /* Check if Data Access Violation */
    else if ((SCB->CFSR & SCB_CFSR_DACCVIOL_Msk) != 0U)
    {
        Arch_M33_HandleDataAccessViolation(faultStackFramePtr);
    }
    else
    {
        Arch_M33_LoopForever();
    }
}

static inline void Arch_M33_LoopForever(void)
{
    /* Enter an infinite loop. */
    while (true)
    {
    }
}

/* ========================================================================== */
/*                 Callback Handlers                                          */
/* ========================================================================== */

/** MemManage fault handler entry (naked function, assembly)
 *
 * This function is declared as __attribute__((naked)) and implemented in assembly to correctly obtain the fault
 * stack frame pointer when a MemManage fault occurs.
 *
 * - When an exception occurs on Cortex-M33, the processor pushes a stack frame onto the active stack pointer
 *   (either MSP or PSP, depending on the mode).
 * - If a normal C function were used as the handler, and the MSP was active at the time of the fault (as is the case
 *   for Handler mode), the compiler-generated function prologue would update the stack pointer (SP) before the code
 *   executes. This would make it difficult to reliably locate the original fault stack frame.
 * - By using a naked function and inline assembly, we can immediately read the EXC_RETURN value from LR (Link Register)
 *   to determine which stack pointer (MSP or PSP) was in use at the time of the fault.
 * - The EXC_RETURN_SPSEL bit in the EXC_RETURN value (bit 2 of LR) indicates which stack pointer was active:
 *   - 0: MSP (Main Stack Pointer) was in use
 *   - 1: PSP (Process Stack Pointer) was in use
 * - After obtaining the correct stack frame pointer, it passes the same as an argument to the C implementation
 *   (Arch_M33_MemManageHandlerC) for further fault analysis and recovery.
 */
__attribute__((naked)) void Arch_M33_MemManageHandler(void)
{
    __asm volatile(
        "tst    lr, #4\n"  // Test EXC_RETURN_SPSEL
        "ite    eq\n"
        "mrseq  r0, msp\n"                     // If 0, use MSP
        "mrsne  r0, psp\n"                     // If 1, use PSP
        "b      Arch_M33_MemManageHandlerC\n"  // Branch to C handler
    );
}

__attribute__((weak)) uint32_t Arch_M33_InstructionAccessViolationUserCallback(void)
{
    Arch_M33_LoopForever();

    return 0U;
}

__attribute__((weak)) uint32_t Arch_M33_DataAccessViolationUserCallback(void)
{
    Arch_M33_LoopForever();

    return 0U;
}
