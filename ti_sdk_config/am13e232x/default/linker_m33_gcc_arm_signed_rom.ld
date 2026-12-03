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

/* Generate a link error if heap and stack don't fit into RAM */
_Min_Heap_Size  = 0x1000;      /* required amount of heap  */
_Min_Stack_Size = 0x1000; /* required amount of stack */


/* Specify the memory areas */

MEMORY
{

    /* AM13E232x9x */
    RAM_S            : ORIGIN = 0x20000000 , LENGTH = 0x20000    /* RAM Optimized for data access */
    RAM_C            : ORIGIN = 0x00C20000 , LENGTH = 0x10000    /* RAM Optimized for code execution. SRAM4 and SRAM5 is mapped to C-BUS by default. */
    SIGNATURE_HEADER : ORIGIN = 0x00000000 , LENGTH = 0x80       /* MCUBoot signature header placeholder */
    FLASH_BANK0      : ORIGIN = 0x00000080 , LENGTH = 0x3FF80    /* Flash Bank 0, after signature header */
    FLASH_BANK1      : ORIGIN = 0x00040000 , LENGTH = 0x40000

    /* NONMAIN Flash */
    BCR_CONFIG       : ORIGIN = 0x60100800 , LENGTH = 0x150
    BSL_CONFIG       : ORIGIN = 0x60100C00 , LENGTH = 0x50

}


/* Note: SRAM length must match MPPC/MEMSS config! Please edit it manually. */

REGION_ALIAS("REGION_TEXT", FLASH_BANK0);
REGION_ALIAS("REGION_PREINIT_ARRAY", FLASH_BANK0);
REGION_ALIAS("REGION_INIT_ARRAY", FLASH_BANK0);
REGION_ALIAS("REGION_FINI_ARRAY", FLASH_BANK0);
REGION_ALIAS("REGION_BSS", RAM_S);
REGION_ALIAS("REGION_NOINIT", RAM_S);
REGION_ALIAS("REGION_DATA", RAM_S);
REGION_ALIAS("REGION_STACK", RAM_S);
REGION_ALIAS("REGION_HEAP", RAM_S);
REGION_ALIAS("REGION_TEXT_RAM", RAM_C);
REGION_ALIAS("REGION_ARM_EXIDX", FLASH_BANK0);
REGION_ALIAS("REGION_ARM_EXTAB", FLASH_BANK0);

/* Define output sections */
SECTIONS
{
    /* MCUBoot signature header placeholder — replaced by signing tool post-build */
    .header (0x00000000) : AT (0x00000000) {
        KEEP (*(.header))
        . = 0x80;
    } > SIGNATURE_HEADER

    /* section for the interrupt vector area                                 */
    _intvecs_base_address = 0x00000080;

    .intvecs (_intvecs_base_address) : AT (_intvecs_base_address) {
        KEEP (*(.intvecs))
    } > REGION_TEXT

    PROVIDE (_vtable_base_address =
        DEFINED(_vtable_base_address) ? _vtable_base_address : 0x20000000);

    .vtable (_vtable_base_address) (NOLOAD) : AT (_vtable_base_address) {
        KEEP (*(.vtable))
    } > REGION_DATA

   .text : {
        CREATE_OBJECT_SYMBOLS
        KEEP (*(.text))
        . = ALIGN(0x8);
        *(.text.*)
        . = ALIGN(0x8);
        KEEP (*(.ctors))
        . = ALIGN(0x8);
        KEEP (*(.dtors))
        . = ALIGN(0x8);
        KEEP (*(.init))
        . = ALIGN(0x8);
        KEEP (*(.fini*))
        . = ALIGN(0x8);
    } > REGION_TEXT AT> REGION_TEXT

    .TI.ramfunc  : {
        __ramfunct_load__ = LOADADDR (.TI.ramfunc  );
        __ramfunct_start__ = .;
       *(.TI.ramfunc  )
       . = ALIGN(0x8);
       __ramfunct_end__ = .;
    } > REGION_TEXT_RAM AT> REGION_TEXT

    .rodata : {
        *(.rodata)
        . = ALIGN(0x8);
        *(.rodata.*)
        . = ALIGN(0x8);
    } > REGION_TEXT AT> REGION_TEXT

    .preinit_array : {
        PROVIDE_HIDDEN (__preinit_array_start = .);
        KEEP (*(.preinit_array*));
        PROVIDE_HIDDEN (__preinit_array_end = .);
    } > REGION_PREINIT_ARRAY AT> REGION_TEXT

    .init_array : {
        . = ALIGN(0x8);
        PROVIDE_HIDDEN (__init_array_start = .);
        KEEP (*(SORT(.init_array.*)))
        KEEP (*(.init_array*))
        PROVIDE_HIDDEN (__init_array_end = .);
    } > REGION_INIT_ARRAY AT> REGION_TEXT

    .fini_array : {
        . = ALIGN(0x8);
        PROVIDE_HIDDEN (__fini_array_start = .);
        KEEP (*(SORT(.fini_array.*)))
        KEEP (*(.fini_array*))
        PROVIDE_HIDDEN (__fini_array_end = .);
        . = ALIGN(0x8);
    } > REGION_FINI_ARRAY AT> REGION_TEXT

    .ARM.exidx : {
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
    } > REGION_ARM_EXIDX AT> REGION_ARM_EXIDX

    .ARM.extab : {
        . = ALIGN(0x8);
        KEEP (*(.ARM.extab* .gnu.linkonce.armextab.*))
         . = ALIGN(0x8);
    } > REGION_ARM_EXTAB AT> REGION_ARM_EXTAB

    __etext = .;

    .data : {
        __data_load__ = LOADADDR (.data);
        __data_start__ = .;
        KEEP (*(.data))
        KEEP (*(.data*))
        . = ALIGN (8);
        __data_end__ = .;
    } > REGION_DATA AT> REGION_TEXT

    .bss : {
        __bss_start__ = .;
        *(.shbss)
        KEEP (*(.bss))
        *(.bss.*)
        *(COMMON)
        . = ALIGN (8);
        __bss_end__ = .;
    } > REGION_BSS AT> REGION_BSS

    .noinit : {
        /* place all symbols in input sections that start with .noinit */
        KEEP(*(*.noinit*))
        . = ALIGN (8);
    } > REGION_NOINIT AT> REGION_NOINIT

    .heap : {
        __heap_start__ = .;
        end = __heap_start__;
        _end = end;
        __end = end;
        KEEP (*(.heap))
        __heap_end__ = .;
        __HeapLimit = __heap_end__;
    } > REGION_HEAP AT> REGION_HEAP

    .stack (NOLOAD) : ALIGN(0x8) {
        _stack = .;
        KEEP(*(.stack))
    } > REGION_STACK AT> REGION_STACK


    __StackTop = ORIGIN(REGION_STACK) + LENGTH(REGION_STACK);
    PROVIDE(__stack = __StackTop);

    /* MCUBoot trailer placeholder — must be last in FLASH_BANK0.
     * Replaced by signing tool post-build. The ALIGN(8) ensures correct
     * placement boundary for the signing tool. */
    .trailer : ALIGN(8) {
        KEEP (*(.trailer))
    } > FLASH_BANK0

    /* Boot Configuration structures in NONMAIN Flash */
    .BCRConfig : {
        KEEP (*(.BCRConfig))
    } > BCR_CONFIG AT> BCR_CONFIG

    .BSLConfig : {
        KEEP (*(.BSLConfig))
    } > BSL_CONFIG AT> BSL_CONFIG
}
