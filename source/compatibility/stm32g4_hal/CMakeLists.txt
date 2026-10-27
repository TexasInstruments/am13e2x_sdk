#
# TARGET and TI_SDK_CONFIG must be set before including this CMake file
#
# All files should be specified relative to CMAKE_CURRENT_LIST_DIR which holds path to current cmake file
#
set(TARGET stm32g4_hal_${TI_SDK_CONFIG})

add_library(${TARGET})

target_link_libraries(${TARGET} PUBLIC driverlib_${TI_SDK_CONFIG} hal_${TI_SDK_CONFIG} arch_${TI_SDK_CONFIG})

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/STM32G4xx_HAL_Driver/Inc ${CMAKE_CURRENT_LIST_DIR}/BSP/STM32G4xx_Nucleo/)

target_sources(${TARGET}
               PRIVATE ${CMAKE_CURRENT_LIST_DIR}/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal.c
                       ${CMAKE_CURRENT_LIST_DIR}/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_gpio.c
                       ${CMAKE_CURRENT_LIST_DIR}/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_dma.c
                       ${CMAKE_CURRENT_LIST_DIR}/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_spi.c
                       ${CMAKE_CURRENT_LIST_DIR}/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_uart.c)

ti_sdk_library_post_build_steps(${TARGET})
