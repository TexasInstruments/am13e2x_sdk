target_sources(${TARGET}
               PRIVATE ${CMAKE_CURRENT_LIST_DIR}/log/src/log.c
                       ${CMAKE_CURRENT_LIST_DIR}/log/src/log_nortos.c
                       ${CMAKE_CURRENT_LIST_DIR}/utils_delay/src/utils_delay.c
                       ${CMAKE_CURRENT_LIST_DIR}/utils_delay/src/utils_delay_nortos.c)

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/log/include ${CMAKE_CURRENT_LIST_DIR}/utils_delay/include)
