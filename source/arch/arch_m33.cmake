target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/m33/src/arch_cache.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/m33/src/arch_counter.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/m33/src/arch_interrupt.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/m33/src/arch_m33.c)
target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/m33/src/arch_mpu_armv8.c)

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/m33/include)
