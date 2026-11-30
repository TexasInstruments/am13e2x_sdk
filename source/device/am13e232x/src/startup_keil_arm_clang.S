;//*****************************************************************************
;//
;// Copyright (C) 2026 Texas Instruments Incorporated - http://www.ti.com/
;//
;// Redistribution and use in source and binary forms, with or without
;// modification, are permitted provided that the following conditions
;// are met:
;//
;//  Redistributions of source code must retain the above copyright
;//  notice, this list of conditions and the following disclaimer.
;//
;//  Redistributions in binary form must reproduce the above copyright
;//  notice, this list of conditions and the following disclaimer in the
;//  documentation and/or other materials provided with the
;//  distribution.
;//
;//  Neither the name of Texas Instruments Incorporated nor the names of
;//  its contributors may be used to endorse or promote products derived
;//  from this software without specific prior written permission.
;//
;// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
;// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
;// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
;// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
;// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
;// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
;// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
;// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
;// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
;// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
;// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
;//
;//
;//****************************************************************************
;//-------- <<< Use Configuration Wizard in Context Menu >>> ------------------
;*/

; <h> Stack Configuration
;   <o> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Stack_Size      EQU     0x00001000

                AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size
__initial_sp


; <h> Heap Configuration
;   <o>  Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Heap_Size       EQU     0x00001000

                AREA    HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit


                PRESERVE8
                THUMB


; Vector Table Mapped to Address 0 at Reset

                AREA    RESET, DATA, READONLY
                EXPORT  __Vectors
                EXPORT  __Vectors_End
                EXPORT  __Vectors_Size

__Vectors       DCD     __initial_sp              ; Top of Stack
                DCD     Reset_Handler             ; Reset Handler
                DCD     NMI_Handler               ; NMI Handler
                DCD     HardFault_Handler         ; Hard Fault Handler
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     SVC_Handler               ; SVCall Handler
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     PendSV_Handler            ; PendSV Handler
                DCD     SysTick_Handler           ; SysTick Handler

                ; External Interrupts
                DCD     PMCU_IRQHandler           ; PMCU interrupt handler
                DCD     Debug_IRQHandler          ; Debug interrupt handler
                DCD     Flash_IRQHandler          ; Flash interrupt handler
                DCD     WWDT0_IRQHandler          ; WWDT0 interrupt handler
                DCD     GPIO0_IRQHandler          ; GPIO0 interrupt handler
                DCD     GPIO1_IRQHandler          ; GPIO1 interrupt handler
                DCD     GPIO2_IRQHandler          ; GPIO2 interrupt handler
                DCD     GPIO3_IRQHandler          ; GPIO3 interrupt handler
                DCD     ADC0_INT1_IRQHandler      ; ADC0_INT1 interrupt handler
                DCD     ADC0_INT2_IRQHandler      ; ADC0_INT2 interrupt handler
                DCD     ADC0_INT3_IRQHandler      ; ADC0_INT3 interrupt handler
                DCD     ADC0_INT4_IRQHandler      ; ADC0_INT4 interrupt handler
                DCD     ADC0_EVT_IRQHandler     ; ADC0_EVT interrupt handler
                DCD     ADC1_INT1_IRQHandler      ; ADC1_INT1 interrupt handler
                DCD     ADC1_INT2_IRQHandler      ; ADC1_INT2 interrupt handler
                DCD     ADC1_INT3_IRQHandler      ; ADC1_INT3 interrupt handler
                DCD     ADC1_INT4_IRQHandler      ; ADC1_INT4 interrupt handler
                DCD     ADC1_EVT_IRQHandler     ; ADC1_EVT interrupt handler
                DCD     ADC2_INT1_IRQHandler      ; ADC2_INT1 interrupt handler
                DCD     ADC2_INT2_IRQHandler      ; ADC2_INT2 interrupt handler
                DCD     ADC2_INT3_IRQHandler      ; ADC2_INT3 interrupt handler
                DCD     ADC2_INT4_IRQHandler      ; ADC2_INT4 interrupt handler
                DCD     ADC2_EVT_IRQHandler     ; ADC2_EVT interrupt handler
                DCD     MCAN0_IRQHandler           ; MCAN interrupt handler
                DCD     MCPWM0_IRQHandler     ; MCPWM0_INT interrupt handler
                DCD     MCPWM1_IRQHandler     ; MCPWM1_INT interrupt handler
                DCD     MCPWM2_IRQHandler     ; MCPWM2_INT interrupt handler
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     ECAP0_IRQHandler          ; ECAP0 interrupt handler
                DCD     ECAP1_IRQHandler          ; ECAP1 interrupt handler
                DCD     EQEP0_IRQHandler          ; EQEP0 interrupt handler
                DCD     EQEP1_IRQHandler          ; EQEP1 interrupt handler
                DCD     0                         ; Reserved
                DCD     UC0_IRQHandler            ; UC0 interrupt handler
                DCD     UC1_IRQHandler            ; UC1 interrupt handler
                DCD     UC2_IRQHandler            ; UC2 interrupt handler
                DCD     UC3_IRQHandler            ; UC3 interrupt handler
                DCD     UC4_IRQHandler            ; UC4 interrupt handler
                DCD     UC5_IRQHandler            ; UC5 interrupt handler
                DCD     DMA0_IRQHandler            ; DMA interrupt handler
                DCD     TINIE_LITE_IRQHandler     ; TINIE_LITE interrupt handler
                DCD     0                         ; Reserved
                DCD     AES_IRQHandler ; AES_INT_EVENT0 interrupt handler
                DCD     TIMG4_0_IRQHandler        ; TIMG4_0 interrupt handler
                DCD     TIMG12_0_IRQHandler       ; TIMG12_0 interrupt handler
                DCD     TMU_LUF_IRQHandler    ; TMU_LUF_INT interrupt handler
                DCD     TMU_LVF_IRQHandler    ; TMU_LVF_INT interrupt handler
                DCD     MCAN1_IRQHandler          ; MCAN1 interrupt handler
                DCD     ECAP2_IRQHandler          ; ECAP2 interrupt handler
                DCD     EPWM0_IRQHandler      ; EPWM0_INT interrupt handler
                DCD     EPWM0_TZ_IRQHandler   ; EPWM0_TZ_INT interrupt handler
                DCD     EPWM1_IRQHandler      ; EPWM1_INT interrupt handler
                DCD     EPWM1_TZ_IRQHandler   ; EPWM1_TZ_INT interrupt handler
                DCD     EPWM2_IRQHandler      ; EPWM2_INT interrupt handler
                DCD     EPWM2_TZ_IRQHandler   ; EPWM2_TZ_INT interrupt handler
                DCD     EPWM3_IRQHandler      ; EPWM3_INT interrupt handler
                DCD     EPWM3_TZ_IRQHandler   ; EPWM3_TZ_INT interrupt handler
                DCD     EPWM4_IRQHandler      ; EPWM4_INT interrupt handler
                DCD     EPWM4_TZ_IRQHandler   ; EPWM4_TZ_INT interrupt handler
                DCD     EPWM5_IRQHandler      ; EPWM5_INT interrupt handler
                DCD     EPWM5_TZ_IRQHandler   ; EPWM5_TZ_INT interrupt handler
                DCD     SDFM0_IRQHandler          ; SDFM0 interrupt handler
                DCD     SDFM0DR1_IRQHandler       ; SDFM0DR1 interrupt handler
                DCD     SDFM0DR2_IRQHandler       ; SDFM0DR2 interrupt handler
                DCD     SDFM0DR3_IRQHandler       ; SDFM0DR3 interrupt handler
                DCD     SDFM0DR4_IRQHandler       ; SDFM0DR4 interrupt handler
                DCD     FSITXA_INT1_IRQHandler    ; FSITXA_INT1 interrupt handler
                DCD     FSITXA_INT2_IRQHandler    ; FSITXA_INT2 interrupt handler
                DCD     FSIRXA_INT1_IRQHandler    ; FSIRXA_INT1 interrupt handler
                DCD     FSIRXA_INT2_IRQHandler    ; FSIRXA_INT2 interrupt handler
                DCD     ECAT_INTn_IRQHandler      ; ECAT_INTn interrupt handler
                DCD     ECAT_SYNC0_IRQHandler     ; ECAT_SYNC0 interrupt handler
                DCD     ECAT_SYNC1_IRQHandler     ; ECAT_SYNC1 interrupt handler
                DCD     ECAT_RST_IRQHandler       ; ECAT_RST interrupt handler
                DCD     HRCAP2_IRQHandler         ; HRCAP2 interrupt handler
__Vectors_End

__Vectors_Size  EQU     __Vectors_End - __Vectors

                AREA    |.text|, CODE, READONLY


; Reset Handler

Reset_Handler   PROC
                EXPORT  Reset_Handler             [WEAK]
                IMPORT  SystemInit
                IMPORT  __main
                LDR     R0, =SystemInit
                BLX     R0
                LDR     R0, =__main
                BX      R0
                ENDP


; Dummy Exception Handlers (infinite loops which can be modified)

NMI_Handler     PROC
                EXPORT  NMI_Handler               [WEAK]
                B       .
                ENDP
HardFault_Handler\
                PROC
                EXPORT  HardFault_Handler         [WEAK]

                ; Keil compiler assumes semihosting-based printf by default
                ;
                ; From reset, we see following call chain:
                ; Reset_Handler -> __main -> __scatterload -> __rt_entry_sh -> __rt_lib_init ->
                ; _initio -> freopen -> ... -> _sys_open -> BKPT #0xAB
                ;
                ; If program runs above sequence without Debugger connection, we enter HardFault
                ; To avoid above, Segger has documented workaround:
                ; HardFault_Handler skips Breakpoint if BKPT #0xAB

                ; Copy previously selected stack pointer to R0
                TST     LR, #4                  ; Check EXC_RETURN in Link register bit 2
                ITE     EQ
                MRSEQ   R0, MSP                 ; Stacking was using MSP
                MRSNE   R0, PSP                 ; Stacking was using PSP

                ; Check if HardFault has been caused by software break (HFSR.DEBUGEVT)
                ; Otherwise stay in HardFault handler
                LDR     R1, =0xE000ED2C         ; NVIC_HFSR
                LDR     R2, [R1]
                LSLS    R2, R2, #1              ; Shift bit 31 into carry
Fault_Loop
                BCC     Fault_Loop              ; Carry == 0: HardFault caused by other reason, stay here

                ; Reset HardFault status
                STR     R2, [R1]                ; Write back to NVIC_HFSR

                ; Modify return address to return to next instruction after BKPT
                LDR     R1, [R0, #24]           ; R0 == Current SP, stacked PC is at offset 24
                ADDS    R1, #2                  ; BKPT is a 16-bit instruction
                STR     R1, [R0, #24]           ; *(pStack + 6u) += 2u

                ; Return
                BX      LR

                ENDP

SVC_Handler     PROC
                EXPORT  SVC_Handler               [WEAK]
                B       .
                ENDP
PendSV_Handler  PROC
                EXPORT  PendSV_Handler            [WEAK]
                B       .
                ENDP
SysTick_Handler PROC
                EXPORT  SysTick_Handler           [WEAK]
                B       .
                ENDP

Default_Handler PROC
                EXPORT  Default_Handler           [WEAK]
				EXPORT  PMCU_IRQHandler           [WEAK]
                EXPORT  Debug_IRQHandler          [WEAK]
                EXPORT  Flash_IRQHandler          [WEAK]
                EXPORT  WWDT0_IRQHandler          [WEAK]
                EXPORT  GPIO0_IRQHandler          [WEAK]
                EXPORT  GPIO1_IRQHandler          [WEAK]
                EXPORT  GPIO2_IRQHandler          [WEAK]
                EXPORT  GPIO3_IRQHandler          [WEAK]
                EXPORT  ADC0_INT1_IRQHandler      [WEAK]
                EXPORT  ADC0_INT2_IRQHandler      [WEAK]
                EXPORT  ADC0_INT3_IRQHandler      [WEAK]
                EXPORT  ADC0_INT4_IRQHandler      [WEAK]
                EXPORT  ADC0_EVT_IRQHandler     [WEAK]
                EXPORT  ADC1_INT1_IRQHandler      [WEAK]
                EXPORT  ADC1_INT2_IRQHandler      [WEAK]
                EXPORT  ADC1_INT3_IRQHandler      [WEAK]
                EXPORT  ADC1_INT4_IRQHandler      [WEAK]
                EXPORT  ADC1_EVT_IRQHandler     [WEAK]
                EXPORT  ADC2_INT1_IRQHandler      [WEAK]
                EXPORT  ADC2_INT2_IRQHandler      [WEAK]
                EXPORT  ADC2_INT3_IRQHandler      [WEAK]
                EXPORT  ADC2_INT4_IRQHandler      [WEAK]
                EXPORT  ADC2_EVT_IRQHandler     [WEAK]
                EXPORT  MCAN0_IRQHandler           [WEAK]
                EXPORT  MCPWM0_IRQHandler     [WEAK]
                EXPORT  MCPWM1_IRQHandler     [WEAK]
                EXPORT  MCPWM2_IRQHandler     [WEAK]
                EXPORT  ECAP0_IRQHandler          [WEAK]
                EXPORT  ECAP1_IRQHandler          [WEAK]
                EXPORT  EQEP0_IRQHandler          [WEAK]
                EXPORT  EQEP1_IRQHandler          [WEAK]
                EXPORT  UC0_IRQHandler            [WEAK]
                EXPORT  UC1_IRQHandler            [WEAK]
                EXPORT  UC2_IRQHandler            [WEAK]
                EXPORT  UC3_IRQHandler            [WEAK]
                EXPORT  UC4_IRQHandler            [WEAK]
                EXPORT  UC5_IRQHandler            [WEAK]
                EXPORT  DMA0_IRQHandler            [WEAK]
                EXPORT  TINIE_LITE_IRQHandler     [WEAK]
                EXPORT  AES_IRQHandler [WEAK]
                EXPORT  TIMG4_0_IRQHandler        [WEAK]
                EXPORT  TIMG12_0_IRQHandler       [WEAK]
                EXPORT  TMU_LUF_IRQHandler    [WEAK]
                EXPORT  TMU_LVF_IRQHandler    [WEAK]
                EXPORT  MCAN1_IRQHandler          [WEAK]
                EXPORT  ECAP2_IRQHandler          [WEAK]
                EXPORT  EPWM0_IRQHandler      [WEAK]
                EXPORT  EPWM0_TZ_IRQHandler   [WEAK]
                EXPORT  EPWM1_IRQHandler      [WEAK]
                EXPORT  EPWM1_TZ_IRQHandler   [WEAK]
                EXPORT  EPWM2_IRQHandler      [WEAK]
                EXPORT  EPWM2_TZ_IRQHandler   [WEAK]
                EXPORT  EPWM3_IRQHandler      [WEAK]
                EXPORT  EPWM3_TZ_IRQHandler   [WEAK]
                EXPORT  EPWM4_IRQHandler      [WEAK]
                EXPORT  EPWM4_TZ_IRQHandler   [WEAK]
                EXPORT  EPWM5_IRQHandler      [WEAK]
                EXPORT  EPWM5_TZ_IRQHandler   [WEAK]
                EXPORT  SDFM0_IRQHandler          [WEAK]
                EXPORT  SDFM0DR1_IRQHandler       [WEAK]
                EXPORT  SDFM0DR2_IRQHandler       [WEAK]
                EXPORT  SDFM0DR3_IRQHandler       [WEAK]
                EXPORT  SDFM0DR4_IRQHandler       [WEAK]
                EXPORT  FSITXA_INT1_IRQHandler    [WEAK]
                EXPORT  FSITXA_INT2_IRQHandler    [WEAK]
                EXPORT  FSIRXA_INT1_IRQHandler    [WEAK]
                EXPORT  FSIRXA_INT2_IRQHandler    [WEAK]
                EXPORT  ECAT_INTn_IRQHandler      [WEAK]
                EXPORT  ECAT_SYNC0_IRQHandler     [WEAK]
                EXPORT  ECAT_SYNC1_IRQHandler     [WEAK]
                EXPORT  ECAT_RST_IRQHandler       [WEAK]
                EXPORT  HRCAP2_IRQHandler         [WEAK]

PMCU_IRQHandler
Debug_IRQHandler
Flash_IRQHandler
WWDT0_IRQHandler
GPIO0_IRQHandler
GPIO1_IRQHandler
GPIO2_IRQHandler
GPIO3_IRQHandler
ADC0_INT1_IRQHandler
ADC0_INT2_IRQHandler
ADC0_INT3_IRQHandler
ADC0_INT4_IRQHandler
ADC0_EVT_IRQHandler
ADC1_INT1_IRQHandler
ADC1_INT2_IRQHandler
ADC1_INT3_IRQHandler
ADC1_INT4_IRQHandler
ADC1_EVT_IRQHandler
ADC2_INT1_IRQHandler
ADC2_INT2_IRQHandler
ADC2_INT3_IRQHandler
ADC2_INT4_IRQHandler
ADC2_EVT_IRQHandler
MCAN0_IRQHandler
MCPWM0_IRQHandler
MCPWM1_IRQHandler
MCPWM2_IRQHandler
ECAP0_IRQHandler
ECAP1_IRQHandler
EQEP0_IRQHandler
EQEP1_IRQHandler
UC0_IRQHandler
UC1_IRQHandler
UC2_IRQHandler
UC3_IRQHandler
UC4_IRQHandler
UC5_IRQHandler
DMA0_IRQHandler
TINIE_LITE_IRQHandler
AES_IRQHandler
TIMG4_0_IRQHandler
TIMG12_0_IRQHandler
TMU_LUF_IRQHandler
TMU_LVF_IRQHandler
MCAN1_IRQHandler
ECAP2_IRQHandler
EPWM0_IRQHandler
EPWM0_TZ_IRQHandler
EPWM1_IRQHandler
EPWM1_TZ_IRQHandler
EPWM2_IRQHandler
EPWM2_TZ_IRQHandler
EPWM3_IRQHandler
EPWM3_TZ_IRQHandler
EPWM4_IRQHandler
EPWM4_TZ_IRQHandler
EPWM5_IRQHandler
EPWM5_TZ_IRQHandler
SDFM0_IRQHandler
SDFM0DR1_IRQHandler
SDFM0DR2_IRQHandler
SDFM0DR3_IRQHandler
SDFM0DR4_IRQHandler
FSITXA_INT1_IRQHandler
FSITXA_INT2_IRQHandler
FSIRXA_INT1_IRQHandler
FSIRXA_INT2_IRQHandler
ECAT_INTn_IRQHandler
ECAT_SYNC0_IRQHandler
ECAT_SYNC1_IRQHandler
ECAT_RST_IRQHandler
HRCAP2_IRQHandler

                B       .
                ENDP

                ALIGN


; User Initial Stack & Heap

                IF      :DEF:__MICROLIB

                EXPORT  __initial_sp
                EXPORT  __heap_base
                EXPORT  __heap_limit

                ELSE

                IMPORT  __use_two_region_memory
                EXPORT  __user_initial_stackheap

__user_initial_stackheap PROC
                LDR     R0, =  Heap_Mem
                LDR     R1, =(Stack_Mem + Stack_Size)
                LDR     R2, = (Heap_Mem +  Heap_Size)
                LDR     R3, = Stack_Mem
                BX      LR
                ENDP

                ALIGN

                ENDIF


                END
