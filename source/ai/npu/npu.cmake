target_include_directories(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/${TI_SDK_DEVICE})

target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/npu_tvm_apis.c)

target_link_libraries(${TARGET} PUBLIC arch_${TI_SDK_CONFIG} driverlib_${TI_SDK_CONFIG})
