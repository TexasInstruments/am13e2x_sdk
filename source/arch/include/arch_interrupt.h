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
 * \defgroup ARCH_INTERRUPT CPU Architecture Interrupts API
 * \ingroup ARCH
 *
 * CPU architecture specific notes,
 *
 * **C29**,
 * - In \ref Arch_Interrupt_Init
 *   - All individual PIPE interrupts are disabled and cleared
 *   - A default handler is setup for each PIPE interrupt
 *   - RTINT threshold is set to value defined in
 *     `source/device/{device}/{config}/Arch_Cfg/Arch_Interrupt_C29_Cfg.h`
 *   - Global interrupts, i.e RTINTs as well as INTs are enabled
 *   - Priority mask is set to max value to allow all interrupts
 *   - Use \ref Arch_Interrupt_SetPriorityMask to set the appropriate priority mask value
 * - Interrupts use LINK2 by default, use Arch_Pipe_SetLinkOwner() to change link ownership.
 * - In \ref Arch_Interrupt_DisableAll, \ref Arch_Interrupt_EnableAll all INTs are disabled or enabled.
 *   - Note: RTINTs status remains unchanged. To enable or disable RTINTs use Arch_Pipe_EnableGlobal()
 *     and Arch_Pipe_DisableGlobal() respectively.
 * - In \ref Arch_Interrupt_SetPriority, lower the value of `priority` higher is the actual interrupt priority.
 *   - Valid priority values are from ARCH_PIPE_HIGHEST_PRIORITY (0) to ARCH_PIPE_LOWEST_PRIORITY (255)
 * - All interrupts are always edge triggered and \ref Arch_Interrupt_SetTriggerType is not supported to change this.
 * - \ref Arch_Interrupt_SetType is not supported.
 * - \ref Arch_Interrupt_GetIrqNestingCnt is not supported.
 * - The following APIs should be used only from LINK2 (SROOT_LINK) due to PIPE register access privileges:
 *   - \ref Arch_Interrupt_Init
 *   - \ref Arch_Interrupt_RegisterHandler
 *   - \ref Arch_Interrupt_UnRegisterHandler
 *   - \ref Arch_Interrupt_SetPriority
 *   - \ref Arch_Interrupt_DisableAll
 *   - \ref Arch_Interrupt_EnableAll
 * - The following APIs should be used only from LINK2 or the configured owner link of the interrupt line:
 *   - \ref Arch_Interrupt_Enable
 *   - \ref Arch_Interrupt_Disable
 *   - \ref Arch_Interrupt_Clear
 *   - \ref Arch_Interrupt_Trigger
 *
 * **R52**,
 * - In \ref Arch_Interrupt_Init
 *   - All individual interrupts are disabled and cleared
 *   - All individual interrupts are set as IRQ type
 *   - All SPIs are set as rising edge-triggered and routed to core 0
 *   - All PPIs are set as active-LOW level-sensitive
 *   - Priority mask is set to max value to allow all interrupts
 *   - IRQs and FIQs are enabled in the CPU Current Program Status Register (CPSR)
 *   - Use \ref Arch_Interrupt_SetPriorityMask to set the appropriate priority mask value
 * - In \ref Arch_Interrupt_DisableAll, \ref Arch_Interrupt_EnableAll all IRQs are disabled or enabled.
 *   - Note, FIQs status remains unchanged. To enable or disable FIQs use CPU specific API.
 * - In \ref Arch_Interrupt_SetPriority, lower the value of `priority` higher is the actual interrupt priority.
 *   - Valid priority values are from 0 to 31
 * - For \ref Arch_Interrupt_SetTriggerType
 *   - All SPIs support both rising edge-triggered and level-sensitive(active-HIGH) types
 *   - All PPIs except PPIs 6-11 (Interrupt Number 22-27) and 14 (Interrupt Number 30)
 *     support both rising edge-triggered and level-sensitive(active-LOW) types
 *     - PPIs 6-11 and 14 are assigned to core peripherals that have a fixed level-sensitive configuration
 *   - SGIs are always edge-triggered
 * - In \ref Arch_Interrupt_RegisterHandler, this also routes the SPI to the current core.
 * - Following APIs should be used only from a privileged mode.
 *   This is due to access restrictions in User mode to read/modify various system registers.
 *   - \ref Arch_Interrupt_Init
 *   - \ref Arch_Interrupt_SetPriorityMask
 *   - \ref Arch_Interrupt_RestorePriorityMask
 *   - \ref Arch_Interrupt_EnableAll
 *   - \ref Arch_Interrupt_DisableAll
 *   - \ref Arch_Interrupt_RestoreAll
 *
 * **M33**,
 * - In \ref Arch_Interrupt_Init
 *   - All external interrupts are disabled and cleared
 *   - Base priority mask is set to 0 to disable masking and allow all interrupts
 *   - Interrupts are enabled
 *   - Use \ref Arch_Interrupt_SetPriorityMask to set the appropriate priority mask value
 * - In \ref Arch_Interrupt_DisableAll, \ref Arch_Interrupt_EnableAll all interrupts are disabled or enabled.
 * - In \ref Arch_Interrupt_SetPriority, lower the value of `priority` higher is the actual interrupt priority.
 *   - Valid priority values are device specific based on number of priority bits implemented.
 *     Refer `__NVIC_PRIO_BITS` in device specific header file.
 * - \ref Arch_Interrupt_SetTriggerType is not supported.
 * - \ref Arch_Interrupt_SetType is not supported.
 * - \ref Arch_Interrupt_GetIrqNestingCnt is not supported.
 * - All APIs should be used only from privileged mode.
 *   - This is due to NVIC and other system registers usage constraints - Privileged access only.
 * - The interrupt number parameter of APIs is compliant to CMSIS NVIC APIs `<IRQn_Type>`, where
 *   - negative numbers are the exceptions and system handlers
 *   - non-negative numbers are the external device peripheral interrupts
 * - \ref Arch_Interrupt_GetActiveIrqNum returns active IRQ number:
 *   - >= 0 for external device peripheral interrupts
 *   - < 0 for exceptions and system handlers using CMSIS IRQn_Type convention
 *   -  \ref ARCH_INTERRUPT_INVALID_INTR_NUM if called from thread mode (no active exception)
 * @{
 */

#ifndef ARCH_INTERRUPT_H
#define ARCH_INTERRUPT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/**
 * \anchor Arch_Interrupt_ErrorType
 * \name Error code for this module
 * @{
 */

/** \brief No error */
#define ARCH_INTERRUPT_ERROR_NONE                (0)
/** \brief Not initalized */
#define ARCH_INTERRUPT_ERROR_NOT_INIT            (1)
/** \brief Invalid interrupt number */
#define ARCH_INTERRUPT_ERROR_INVALID_INTR_NUM    (2)
/** \brief Invalid interrupt priority */
#define ARCH_INTERRUPT_ERROR_INVALID_PRIORITY    (3)
/** \brief Invalid interrupt handler, eg. NULL handler */
#define ARCH_INTERRUPT_ERROR_INVALID_HANDLER     (4)
/** \brief This value is returned when a API is not supported by underlying architecture */
#define ARCH_INTERRUPT_ERROR_UNSUPPORTED_FEATURE (5)
/** \brief Register handler failed, eg. Due to interrupt vectors in FLASH and not relocated to RAM */
#define ARCH_INTERRUPT_ERROR_REGISTER_FAILED     (6)

/** @} */

/** \brief Invalid Interrupt number */
#define ARCH_INTERRUPT_INVALID_INTR_NUM (0x5A5A5A5A)

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief Interrupt handler to invoke on interrupt number specfied by \ref
 * Arch_Interrupt_RegisterHandler
 */
typedef void (*Arch_Interrupt_HandlerType)(void);

/**
 * \brief Interrupt type
 */
typedef enum
{
    ARCH_INTERRUPT_TYPE_IRQ, /**< IRQ type - Standard interrupts */
    ARCH_INTERRUPT_TYPE_FIQ, /**< FIQ type - Fast interrupts */
} Arch_Interrupt_Type;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/** \brief Initialize Interrupts
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 *
 */
void Arch_Interrupt_Init(void);

/**
 * \brief Register interrupt handler
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_RegisterHandler(int32_t intrNum, Arch_Interrupt_HandlerType handler);

/**
 * \brief UnRegister interrupt handler
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_UnRegisterHandler(int32_t intrNum);

/**
 * \brief Enable interrupt
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_Enable(int32_t intrNum);

/**
 * \brief Disable interrupt
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_Disable(int32_t intrNum);

/**
 * \brief Clear interrupt
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_Clear(int32_t intrNum);

/**
 * \brief Set interrupt priority
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_SetPriority(int32_t intrNum, uint32_t priority);

/**
 * \brief Set interrupt trigger type
 *
 * \note Some CPUs and some specific interrupts may not support this. Refer CPU specific notes for details.
 *
 * \param[in] intrNum                   Interrupt Number
 * \param[in] isEdgeTriggered           `true` for edge-triggered, `false` for level-sensitive
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_SetTriggerType(int32_t intrNum, bool isEdgeTriggered);

/**
 * \brief Set interrupt type
 *
 * \note Some CPUs may not support this. Refer CPU specific notes for details.
 *
 * \param[in] intrNum                   Interrupt Number
 * \param[in] type                      \ref Arch_Interrupt_Type
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_SetType(int32_t intrNum, Arch_Interrupt_Type type);

/**
 * \brief Trigger interrupt
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_Trigger(int32_t intrNum);

/** \brief Set interrupt priority mask
 *
 * \note Some CPUs may not support this / will have access restrictions with the execution mode.
 *       Refer CPU specific notes for details.
 *
 * \param[in]   priority                Only interrupts with higher priority will be signaled.
 *                                      Interrupts with priority less than or equal to this value will be masked.
 * \param[out]  oldIntrPriorityMask     Old interrupt priority mask value, can be NULL if not needed.
 *                                      This value MUST be passed to \ref Arch_Interrupt_RestorePriorityMask
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_SetPriorityMask(uint32_t priority, uint32_t* oldIntrPriorityMask);

/** \brief Restore interrupt priority mask
 *
 * Restore the interrupt priority mask to \p `oldIntrPriorityMask` value returned by \ref Arch_Interrupt_SetPriorityMask
 *
 * \note Some CPUs may not support this / will have access restrictions with the execution mode.
 *       Refer CPU specific notes for details.
 *
 * \return see \ref Arch_Interrupt_ErrorType
 */
int32_t Arch_Interrupt_RestorePriorityMask(uint32_t oldIntrPriorityMask);

/** \brief Enable all interrupts
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 */
void Arch_Interrupt_EnableAll(void);

/** \brief Disable all interrupts
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 *
 * \return Old interrupt state, this value MUST be passed to \ref Arch_Interrupt_RestoreAll
 */
uint32_t Arch_Interrupt_DisableAll(void);

/**
 * \brief Restore all interrupts
 *
 * \note Some CPUs will have access restrictions with the execution mode. Refer CPU specific notes for details.
 *
 * Restore interrupts to state that is returned via \ref Arch_Interrupt_DisableAll
 */
void Arch_Interrupt_RestoreAll(uint32_t key);

/** \brief Get IRQ nesting count
 *
 * \note Some CPUs may not support this. Refer CPU specific notes for details.
 *
 * \return IRQ nesting count
 */
uint32_t Arch_Interrupt_GetIrqNestingCnt(void);

/** \brief Get active IRQ number
 *
 * \note Some CPUs may not support this / will have access restrictions with the execution mode.
 *       Refer CPU specific notes for details.
 *
 * \note Some CPUs return negative number for CPU exceptions, while non-negative numbers are for peripheral interrupts.
 *       Refer CPU specific notes for details.
 *
 * \return Active IRQ number or \ref ARCH_INTERRUPT_INVALID_INTR_NUM if no IRQ is active
 */
int32_t Arch_Interrupt_GetActiveIrqNum(void);

#ifdef __cplusplus
}
#endif

#endif /* ARCH_INTERRUPT_H */

/** @} */
