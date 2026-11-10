target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/freertos_cfg/${TI_SDK_CPU}/port_cfg.c)

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/freertos_cfg/${TI_SDK_CPU})
