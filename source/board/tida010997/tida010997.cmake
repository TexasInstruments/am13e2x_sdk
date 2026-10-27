set(TARGET tida010997_${TI_SDK_CONFIG})

add_library(${TARGET})

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
target_include_directories(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src)
target_include_directories(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Hdc3020)
target_include_directories(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Bmi270)

target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Hdc3020/Hdc3020_Hal.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Bmi270/Bmi270_Hal.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Bmi270/Bmi270_Hal_FirmwareData.c)

target_link_libraries(${TARGET} PUBLIC ${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PUBLIC hal_${TI_SDK_CONFIG})

ti_sdk_library_post_build_steps(${TARGET})
