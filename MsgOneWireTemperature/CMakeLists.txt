idf_component_register(SRCS "MsgOneWireTemperature.cpp"
    INCLUDE_DIRS "."
    REQUIRES MessageQueue driver onewire
    )
