# This file is AUTO GENERATED, DO NOT EDIT manually

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR})

# Add driverlib headers for flashctl dependency
target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/../../../driverlib/am13e230x)

target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/flashapi.c)

# Link against driverlib
target_link_libraries(${TARGET} driverlib_${TI_SDK_CONFIG})
