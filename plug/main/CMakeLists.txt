
idf_component_register(
    SRCS "plug.cpp"
    INCLUDE_DIRS "."
    REQUIRES
        ch9_common
        esp_rainmaker
        rmaker_app_network
        rmaker_app_insights
        esp_driver_gpio
)
