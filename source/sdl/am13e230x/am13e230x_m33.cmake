target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)

target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Common_Sdl.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Checker_Sdl.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Adc_Sdl.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Gpio_Sdl.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src/Uart_Sdl.c)
