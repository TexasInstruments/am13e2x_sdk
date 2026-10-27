target_include_directories(${TARGET} INTERFACE ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/include)

set(FREERTOS_PORTABLE_UPSTREAM_PATH ${CMAKE_CURRENT_LIST_DIR}/FreeRTOS_Kernel/portable)

include(${CMAKE_CURRENT_LIST_DIR}/freertos_api_${TI_SDK_CPU}_${TI_SDK_CGT}.cmake)
