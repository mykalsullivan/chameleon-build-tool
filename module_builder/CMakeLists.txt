cmake_minimum_required(VERSION 3.30)
project(ChameleonBuildTool LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --emulate-fs --no-entry")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -s WASM=1")

# --- Create source file glob to include in project ---
file(GLOB_RECURSE SDK_SOURCES CONFIGURE_DEPENDS
    include/*.h
    include/*.cpp
)

# --- Build the library ---
add_library(ChameleonBuildTool MODULE)
target_sources(ChameleonBuildTool
    PRIVATE ${SDK_SOURCES}
)

target_include_directories(ChameleonBuildTool
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
)

set(module_exported_functions
    "\"_main\", \"_add\""
)

target_link_options(ChameleonBuildTool PRIVATE
    "-s WASM=1"
    "-s MODULARIZE=1"
    "-s EXPORT_ES6=1"
    "-s EXPORTED_FUNCTIONS=[${module_exported_functions}]"
)