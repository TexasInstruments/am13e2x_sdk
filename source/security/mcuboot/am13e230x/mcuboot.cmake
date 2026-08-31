target_include_directories(${TARGET}
                           PRIVATE ${CMAKE_CURRENT_LIST_DIR}
                                   ${CMAKE_CURRENT_LIST_DIR}/flash_map_backend
                                   ${CMAKE_CURRENT_LIST_DIR}/mcuboot_config
                                   ${CMAKE_CURRENT_LIST_DIR}/sysflash)

target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/flash_map_backend/flash_map_backend.c)
