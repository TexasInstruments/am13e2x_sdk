# NOTE; feature_extract.c is included directly in the application cmake and not included via this cmake file

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR})

target_sources(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/feature_extract_cmsis_dsp.c)

target_link_libraries(${TARGET} PUBLIC CMSISDSP)
