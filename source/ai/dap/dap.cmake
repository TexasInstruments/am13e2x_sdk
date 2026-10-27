target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR})

target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/Dap.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/dap_core/Dap_Core.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/dap_link/Dap_Link.c)

target_link_libraries(${TARGET} PUBLIC hal_${TI_SDK_CONFIG})
