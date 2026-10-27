set(TARGET motor_control_1shunt_drv8139)

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET} INTERFACE hal/gate_driver_interface/drv8139)
