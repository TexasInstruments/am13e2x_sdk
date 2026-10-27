set(TARGET motor_control_dshot)

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET} INTERFACE hal/communication_interface/include app_lib/include)
