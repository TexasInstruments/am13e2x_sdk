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

/* SDK includes */
#include "arch_interrupt.h"
#include "arch_interrupt_m33_cfg.h"

/* CMSIS includes */
#include "core_cm33.h"

/* Standard includes */
#include "stddef.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/** Default priority for each interrupt set during initialization.
 *
 * Set to a mid-level priority based on number of priority bits implemented.
 * Lower numerical value means higher priority.
 * Application can change the priority of each interrupt using `Arch_Interrupt_SetPriority()`. */
#define ARCH_INTERRUPT_M33_PRIORITY_DEFAULT (uint32_t)((uint32_t)1U << (__NVIC_PRIO_BITS - 1U))

/* Total no. of interrupts */
#define ARCH_INTERRUPT_M33_NUM_INTERRUPTS \
    (NVIC_USER_IRQ_OFFSET + ARCH_INTERRUPT_M33_CFG_NUM_DEVICE_PERIPHERAL_INTERRUPTS)

#define ARCH_INTERRUPT_M33_VECTORS_ALIGNMENT (512U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void Arch_Interrupt_RelocateInterruptVectorTableToRAM(void);
static void Arch_Interrupt_CheckAlignmentAndRelocateInterruptVectorTableToRAM(void);

/* Default exception handler from startup file */
extern void Default_Handler(void);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

#if defined(__IAR_SYSTEMS_ICC__)
#pragma data_alignment = ARCH_INTERRUPT_M33_VECTORS_ALIGNMENT
static __no_init void (*Arch_Interrupt_M33RAMVectors[ARCH_INTERRUPT_M33_NUM_INTERRUPTS])(void) @ "VTABLE";
#else
static __attribute__((section(".vtable"))) void (*Arch_Interrupt_M33RAMVectors[ARCH_INTERRUPT_M33_NUM_INTERRUPTS])(void)
    __attribute__((aligned(ARCH_INTERRUPT_M33_VECTORS_ALIGNMENT)));
#endif

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void Arch_Interrupt_Init(void)
{
    /* Disable IRQs by setting PRIMASK - execution priority to 0 */
    __disable_irq();

    /* Initialize all interrupts
     * - disable all external interrupts, clears pending status and sets default priority */
    int32_t intrNum;
    for (intrNum = 0; intrNum < ARCH_INTERRUPT_M33_CFG_NUM_DEVICE_PERIPHERAL_INTERRUPTS; intrNum++)
    {
        IRQn_Type irqIdx = (IRQn_Type)(intrNum);

        NVIC_DisableIRQ(irqIdx);
        NVIC_ClearPendingIRQ(irqIdx);
        NVIC_SetPriority(irqIdx, ARCH_INTERRUPT_M33_PRIORITY_DEFAULT);
    }

    Arch_Interrupt_CheckAlignmentAndRelocateInterruptVectorTableToRAM();

    /* Unmask all interrupts
     * - Set BASEPRI to 0 to disable masking */
    __set_BASEPRI(0U);

    /* Enable Interrupts */
    __enable_irq();
}

int32_t Arch_Interrupt_RegisterHandler(int32_t intrNum, Arch_Interrupt_HandlerType handler)
{
    int32_t retVal = ARCH_INTERRUPT_ERROR_NONE;

#if ARCH_INTERRUPT_M33_CFG_ERROR_CHECK_ENABLE > 0U
    retVal = (handler != NULL) ? retVal : ARCH_INTERRUPT_ERROR_INVALID_HANDLER;
#endif

    if (retVal == ARCH_INTERRUPT_ERROR_NONE)
    {
        Arch_Interrupt_RelocateInterruptVectorTableToRAM();

        NVIC_SetVector((IRQn_Type)intrNum, (uint32_t)handler);
    }

    return retVal;
}

int32_t Arch_Interrupt_UnRegisterHandler(int32_t intrNum)
{
    /* Set to default handler - infinite loop */
    NVIC_SetVector((IRQn_Type)intrNum, (uint32_t)Default_Handler);

    return ARCH_INTERRUPT_ERROR_NONE;
}

int32_t Arch_Interrupt_Enable(int32_t intrNum)
{
    NVIC_EnableIRQ((IRQn_Type)intrNum);

    return ARCH_INTERRUPT_ERROR_NONE;
}

int32_t Arch_Interrupt_Disable(int32_t intrNum)
{
    NVIC_DisableIRQ((IRQn_Type)intrNum);

    return ARCH_INTERRUPT_ERROR_NONE;
}

int32_t Arch_Interrupt_Clear(int32_t intrNum)
{
    NVIC_ClearPendingIRQ((IRQn_Type)intrNum);

    return ARCH_INTERRUPT_ERROR_NONE;
}

int32_t Arch_Interrupt_SetPriority(int32_t intrNum, uint32_t priority)
{
    NVIC_SetPriority((IRQn_Type)intrNum, priority);

    return ARCH_INTERRUPT_ERROR_NONE;
}

int32_t Arch_Interrupt_SetTriggerType(int32_t intrNum, bool isEdgeTriggered)
{
    (void)intrNum;
    (void)isEdgeTriggered;

    return ARCH_INTERRUPT_ERROR_UNSUPPORTED_FEATURE;
}

int32_t Arch_Interrupt_SetType(int32_t intrNum, Arch_Interrupt_Type type)
{
    (void)intrNum;
    (void)type;

    return ARCH_INTERRUPT_ERROR_UNSUPPORTED_FEATURE;
}

int32_t Arch_Interrupt_Trigger(int32_t intrNum)
{
    NVIC_SetPendingIRQ((IRQn_Type)intrNum);
    __DSB();
    __ISB();

    return ARCH_INTERRUPT_ERROR_NONE;
}

uint32_t Arch_Interrupt_DisableAll(void)
{
    uint32_t key = __get_PRIMASK();

    /* Disable IRQs by setting PRIMASK - execution priority to 0 */
    __disable_irq();

    /* Return old PRIMASK value to restore using __set_PRIMASK() */
    return key;
}

void Arch_Interrupt_RestoreAll(uint32_t key)
{
    __set_PRIMASK(key);
    __DSB();
    __ISB();
}

void Arch_Interrupt_EnableAll(void)
{
    __enable_irq();
}

int32_t Arch_Interrupt_SetPriorityMask(uint32_t priority, uint32_t* oldIntrPriorityMask)
{
    if (oldIntrPriorityMask != NULL)
    {
        *oldIntrPriorityMask = __get_BASEPRI();
    }

    __set_BASEPRI((priority << (8U - __NVIC_PRIO_BITS)) & (uint32_t)0xFFUL);

    return ARCH_INTERRUPT_ERROR_NONE;
}

int32_t Arch_Interrupt_RestorePriorityMask(uint32_t oldIntrPriorityMask)
{
    __set_BASEPRI(oldIntrPriorityMask);

    return ARCH_INTERRUPT_ERROR_NONE;
}

int32_t Arch_Interrupt_GetActiveIrqNum(void)
{
    int32_t  retVal;
    uint32_t exceptionNum;

    /* IPSR bits [8:0] hold the exception number of the currently-executing exception. */
    exceptionNum = __get_IPSR() & (uint32_t)0x1FFU;

    if (exceptionNum == 0U)
    {
        /* A value of 0 indicates thread mode . */
        retVal = ARCH_INTERRUPT_INVALID_INTR_NUM;
    }
    else
    {
        /* Convert the exception number to signed interrupt number (IRQn_Type - CMSIS convention):
         * - CPU exceptions (IPSR 1-15)  -> negative values [-15, -1]
         * - Peripheral IRQs (IPSR 16+)  -> non-negative values [0, ...] */
        retVal = (int32_t)exceptionNum - (int32_t)NVIC_USER_IRQ_OFFSET;
    }

    return retVal;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void Arch_Interrupt_RelocateInterruptVectorTableToRAM(void)
{
    uint32_t key = Arch_Interrupt_DisableAll();

    /* Relocate vector table to RAM if not already done */
    if (SCB->VTOR != (uint32_t)Arch_Interrupt_M33RAMVectors)
    {
        void (**baseAddress)(void);

        baseAddress = (void (**)(void))SCB->VTOR;

        /* Copy the vector table from Flash to RAM */
        int32_t idx;
        for (idx = 0; idx < ARCH_INTERRUPT_M33_NUM_INTERRUPTS; idx++)
        {
            Arch_Interrupt_M33RAMVectors[idx] = baseAddress[idx];
        }

        SCB->VTOR = (uint32_t)Arch_Interrupt_M33RAMVectors;
    }

    Arch_Interrupt_RestoreAll(key);
}

static void Arch_Interrupt_CheckAlignmentAndRelocateInterruptVectorTableToRAM(void)
{
    if ((SCB->VTOR & (ARCH_INTERRUPT_M33_VECTORS_ALIGNMENT - 1U)) != 0U)
    {
        Arch_Interrupt_RelocateInterruptVectorTableToRAM();
    }
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
