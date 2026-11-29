/*
 * Custom linker script for the FreeRTOS MPU demo (AM13E230X, M33, TI ARM Clang).
 */

-uinterruptVectors
--stack_size=0x1000
--heap_size=0x1000

MEMORY
{
    // AM13E23019
    RAM_S           : ORIGIN = 0x20000000 , LENGTH = 0x18000    // RAM Optimized for data access
    RAM_C           : ORIGIN = 0x00C18000 , LENGTH = 0x8000     // RAM Optimized for code execution. SRAM3 is mapped to C-BUS by default.
    FLASH_BANK0     : ORIGIN = 0x00000000 , LENGTH = 0x40000
    FLASH_BANK1     : ORIGIN = 0x00040000 , LENGTH = 0x40000
    EPI_SDRAM_CODE  : ORIGIN = 0x80000000 , LENGTH = 0x10000  // EPI-mapped SDRAM code execution region (64 KB)
    EPI_SDRAM_DATA  : ORIGIN = 0x80020000 , LENGTH = 0x1000   // EPI-mapped SDRAM uninitialized data region (4 KB)


    // AM13E23018
    // RAM_S       : ORIGIN = 0x20000000 , LENGTH = 0x18000    // RAM Optimized for data access
    // RAM_C       : ORIGIN = 0x00C18000 , LENGTH = 0x8000     // RAM Optimized for code execution. SRAM3 is mapped to C-BUS by default.
    // FLASH_BANK0 : ORIGIN = 0x00000000 , LENGTH = 0x20000
    // FLASH_BANK1 : ORIGIN = 0x00040000 , LENGTH = 0x20000


    // AM13E23017
    // RAM_S       : ORIGIN = 0x20000000 , LENGTH = 0x10000    // RAM Optimized for data access
    // FLASH_BANK0 : ORIGIN = 0x00000000 , LENGTH = 0x10000
    // FLASH_BANK1 : ORIGIN = 0x00040000 , LENGTH = 0x10000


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

    /*
     * .sdram_code — code that runs from EPI-mapped SDRAM.
     * LOAD address is in Flash (copied by memcpy in main after SDRAM init).
     * RUN  address is in EPI_SDRAM_CODE .
     * Linker symbols used by memcpy() in main.c:
     *   sdram_code_loadstart : Flash address of section bytes
     *   sdram_code_loadsize  : Size in bytes
     *   sdram_code_runstart  : SDRAM run address
     *   sdram_code_runsize   : Size at run time
     */
    .sdram_code   : LOAD = FLASH_BANK0, palign(8),
                    RUN  = EPI_SDRAM_CODE,
                    LOAD_START(sdram_code_loadstart),
                    LOAD_SIZE(sdram_code_loadsize),
                    RUN_START(sdram_code_runstart),
                    RUN_SIZE(sdram_code_runsize)

    /*
     * .sdram_data — uninitialized buffer in SDRAM .
     * type = NOLOAD, means any global variables in this regions
     * are not initialized by the C run-time and application needs
     * to initialize in code before using these globals
     */
    .sdram_data   : type = NOLOAD, > EPI_SDRAM_DATA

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
