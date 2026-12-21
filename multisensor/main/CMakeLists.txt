idf_component_register(
    SRCS "multisensor.cpp"
    INCLUDE_DIRS "."
    REQUIRES
        ch9_common
        dht
        esp_driver_gpio
        esp_driver_i2c
        esp_rainmaker
        rmaker_app_network
        rmaker_app_insights
)