cmake_minimum_required(VERSION 3.22)

set(RMAKER_PATH "C:/esp/esp-rainmaker")

set(EXTRA_COMPONENT_DIRS
    "${CMAKE_CURRENT_LIST_DIR}/../common/ch9_common"
    "${CMAKE_CURRENT_LIST_DIR}/../components/esp-idf-lib/components/dht"
    "${CMAKE_CURRENT_LIST_DIR}/../components/esp-idf-lib/components/esp_idf_lib_helpers"
    "${RMAKER_PATH}/components/esp_rainmaker"
    "${RMAKER_PATH}/examples/common/rmaker_app_network"
    "${RMAKER_PATH}/examples/common/rmaker_app_insights"
)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

project(multisensor)