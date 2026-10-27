include(${TI_SDK_DEVICE}_${TI_SDK_CPU}.cmake)

if(${TI_SDK_INCLUDE_SOLUTION_MOTOR_CONTROL})
    add_subdirectory(motor_control)
endif()
