target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)

include(${CMAKE_CURRENT_LIST_DIR}/arch_${TI_SDK_CPU}.cmake)
