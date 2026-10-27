# README

FreeRTOS Upstream port - ARM Cortex M33 NTZ for GCC is used.

## Upstream Port Path

`source/kernel/freertos/FreeRTOS_Kernel/portable/GCC/ARM_CM33_NTZ`

## Notes

CMake build checks for existence of this parent folder path (`source/kernel/freertos/portable/ti_arm_clang/m33`) to
enable `TI_SDK_INCLUDE_FREERTOS` CMake flag. Hence this folder is mandatory even though upstream port is used.
