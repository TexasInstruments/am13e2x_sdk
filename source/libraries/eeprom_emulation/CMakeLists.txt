set(TARGET eeprom_emulation_${TI_SDK_CONFIG})

add_library(${TARGET})

target_sources(${TARGET} PRIVATE core/eeprom_emul_core.c core/algo/eeprom_algo_flitf.c)

if(${TI_SDK_INCLUDE_DRIVERLIB})
    target_sources(${TARGET} PRIVATE interface_crc/eeprom_itf_crc_dl_crcp.c interface_flash/eeprom_itf_flash_dl_flash.c)
endif()

target_include_directories(${TARGET} PUBLIC core)

target_include_directories(${TARGET} PRIVATE core/algo interface_crc interface_flash)

if(${TI_SDK_INCLUDE_DRIVERLIB})
    target_link_libraries(${TARGET} PUBLIC driverlib_${TI_SDK_CONFIG} flashapi_${TI_SDK_CONFIG})
endif()

ti_sdk_library_post_build_steps(${TARGET})
