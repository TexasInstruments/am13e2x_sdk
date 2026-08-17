target_include_directories(${TARGET}
                           PUBLIC ${CMAKE_CURRENT_LIST_DIR}
                                  ${CMAKE_CURRENT_LIST_DIR}/flash_map_backend
                                  ${CMAKE_CURRENT_LIST_DIR}/mcuboot_config
                                  ${CMAKE_CURRENT_LIST_DIR}/sysflash)
