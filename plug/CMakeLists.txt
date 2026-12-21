
cmake_minimum_required(VERSION 3.22)

# Location of the downloaded ESP RainMaker repository
set(RMAKER_PATH "C:/esp/esp-rainmaker")

# Components required by the Smart Plug application
set(EXTRA_COMPONENT_DIRS
    "${CMAKE_CURRENT_LIST_DIR}/../common/ch9_common"
    "${RMAKER_PATH}/components/esp_rainmaker"
    "${RMAKER_PATH}/examples/common/rmaker_app_network"
    "${RMAKER_PATH}/examples/common/rmaker_app_insights"
)

set(PROJECT_VER "1.0")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

project(plug)
