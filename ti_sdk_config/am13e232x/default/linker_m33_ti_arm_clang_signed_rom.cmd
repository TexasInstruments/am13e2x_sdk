-uinterruptVectors
--stack_size=0x1000
--heap_size=0x1000
--no_warnings

MEMORY
{
    // AM13E23019
    RAM_S           : ORIGIN = 0x20000000 , LENGTH = 0x20000    // RAM Optimized for data access
    RAM_C           : ORIGIN = 0x00C20000 , LENGTH = 0x10000     // RAM Optimized for code execution. SRAM3 is mapped to C-BUS by default.
    SIGNATURE_HEADER: ORIGIN = 0x00000000 , LENGTH = 0x80
    FLASH_BANK0     : ORIGIN = 0x00000080 , LENGTH = 0x3FF80
    FLASH_BANK1     : ORIGIN = 0x00040000 , LENGTH = 0x40000

    // NONMAIN Flash
    BCR_CONFIG : origin = 0x60100800, length = 0x00000150
    BSL_CONFIG : origin = 0x60100C00, length = 0x00000050
}

SECTIONS
{
    .data         : > RAM_S
    .bss          : > RAM_S
    .sysmem       : > RAM_S
    .stack        : > RAM_S
    .vtable       : > RAM_S

    /* Sections and GROUPs below are ordered to ensure .trailer is placed last in
     * FLASH_BANK0, as required by the signing tool which uses it as the final
     * cryptographic boundary. */

    .header       : > SIGNATURE_HEADER
    .intvecs      : > 0x80

    GROUP : LOAD = FLASH_BANK0 ,palign(8)
            RUN = RAM_C
    {
        .TI.ramfunc   : table(BINIT)
    }


    GROUP : LOAD = FLASH_BANK0
    {
        .binit        : palign(8)
        .text         : palign(8)
        .cinit        : palign(8)
        .rodata       : palign(8)
        .trailer
    }


    /* LLVM code coverage profiling counter sections */
    GROUP :
    {
        __llvm_prf_cnts
        __llvm_prf_bits
    } > RAM_S

    /* Boot Configuration structures in NONMAIN Flash */
    .BCRConfig  : > BCR_CONFIG
    .BSLConfig  : > BSL_CONFIG
}
