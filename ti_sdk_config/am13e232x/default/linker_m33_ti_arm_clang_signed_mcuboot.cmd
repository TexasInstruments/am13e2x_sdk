-uinterruptVectors
--stack_size=0x1000
--heap_size=0x1000

INTVECS_ADDR = 0x00010100;

MEMORY
{
    // AM13E23019
    RAM_S           : ORIGIN = 0x20000000 , LENGTH = 0x20000    // RAM Optimized for data access
    RAM_C           : ORIGIN = 0x00C20000 , LENGTH = 0x10000     // RAM Optimized for code execution. SRAM3 is mapped to C-BUS by default.
    FLASH_AREA_BOOTLOADER     : ORIGIN = 0x00000000 , LENGTH = 0x10000
    SIGNATURE_HEADER: ORIGIN = 0x00010000 , LENGTH = 0x20       // MCUBoot header (32 bytes)
    FLASH_AREA_PRIMARY_SLOT     : ORIGIN = 0x00010020 , LENGTH = 0x2FFE0
    FLASH_AREA_BOOTLOADER_BACKUP: ORIGIN = 0x00040000 , LENGTH = 0x10000
    FLASH_AREA_SECONDARY_SLOT     : ORIGIN = 0x00050000 , LENGTH = 0x30000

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
     * FLASH_AREA_PRIMARY_SLOT, as required by the signing tool which uses it as the final
     * cryptographic boundary. */

    .header       : > SIGNATURE_HEADER

    /* Anchor for the start of the signed image. The signed image is cut from the ELF with objcopy -O binary,
     * which starts at the lowest address that has content, so the first byte of the cut has to be at 0x10020.
     * An empty output section is discarded by the linker, so this one is a single 0xFF byte at 0x10020.
     * The rest of the gap up to the vector table (0x10100) is left free for other sections (e.g. the
     * .TI.ramfunc load image in debug builds) and is filled by objcopy --gap-fill when it is not used. */
    .img_start    : { . += 1; } fill = 0xFF, > 0x00010020

    .intvecs      : > 0x00010100


    GROUP : LOAD = FLASH_AREA_PRIMARY_SLOT ,palign(8)
            RUN = RAM_C
    {
        .TI.ramfunc   : table(BINIT)
    }




    GROUP : LOAD = FLASH_AREA_PRIMARY_SLOT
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