set(TARGET motor_control_comms)

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET} INTERFACE hal/communication_interface/include)
