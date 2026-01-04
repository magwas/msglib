idf_component_register(SRCS "MsgConfig.cpp"
    INCLUDE_DIRS "."
    REQUIRES MessageQueue Command nvs_flash
    )
