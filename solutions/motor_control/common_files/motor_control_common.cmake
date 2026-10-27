set(TARGET motor_control_common)

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET}
                           INTERFACE hal/foc_interface/include
                                     hal/controller_interface/include
                                     hal/communication_interface/include
                                     hal/gate_driver_interface/include
                                     app_lib/include
                                     motor_config/include)

target_compile_definitions(${TARGET} INTERFACE _FULL_FAST_LIB)
