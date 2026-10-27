# README

This is a fork of FreeRTOS-Kernel for integration in TI SDKs.

## Original code location

[FreeRTOS Kernel Github](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/V11.2.0)

## Summary of changes done on top of the fork

- Removed all folders in `portable` except `Common`, `MemMang` and following ports:-
  - `GCC/ARM_CM33_NTZ`
  - `IAR/ARM_CM33_NTZ`
  - FreeRTOS ports to TI CPUs (which doesn't use upstream ports) are kept in the SDK
- Removed all folders in `examples` except `template_configuration`.
  - `template_configuration` holds a default `FreeRTOSConfig.h` to act as reference to
    new ports
- Remove FreeRTOS-Kernel provided `CMakeLists.txt`.
  - TI SDK builds the FreeRTOS-Kernel using its own build system.
- Removed `.url` files since some links are broken
- Renamed original `README.md` to `FreeRTOS-Kernel-README.md`
- Updated `SysTick_Handler` in following port files to clear COUNT FLAG in SysTick CTRL register.
  - `portable/GCC/ARM_CM33_NTZ/non_secure/port.c`
  - `portable/IAR/ARM_CM33_NTZ/non_secure/port.c`
- For any additional changes on top of above, see git history.
