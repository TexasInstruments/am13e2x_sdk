target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/device_support/src/device_init.c ${CMAKE_CURRENT_LIST_DIR}/device_support/src/device_init_${TI_SDK_CPU}.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/arch_cfg/${TI_SDK_CPU}/arch_cpu_cfg.c)

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/arch_cfg)
target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/arch_cfg/${TI_SDK_CPU})
target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/device_support/include)
target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/driverlib_cfg)
target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/Hal_Cfg)
target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/utils_cfg)
target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/libraries_cfg)

include(${CMAKE_CURRENT_LIST_DIR}/board_cfg/board_cfg.cmake)

set(LINKER_SCRIPT_DEFAULT ${CMAKE_CURRENT_LIST_DIR}/linker_${TI_SDK_CPU}_${TI_SDK_CGT}.${TOOLCHAIN_LINKER_SCRIPT_EXT})
set(LINKER_SCRIPT_DEFAULT_SIGNED ${CMAKE_CURRENT_LIST_DIR}/linker_${TI_SDK_CPU}_${TI_SDK_CGT}_signed.${TOOLCHAIN_LINKER_SCRIPT_EXT})
