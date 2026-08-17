set(TARGET mcuboot_${TI_SDK_CONFIG})

add_library(${TARGET})

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR}/bootutil/include)

target_sources(${TARGET}
               PRIVATE ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/loader.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/bootutil_public.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/bootutil_loader.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/bootutil_misc.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/bootutil_area.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/image_validate.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/bootutil_img_hash.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/bootutil_img_security_cnt.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/boot_record.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/tlv.c
                       ${CMAKE_CURRENT_LIST_DIR}/bootutil/src/caps.c)

include(${CMAKE_CURRENT_LIST_DIR}/${TI_SDK_DEVICE}/mcuboot_${TI_SDK_DEVICE}.cmake)

target_link_libraries(${TARGET} PUBLIC ${TI_SDK_CONFIG})

ti_sdk_copy_library_to_libs_folder(${TARGET})
