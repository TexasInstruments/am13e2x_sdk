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

    /* AM13E232x9x - MCUBoot Configuration */
    RAM_S           : ORIGIN = 0x20000000 , LENGTH = 0x20000    /* RAM Optimized for data access */
    RAM_C           : ORIGIN = 0x00C20000 , LENGTH = 0x10000    /* RAM Optimized for code execution. SRAM4 and SRAM5 is mapped to C-BUS by default. */
    FLASH_AREA_BOOTLOADER     : ORIGIN = 0x00000000 , LENGTH = 0x10000
    SIGNATURE_HEADER : ORIGIN = 0x00010000 , LENGTH = 0x20       /* MCUBoot header (32 bytes) */
    FLASH_AREA_PRIMARY_SLOT     : ORIGIN = 0x00010020 , LENGTH = 0x2FFE0
    FLASH_AREA_BOOTLOADER_BACKUP : ORIGIN = 0x00040000 , LENGTH = 0x10000
    FLASH_AREA_SECONDARY_SLOT     : ORIGIN = 0x00050000 , LENGTH = 0x30000

}


/* Note: SRAM length must match MPPC/MEMSS config! Please edit it manually. */

REGION_ALIAS("REGION_TEXT", FLASH_AREA_PRIMARY_SLOT);
REGION_ALIAS("REGION_PREINIT_ARRAY", FLASH_AREA_PRIMARY_SLOT);
REGION_ALIAS("REGION_INIT_ARRAY", FLASH_AREA_PRIMARY_SLOT);
REGION_ALIAS("REGION_FINI_ARRAY", FLASH_AREA_PRIMARY_SLOT);
REGION_ALIAS("REGION_BSS", RAM_S);
REGION_ALIAS("REGION_NOINIT", RAM_S);
REGION_ALIAS("REGION_DATA", RAM_S);
REGION_ALIAS("REGION_STACK", RAM_S);
REGION_ALIAS("REGION_HEAP", RAM_S);
REGION_ALIAS("REGION_TEXT_RAM", RAM_C);
REGION_ALIAS("REGION_ARM_EXIDX", FLASH_AREA_PRIMARY_SLOT);
REGION_ALIAS("REGION_ARM_EXTAB", FLASH_AREA_PRIMARY_SLOT);


/* Define output sections */
SECTIONS
{
    /* section for the interrupt vector area                                 */
    _intvecs_base_address = 0x00010100;

    /* Anchor for the start of the signed image. The signed image is cut from the ELF with objcopy -O binary
     * and signed with a 32-byte header, so the first byte of the cut has to be at 0x10020. objcopy drops a
     * leading gap, which would move the vector table down to 0x10020 in the signed .bin. This section is a
     * single 0xFF byte at 0x10020. The rest of the gap up to the vector table (0x10100) is left free and is
     * filled by objcopy --gap-fill when it is not used. */
    .hdr_pad ORIGIN(FLASH_AREA_PRIMARY_SLOT) : AT (ORIGIN(FLASH_AREA_PRIMARY_SLOT)) {
        BYTE(0xFF)
    } > REGION_TEXT

    .intvecs (_intvecs_base_address) : AT (_intvecs_base_address) {
        KEEP (*(.intvecs))
    } > REGION_TEXT

    PROVIDE (_vtable_base_address =
        DEFINED(_vtable_base_address) ? _vtable_base_address : 0x20000000);

    .vtable (_vtable_base_address) (NOLOAD) : AT (_vtable_base_address) {
        KEEP (*(.vtable))
    } > REGION_DATA

    /* MCUBoot header section - must be first for signing */
    .header : {
        KEEP (*(.header))
    } > SIGNATURE_HEADER AT> SIGNATURE_HEADER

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

    /* MCUBoot trailer section - placed last in FLASH_AREA_PRIMARY_SLOT
       as required by the signing tool which uses it as the final cryptographic boundary. */
    .trailer : ALIGN(8) {
        KEEP (*(.trailer))
    } > FLASH_AREA_PRIMARY_SLOT AT> FLASH_AREA_PRIMARY_SLOT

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
}