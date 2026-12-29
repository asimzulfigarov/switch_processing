add_library(config INTERFACE)

target_include_directories(config INTERFACE
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/include
)