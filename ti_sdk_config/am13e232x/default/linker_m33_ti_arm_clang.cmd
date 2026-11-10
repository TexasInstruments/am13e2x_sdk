-uinterruptVectors
--stack_size=0x1000
--heap_size=0x1000

MEMORY
{
    // AM13E232x9x
    RAM_S           : ORIGIN = 0x20000000 , LENGTH = 0x20000    // RAM Optimized for data access
    RAM_C           : ORIGIN = 0x00C20000 , LENGTH = 0x10000    // RAM Optimized for code execution. SRAM4 and SRAM5 is mapped to C-BUS by default.
    FLASH_BANK0     : ORIGIN = 0x00000000 , LENGTH = 0x40000
    FLASH_BANK1     : ORIGIN = 0x00040000 , LENGTH = 0x40000

    // AM13E23218x
    // FLASH_BANK0     : ORIGIN = 0x00000000 , LENGTH = 0x20000
    // FLASH_BANK1     : ORIGIN = 0x00040000 , LENGTH = 0x20000

    // NONMAIN Flash
    BCR_CONFIG : origin = 0x60100800, length = 0x00000150
    BSL_CONFIG : origin = 0x60100C00, length = 0x00000050
}

SECTIONS
{

    .intvecs      : > 0
    .text         : > FLASH_BANK0 | FLASH_BANK1, palign(8)
    .cinit        : > FLASH_BANK0, palign(8)
    .rodata       : > FLASH_BANK0, palign(8)
    .data         : > RAM_S
    .bss          : > RAM_S
    .sysmem       : > RAM_S
    .stack        : > RAM_S
    .vtable       : > RAM_S
    .binit        : > FLASH_BANK0, palign(8)
    .TI.ramfunc   : load = FLASH_BANK0, palign(8), run=RAM_C, table(BINIT)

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
