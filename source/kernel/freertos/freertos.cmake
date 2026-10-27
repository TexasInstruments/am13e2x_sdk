target_sources(${TARGET}
               PRIVATE ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/croutine.c
                       ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/event_groups.c
                       ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/list.c
                       ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/queue.c
                       ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/stream_buffer.c
                       ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/tasks.c
                       ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/timers.c
                       ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/portable/MemMang/heap_4.c)

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/include)

set(FREERTOS_PORTABLE_UPSTREAM_PATH ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/portable)

include(${CMAKE_CURRENT_LIST_DIR}/freertos_${TI_SDK_CPU}_${TI_SDK_CGT}.cmake)
