/*
 * Copyright (c) 2025, Texas Instruments Incorporated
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

#include <stdint.h>

/*****************************************************************************

 Enable the IAR extensions for this source file.

*****************************************************************************/
#pragma language = extended
#pragma segment  = "CSTACK"

/*****************************************************************************

 Forward declaration of the default fault handlers.

*****************************************************************************/
extern void Reset_Handler(void);
extern void Default_Handler(void);

extern void NMI_Handler(void);
extern void HardFault_Handler(void);
extern void MemManage_Handler(void);
extern void BusFault_Handler(void);
extern void UsageFault_Handler(void);
extern void SVC_Handler(void);
extern void DebugMon_Handler(void);
extern void PendSV_Handler(void);
extern void SysTick_Handler(void);

/* Device specific interrupt handler */
extern void PMCU_IRQHandler(void);
extern void Debug_IRQHandler(void);
extern void Flash_IRQHandler(void);
extern void WWDT0_IRQHandler(void);
extern void GPIO0_IRQHandler(void);
extern void GPIO1_IRQHandler(void);
extern void GPIO2_IRQHandler(void);
extern void GPIO3_IRQHandler(void);
extern void ADC0_INT1_IRQHandler(void);
extern void ADC0_INT2_IRQHandler(void);
extern void ADC0_INT3_IRQHandler(void);
extern void ADC0_INT4_IRQHandler(void);
extern void ADC0_EVT_IRQHandler(void);
extern void ADC1_INT1_IRQHandler(void);
extern void ADC1_INT2_IRQHandler(void);
extern void ADC1_INT3_IRQHandler(void);
extern void ADC1_INT4_IRQHandler(void);
extern void ADC1_EVT_IRQHandler(void);
extern void ADC2_INT1_IRQHandler(void);
extern void ADC2_INT2_IRQHandler(void);
extern void ADC2_INT3_IRQHandler(void);
extern void ADC2_INT4_IRQHandler(void);
extern void ADC2_EVT_IRQHandler(void);
extern void MCAN0_IRQHandler(void);
extern void MCPWM0_IRQHandler(void);
extern void MCPWM1_IRQHandler(void);
extern void MCPWM2_IRQHandler(void);
extern void MCPWM3_IRQHandler(void);
extern void MCPWM4_IRQHandler(void);
extern void ECAP0_IRQHandler(void);
extern void ECAP1_IRQHandler(void);
extern void EQEP0_IRQHandler(void);
extern void EQEP1_IRQHandler(void);
extern void EQEP2_IRQHandler(void);
extern void UC0_IRQHandler(void);
extern void UC1_IRQHandler(void);
extern void UC2_IRQHandler(void);
extern void UC3_IRQHandler(void);
extern void UC4_IRQHandler(void);
extern void UC5_IRQHandler(void);
extern void DMA0_IRQHandler(void);
extern void TINIE_LITE_IRQHandler(void);
extern void EPI_IRQHandler(void);
extern void AES_IRQHandler(void);
extern void TIMG4_0_IRQHandler(void);
extern void TIMG12_0_IRQHandler(void);
extern void TMU_LUF_IRQHandler(void);
extern void TMU_LVF_IRQHandler(void);

/* Cortex-M33 Processor Exceptions */
#pragma weak NMI_Handler        = Default_Handler
#pragma weak HardFault_Handler  = Default_Handler
#pragma weak MemManage_Handler  = Default_Handler
#pragma weak BusFault_Handler   = Default_Handler
#pragma weak UsageFault_Handler = Default_Handler
#pragma weak SVC_Handler        = Default_Handler
#pragma weak DebugMon_Handler   = Default_Handler
#pragma weak PendSV_Handler     = Default_Handler
#pragma weak SysTick_Handler    = Default_Handler

/* Device specific interrupt handler */
#pragma weak PMCU_IRQHandler       = Default_Handler
#pragma weak Debug_IRQHandler      = Default_Handler
#pragma weak Flash_IRQHandler      = Default_Handler
#pragma weak WWDT0_IRQHandler      = Default_Handler
#pragma weak GPIO0_IRQHandler      = Default_Handler
#pragma weak GPIO1_IRQHandler      = Default_Handler
#pragma weak GPIO2_IRQHandler      = Default_Handler
#pragma weak GPIO3_IRQHandler      = Default_Handler
#pragma weak ADC0_INT1_IRQHandler  = Default_Handler
#pragma weak ADC0_INT2_IRQHandler  = Default_Handler
#pragma weak ADC0_INT3_IRQHandler  = Default_Handler
#pragma weak ADC0_INT4_IRQHandler  = Default_Handler
#pragma weak ADC0_EVT_IRQHandler   = Default_Handler
#pragma weak ADC1_INT1_IRQHandler  = Default_Handler
#pragma weak ADC1_INT2_IRQHandler  = Default_Handler
#pragma weak ADC1_INT3_IRQHandler  = Default_Handler
#pragma weak ADC1_INT4_IRQHandler  = Default_Handler
#pragma weak ADC1_EVT_IRQHandler   = Default_Handler
#pragma weak ADC2_INT1_IRQHandler  = Default_Handler
#pragma weak ADC2_INT2_IRQHandler  = Default_Handler
#pragma weak ADC2_INT3_IRQHandler  = Default_Handler
#pragma weak ADC2_INT4_IRQHandler  = Default_Handler
#pragma weak ADC2_EVT_IRQHandler   = Default_Handler
#pragma weak MCAN0_IRQHandler      = Default_Handler
#pragma weak MCPWM0_IRQHandler     = Default_Handler
#pragma weak MCPWM1_IRQHandler     = Default_Handler
#pragma weak MCPWM2_IRQHandler     = Default_Handler
#pragma weak MCPWM3_IRQHandler     = Default_Handler
#pragma weak MCPWM4_IRQHandler     = Default_Handler
#pragma weak ECAP0_IRQHandler      = Default_Handler
#pragma weak ECAP1_IRQHandler      = Default_Handler
#pragma weak EQEP0_IRQHandler      = Default_Handler
#pragma weak EQEP1_IRQHandler      = Default_Handler
#pragma weak EQEP2_IRQHandler      = Default_Handler
#pragma weak UC0_IRQHandler        = Default_Handler
#pragma weak UC1_IRQHandler        = Default_Handler
#pragma weak UC2_IRQHandler        = Default_Handler
#pragma weak UC3_IRQHandler        = Default_Handler
#pragma weak UC4_IRQHandler        = Default_Handler
#pragma weak UC5_IRQHandler        = Default_Handler
#pragma weak DMA0_IRQHandler       = Default_Handler
#pragma weak TINIE_LITE_IRQHandler = Default_Handler
#pragma weak EPI_IRQHandler        = Default_Handler
#pragma weak AES_IRQHandler        = Default_Handler
#pragma weak TIMG4_0_IRQHandler    = Default_Handler
#pragma weak TIMG12_0_IRQHandler   = Default_Handler
#pragma weak TMU_LUF_IRQHandler    = Default_Handler
#pragma weak TMU_LVF_IRQHandler    = Default_Handler

/*****************************************************************************

    The entry point for the application startup code.

*****************************************************************************/
extern void __iar_program_start(void);

/*****************************************************************************

 A union that describes the entries of the vector table.  The union is needed
 since the first entry is the stack pointer and the remainder are function
 pointers.

*****************************************************************************/
typedef union
{
    void (*handler)(void);
    uint32_t ptr;
} uVectorEntry;

/*****************************************************************************

 The vector table.  Note that the proper constructs must be placed on this to
 ensure that it ends up at physical address 0x0000.0000.

*****************************************************************************/
__root const uVectorEntry __vector_table[] @ ".intvec" = {
    {.ptr = (uint32_t)__sfe("CSTACK")}, /* The initial stack pointer */
    Reset_Handler,                      /* The reset handler         */
    NMI_Handler,                        /* The NMI handler           */
    HardFault_Handler,                  /* The hard fault handler    */
    MemManage_Handler,                  /* The MPU fault handler     */
    BusFault_Handler,                   /* The bus fault handler     */
    UsageFault_Handler,                 /* The usage fault handler   */
    0,                                  /* Reserved                  */
    0,                                  /* Reserved                  */
    0,                                  /* Reserved                  */
    0,                                  /* Reserved                  */
    SVC_Handler,                        /* SVCall handler            */
    DebugMon_Handler,                   /* Debug monitor handler     */
    0,                                  /* Reserved                  */
    PendSV_Handler,                     /* The PendSV handler        */
    SysTick_Handler,                    /* SysTick handler           */

    /* Device Specific Interrupts */
    PMCU_IRQHandler,       /* PMCU interrupt handler    */
    Debug_IRQHandler,      /* Debug interrupt handler   */
    Flash_IRQHandler,      /* Flash interrupt handler   */
    WWDT0_IRQHandler,      /* WWDT0 interrupt handler   */
    GPIO0_IRQHandler,      /* GPIO0 interrupt handler   */
    GPIO1_IRQHandler,      /* GPIO1 interrupt handler   */
    GPIO2_IRQHandler,      /* GPIO2 interrupt handler   */
    GPIO3_IRQHandler,      /* GPIO3 interrupt handler   */
    ADC0_INT1_IRQHandler,  /* ADC0_INT1 interrupt handler */
    ADC0_INT2_IRQHandler,  /* ADC0_INT2 interrupt handler */
    ADC0_INT3_IRQHandler,  /* ADC0_INT3 interrupt handler */
    ADC0_INT4_IRQHandler,  /* ADC0_INT4 interrupt handler */
    ADC0_EVT_IRQHandler,   /* ADC0_EVT interrupt handler */
    ADC1_INT1_IRQHandler,  /* ADC1_INT1 interrupt handler */
    ADC1_INT2_IRQHandler,  /* ADC1_INT2 interrupt handler */
    ADC1_INT3_IRQHandler,  /* ADC1_INT3 interrupt handler */
    ADC1_INT4_IRQHandler,  /* ADC1_INT4 interrupt handler */
    ADC1_EVT_IRQHandler,   /* ADC1_EVT interrupt handler */
    ADC2_INT1_IRQHandler,  /* ADC2_INT1 interrupt handler */
    ADC2_INT2_IRQHandler,  /* ADC2_INT2 interrupt handler */
    ADC2_INT3_IRQHandler,  /* ADC2_INT3 interrupt handler */
    ADC2_INT4_IRQHandler,  /* ADC2_INT4 interrupt handler */
    ADC2_EVT_IRQHandler,   /* ADC2_EVT interrupt handler */
    MCAN0_IRQHandler,      /* MCAN0 interrupt handler   */
    MCPWM0_IRQHandler,     /* MCPWM0 interrupt handler */
    MCPWM1_IRQHandler,     /* MCPWM1 interrupt handler */
    MCPWM2_IRQHandler,     /* MCPWM2 interrupt handler */
    MCPWM3_IRQHandler,     /* MCPWM3 interrupt handler */
    MCPWM4_IRQHandler,     /* MCPWM4 interrupt handler */
    ECAP0_IRQHandler,      /* ECAP0 interrupt handler   */
    ECAP1_IRQHandler,      /* ECAP1 interrupt handler   */
    EQEP0_IRQHandler,      /* EQEP0 interrupt handler   */
    EQEP1_IRQHandler,      /* EQEP1 interrupt handler   */
    EQEP2_IRQHandler,      /* EQEP2 interrupt handler   */
    UC0_IRQHandler,        /* UC0 interrupt handler     */
    UC1_IRQHandler,        /* UC1 interrupt handler     */
    UC2_IRQHandler,        /* UC2 interrupt handler     */
    UC3_IRQHandler,        /* UC3 interrupt handler     */
    UC4_IRQHandler,        /* UC4 interrupt handler     */
    UC5_IRQHandler,        /* UC5 interrupt handler     */
    DMA0_IRQHandler,       /* DMA interrupt handler     */
    TINIE_LITE_IRQHandler, /* TINIE_LITE interrupt handler */
    EPI_IRQHandler,        /* EPI interrupt handler     */
    AES_IRQHandler,        /* AES interrupt handler */
    TIMG4_0_IRQHandler,    /* TIMG4_0 interrupt handler */
    TIMG12_0_IRQHandler,   /* TIMG12_0 interrupt handler */
    TMU_LUF_IRQHandler,    /* TMU_LUF interrupt handler */
    TMU_LVF_IRQHandler,    /* TMU_LVF interrupt handler */

};

/*****************************************************************************

 This is the code that gets called when the processor first starts execution
 following a reset event.  Only the absolutely necessary set is performed,
 after which the application supplied entry() routine is called.  Any fancy
 actions (such as making decisions based on the reset cause register, and
 resetting the bits in that register) are left solely in the hands of the
 application.

*****************************************************************************/
__weak void Reset_Handler(void)
{
    /* Call the application's entry point. */
    __iar_program_start();
}

/*****************************************************************************

 This is the code that gets called when the processor receives an unexpected
 interrupt.  This simply enters an infinite loop, preserving the system state
 for examination by a debugger.

*****************************************************************************/
__weak void Default_Handler(void)
{
    /* Go into an infinite loop. */
    while (1)
    {
    }
}
