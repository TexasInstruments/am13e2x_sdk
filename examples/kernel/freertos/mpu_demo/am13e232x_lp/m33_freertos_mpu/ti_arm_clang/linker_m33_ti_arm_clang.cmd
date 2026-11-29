/*
 * Custom linker script for the FreeRTOS MPU demo (AM13E232X, M33, TI ARM Clang).
 */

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

    /* FreeRTOS MPU region: privileged kernel code. */
    .privileged_functions : palign(32)
    {
        . = align(32);
        __privileged_functions_start__ = .;
        *(privileged_functions)
        . = align(32);
        /* End address must be the last address in the region. */
        __privileged_functions_end__ = . - 1;
    } > FLASH_BANK0 | FLASH_BANK1

    /* FreeRTOS MPU region: system call wrappers. */
    .freertos_system_calls : palign(32)
    {
        . = align(32);
        __syscalls_flash_start__ = .;
        *(freertos_system_calls)
        . = align(32);
        /* End address must be the last address in the region. */
        __syscalls_flash_end__ = . - 1;
    } > FLASH_BANK0

    /* Unprivileged flash: GROUP keeps marker symbols contiguous with the sections they bound. */

     GROUP :
    {
        .unprivileged_flash_start_marker : palign(32)
        {
            . = align(32);
            __unprivileged_flash_start__ = .;
        }

        .binit        : palign(8)
        .text         : palign(8)
        .cinit        : palign(8)
        .rodata       : palign(8)

        .unprivileged_flash_end_marker : palign(32)
        {
            . = align(32);
            /* End address must be the last address in the region. */
            __unprivileged_flash_end__ = . - 1;
        }
    } > FLASH_BANK0 | FLASH_BANK1

    /*
     * FreeRTOS MPU demo user text sections — placed in FLASH
     */
    .text.mpu_demo.user1 : palign(32)
    {
        . = align(32);
        __TEXT_MPU_DEMO_USER1_START = .;
        *(.text.mpu_demo.user1)
        . = align(32);
        __TEXT_MPU_DEMO_USER1_END = .;
    } > FLASH_BANK0 | FLASH_BANK1

    .text.mpu_demo.user2 : palign(32)
    {
        . = align(32);
        __TEXT_MPU_DEMO_USER2_START = .;
        *(.text.mpu_demo.user2)
        . = align(32);
        __TEXT_MPU_DEMO_USER2_END = .;
    } > FLASH_BANK0 | FLASH_BANK1

    /* FreeRTOS MPU region: privileged kernel data. */
    .privileged_data : palign(32)
    {
        . = align(32);
        __privileged_sram_start__ = .;
        *(privileged_data)
        . = align(32);
        /* End address must be the last address in the region. */
        __privileged_sram_end__ = . - 1;
    } > RAM_S

    /* Unprivileged SRAM: covers all app data/bss. Mapped as a single MPU region shared by all user tasks. */
    .unprivileged_data : palign(32)
    {
        . = align(32);
        __unprivileged_sram_start__ = .;
        *(.data*)
        *(.bss*)
        *(.common)
        . = align(32);
        __unprivileged_sram_end__ = . - 1;
    } > RAM_S

    /* User task stacks — placed outside unprivileged SRAM so the auto-assigned stack region
     * does not overlap the unprivileged SRAM region. */
    .mpu_demo_stacks : palign(32)
    {
        . = align(32);
        *(.mpu_demo_stacks)
        . = align(32);
    } > RAM_S

    .sysmem       : > RAM_S
    .stack        : > RAM_S
    .vtable       : > RAM_S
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
