# add the config subdirectory only if the config is added to the list
if(ti_sdk_cfg_default IN_LIST TI_SDK_CONFIG_LIST)
    add_subdirectory(default)
endif()
