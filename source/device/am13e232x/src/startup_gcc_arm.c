/*****************************************************************************

  Copyright (C) 2026 Texas Instruments Incorporated - http://www.ti.com/

  Redistribution and use in source and binary forms, with or without
  modification, are permitted provided that the following conditions
  are met:

   Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.

   Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the
   distribution.

   Neither the name of Texas Instruments Incorporated nor the names of
   its contributors may be used to endorse or promote products derived
   from this software without specific prior written permission.

  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*****************************************************************************/

#include <stdint.h>

/* Entry point for the application. */
extern void SystemInit(void);
extern int  main(void);

extern uint32_t __data_load__;
extern uint32_t __data_start__;
extern uint32_t __data_end__;
extern uint32_t __ramfunct_load__;
extern uint32_t __ramfunct_start__;
extern uint32_t __ramfunct_end__;
extern uint32_t __bss_start__;
extern uint32_t __bss_end__;
extern uint32_t __StackTop;

typedef void (*pFunc)(void);

/* Forward declaration of the default fault handlers. */
void        Default_Handler(void);
extern void Reset_Handler(void) __attribute__((weak));

/* Processor Exceptions */
extern void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
extern void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
extern void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
extern void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
extern void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* Device Specific Interrupt Handlers */
extern void PMCU_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void Debug_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void Flash_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void WWDT0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void GPIO0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void GPIO1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void GPIO2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void GPIO3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC0_INT1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC0_INT2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC0_INT3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC0_INT4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC0_EVT_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC1_INT1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC1_INT2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC1_INT3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC1_INT4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC1_EVT_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC2_INT1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC2_INT2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC2_INT3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC2_INT4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ADC2_EVT_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void MCAN0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void MCPWM0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void MCPWM1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void MCPWM2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ECAP0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ECAP1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EQEP0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EQEP1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void UC0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void UC1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void UC2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void UC3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void UC4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void UC5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void DMA0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void TINIE_LITE_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void AES_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void TIMG4_0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void TIMG12_0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void TMU_LUF_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void TMU_LVF_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void MCAN1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ECAP2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM0_TZ_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM1_TZ_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM2_TZ_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM3_TZ_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM4_TZ_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void EPWM5_TZ_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void SDFM0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void SDFM0DR1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void SDFM0DR2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void SDFM0DR3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void SDFM0DR4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void FSITXA_INT1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void FSITXA_INT2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void FSIRXA_INT1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void FSIRXA_INT2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ECAT_INTn_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ECAT_SYNC0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ECAT_SYNC1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void ECAT_RST_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
extern void HRCAP2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

/* Interrupt vector table.  Note that the proper constructs must be placed on this to */
/* ensure that it ends up at physical address 0x0000.0000 or at the start of          */
/* the program if located at a start address other than 0.                            */
void (*const interruptVectors[])(void) __attribute__((section(".intvecs"))) = {
    (pFunc)&__StackTop,     /* The initial stack pointer */
    Reset_Handler,          /* The reset handler         */
    NMI_Handler,            /* The NMI handler           */
    HardFault_Handler,      /* The hard fault handler    */
    0,                      /* Reserved                  */
    0,                      /* Reserved                  */
    0,                      /* Reserved                  */
    0,                      /* Reserved                  */
    0,                      /* Reserved                  */
    0,                      /* Reserved                  */
    0,                      /* Reserved                  */
    SVC_Handler,            /* SVCall handler            */
    0,                      /* Reserved                  */
    0,                      /* Reserved                  */
    PendSV_Handler,         /* The PendSV handler        */
    SysTick_Handler,        /* SysTick handler           */
    PMCU_IRQHandler,        /* PMCU interrupt handler    */
    Debug_IRQHandler,       /* Debug interrupt handler   */
    Flash_IRQHandler,       /* Flash interrupt handler   */
    WWDT0_IRQHandler,       /* WWDT0 interrupt handler   */
    GPIO0_IRQHandler,       /* GPIO0 interrupt handler   */
    GPIO1_IRQHandler,       /* GPIO1 interrupt handler   */
    GPIO2_IRQHandler,       /* GPIO2 interrupt handler   */
    GPIO3_IRQHandler,       /* GPIO3 interrupt handler   */
    ADC0_INT1_IRQHandler,   /* ADC0_INT1 interrupt handler */
    ADC0_INT2_IRQHandler,   /* ADC0_INT2 interrupt handler */
    ADC0_INT3_IRQHandler,   /* ADC0_INT3 interrupt handler */
    ADC0_INT4_IRQHandler,   /* ADC0_INT4 interrupt handler */
    ADC0_EVT_IRQHandler,    /* ADC0_EVT interrupt handler */
    ADC1_INT1_IRQHandler,   /* ADC1_INT1 interrupt handler */
    ADC1_INT2_IRQHandler,   /* ADC1_INT2 interrupt handler */
    ADC1_INT3_IRQHandler,   /* ADC1_INT3 interrupt handler */
    ADC1_INT4_IRQHandler,   /* ADC1_INT4 interrupt handler */
    ADC1_EVT_IRQHandler,    /* ADC1_EVT interrupt handler */
    ADC2_INT1_IRQHandler,   /* ADC2_INT1 interrupt handler */
    ADC2_INT2_IRQHandler,   /* ADC2_INT2 interrupt handler */
    ADC2_INT3_IRQHandler,   /* ADC2_INT3 interrupt handler */
    ADC2_INT4_IRQHandler,   /* ADC2_INT4 interrupt handler */
    ADC2_EVT_IRQHandler,    /* ADC2_EVT interrupt handler */
    MCAN0_IRQHandler,       /* MCAN interrupt handler    */
    MCPWM0_IRQHandler,      /* MCPWM0_INT interrupt handler */
    MCPWM1_IRQHandler,      /* MCPWM1_INT interrupt handler */
    MCPWM2_IRQHandler,      /* MCPWM2_INT interrupt handler */
    0,                      /* Reserved                  */
    0,                      /* Reserved                  */
    ECAP0_IRQHandler,       /* ECAP0 interrupt handler   */
    ECAP1_IRQHandler,       /* ECAP1 interrupt handler   */
    EQEP0_IRQHandler,       /* EQEP0 interrupt handler   */
    EQEP1_IRQHandler,       /* EQEP1 interrupt handler   */
    0,                      /* Reserved                  */
    UC0_IRQHandler,         /* UC0 interrupt handler     */
    UC1_IRQHandler,         /* UC1 interrupt handler     */
    UC2_IRQHandler,         /* UC2 interrupt handler     */
    UC3_IRQHandler,         /* UC3 interrupt handler     */
    UC4_IRQHandler,         /* UC4 interrupt handler     */
    UC5_IRQHandler,         /* UC5 interrupt handler     */
    DMA0_IRQHandler,        /* DMA interrupt handler     */
    TINIE_LITE_IRQHandler,  /* TINIE_LITE interrupt handler */
    0,                      /* Reserved                  */
    AES_IRQHandler,         /* AES_INT_EVENT0 interrupt handler */
    TIMG4_0_IRQHandler,     /* TIMG4_0 interrupt handler */
    TIMG12_0_IRQHandler,    /* TIMG12_0 interrupt handler */
    TMU_LUF_IRQHandler,     /* TMU_LUF_INT interrupt handler */
    TMU_LVF_IRQHandler,     /* TMU_LVF_INT interrupt handler */
    MCAN1_IRQHandler,       /* MCAN1 interrupt handler   */
    ECAP2_IRQHandler,       /* ECAP2 interrupt handler   */
    EPWM0_IRQHandler,       /* EPWM0_INT interrupt handler */
    EPWM0_TZ_IRQHandler,    /* EPWM0_TZ_INT interrupt handler */
    EPWM1_IRQHandler,       /* EPWM1_INT interrupt handler */
    EPWM1_TZ_IRQHandler,    /* EPWM1_TZ_INT interrupt handler */
    EPWM2_IRQHandler,       /* EPWM2_INT interrupt handler */
    EPWM2_TZ_IRQHandler,    /* EPWM2_TZ_INT interrupt handler */
    EPWM3_IRQHandler,       /* EPWM3_INT interrupt handler */
    EPWM3_TZ_IRQHandler,    /* EPWM3_TZ_INT interrupt handler */
    EPWM4_IRQHandler,       /* EPWM4_INT interrupt handler */
    EPWM4_TZ_IRQHandler,    /* EPWM4_TZ_INT interrupt handler */
    EPWM5_IRQHandler,       /* EPWM5_INT interrupt handler */
    EPWM5_TZ_IRQHandler,    /* EPWM5_TZ_INT interrupt handler */
    SDFM0_IRQHandler,       /* SDFM0 interrupt handler   */
    SDFM0DR1_IRQHandler,    /* SDFM0DR1 interrupt handler */
    SDFM0DR2_IRQHandler,    /* SDFM0DR2 interrupt handler */
    SDFM0DR3_IRQHandler,    /* SDFM0DR3 interrupt handler */
    SDFM0DR4_IRQHandler,    /* SDFM0DR4 interrupt handler */
    FSITXA_INT1_IRQHandler, /* FSITXA_INT1 interrupt handler */
    FSITXA_INT2_IRQHandler, /* FSITXA_INT2 interrupt handler */
    FSIRXA_INT1_IRQHandler, /* FSIRXA_INT1 interrupt handler */
    FSIRXA_INT2_IRQHandler, /* FSIRXA_INT2 interrupt handler */
    ECAT_INTn_IRQHandler,   /* ECAT_INTn interrupt handler */
    ECAT_SYNC0_IRQHandler,  /* ECAT_SYNC0 interrupt handler */
    ECAT_SYNC1_IRQHandler,  /* ECAT_SYNC1 interrupt handler */
    ECAT_RST_IRQHandler,    /* ECAT_RST interrupt handler */
    HRCAP2_IRQHandler,      /* HRCAP2 interrupt handler  */

};

/* Forward declaration of the default fault handlers. */
/* This is the code that gets called when the processor first starts execution */
/* following a reset event.  Only the absolutely necessary set is performed,   */
/* after which the application supplied entry() routine is called.  Any fancy  */
/* actions (such as making decisions based on the reset cause register, and    */
/* resetting the bits in that register) are left solely in the hands of the    */
/* application.                                                                */
void Reset_Handler(void)
{
    uint32_t *pui32Src, *pui32Dest;
    uint32_t *bs, *be;

    //
    // Copy the data segment initializers from flash to SRAM.
    //
    pui32Src = &__data_load__;
    for (pui32Dest = &__data_start__; pui32Dest < &__data_end__;)
    {
        *pui32Dest++ = *pui32Src++;
    }

    //
    // Copy the ramfunct segment initializers from flash to SRAM.
    //
    pui32Src = &__ramfunct_load__;
    for (pui32Dest = &__ramfunct_start__; pui32Dest < &__ramfunct_end__;)
    {
        *pui32Dest++ = *pui32Src++;
    }

    // Initialize .bss to zero
    bs = &__bss_start__;
    be = &__bss_end__;
    while (bs < be)
    {
        *bs = 0;
        bs++;
    }

    /*
     * System initialization routine can be called here, but it's not
     * required for MSPM0.
     */
    // SystemInit();

    //
    // Call the application's entry point.
    //
    main();

    while (1)
        ;

    //
    // If we ever return signal Error
    //
    HardFault_Handler();
}

/* This is the code that gets called when the processor receives an unexpected  */
/* interrupt.  This simply enters an infinite loop, preserving the system state */
/* for examination by a debugger.                                               */
void Default_Handler(void)
{
    /* Enter an infinite loop. */
    while (1)
    {
    }
}
