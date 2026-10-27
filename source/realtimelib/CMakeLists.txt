set(TARGET realtimelib)

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET}
                           INTERFACE transforms/svgen/include
                                     transforms/clarke/include
                                     transforms/park/include
                                     transforms/ipark/include
                                     transforms/volts/include
                                     math/include
                                     filter/offset/include
                                     filter/notch/include
                                     filter/filter_fo/include
                                     filter/filter_so/include
                                     control/dead_time_comp/include
                                     control/vib_comp/include
                                     control/vsf/include
                                     control/pi/include
                                     control/fwc/include
                                     control/vs_freq/include
                                     control/ti_tune/include
                                     control/pid/include
                                     control/dclink_ss/include
                                     control/ipd/include
                                     control/mtpa/include
                                     control/pr/include
                                     observers/esmo/include
                                     observers/est_lib/include
                                     observers/flux_obs/include
                                     observers/speedfr/include
                                     utilities/types/include
                                     utilities/angle_gen/include
                                     utilities/datalog/include
                                     utilities/rampgen/include
                                     utilities/traj/include
                                     utilities/cpu_time/include
                                     utilities/motorvision/include)

if(EXISTS ${CMAKE_SOURCE_DIR}/internal)
    # if we have source code of these libs available, first make sure we have regenerated updated libraries
    target_link_libraries(${TARGET}
                          INTERFACE dead_time_comp_lib
                                    ipd_lib
                                    titune_lib
                                    fast_full_lib
                                    flux_obs_lib)
else()
    # if source code is not available, i.e SDK installer view, use the pre-built libraries
    target_link_libraries(${TARGET}
                          INTERFACE ${CMAKE_CURRENT_LIST_DIR}/control/dead_time_comp/lib/dead_time_comp_lib_${TI_SDK_DEVICE}_${TI_SDK_CPU}_${TI_SDK_CGT}.a
                                    ${CMAKE_CURRENT_LIST_DIR}/control/ti_tune/lib/titune_lib_${TI_SDK_DEVICE}_${TI_SDK_CPU}_${TI_SDK_CGT}.a
                                    ${CMAKE_CURRENT_LIST_DIR}/control/ipd/lib/ipd_lib_${TI_SDK_DEVICE}_${TI_SDK_CPU}_${TI_SDK_CGT}.a
                                    ${CMAKE_CURRENT_LIST_DIR}/observers/est_lib/lib/fast_full_lib_${TI_SDK_DEVICE}_${TI_SDK_CPU}_${TI_SDK_CGT}.a
                                    ${CMAKE_CURRENT_LIST_DIR}/observers/flux_obs/lib/flux_obs_lib_${TI_SDK_DEVICE}_${TI_SDK_CPU}_${TI_SDK_CGT}.a)
endif()

add_library(realtimelib_dev INTERFACE)

get_target_property(_rl_includes realtimelib INTERFACE_INCLUDE_DIRECTORIES)
target_include_directories(realtimelib_dev INTERFACE ${_rl_includes})

target_include_directories(realtimelib_dev
                           INTERFACE ${CMAKE_SOURCE_DIR}/internal/components/realtimelib/control/ti_tune/private
                                     ${CMAKE_SOURCE_DIR}/internal/components/realtimelib/control/dead_time_comp/private
                                     ${CMAKE_SOURCE_DIR}/internal/components/realtimelib/control/ipd/private
                                     ${CMAKE_SOURCE_DIR}/internal/components/realtimelib/observers/flux_obs/private
                                     ${CMAKE_SOURCE_DIR}/internal/components/realtimelib/observers/est_lib/private/float)
