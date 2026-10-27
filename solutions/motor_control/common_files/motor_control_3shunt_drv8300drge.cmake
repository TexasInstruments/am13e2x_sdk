set(TARGET motor_control_3shunt_drv8300drge)

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET} INTERFACE hal/gate_driver_interface/drv8300drge)
