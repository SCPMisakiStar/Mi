cmake_minimum_required(VERSION 3.22.1)
project(bt3core LANGUAGES CXX)
add_library(engine_core STATIC
    ../../../../engine/src/engine_core.cpp
    ../../../../engine/src/engine_runtime.cpp
    ../../../../engine/src/iso9660_reader.cpp
)
target_include_directories(engine_core PUBLIC ../../../../engine/include)
target_compile_features(engine_core PUBLIC cxx_std_17)
target_compile_options(engine_core PRIVATE -Wall -Wextra -Werror)
add_library(bt3core SHARED native_bridge.cpp)
target_link_libraries(bt3core PRIVATE engine_core)
target_compile_features(bt3core PRIVATE cxx_std_17)
target_compile_options(bt3core PRIVATE -Wall -Wextra -Werror)
