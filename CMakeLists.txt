cmake_minimum_required(VERSION 3.18)
project(dispenser_common LANGUAGES CXX)

include(FetchContent)
set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

add_library(dispenser_common STATIC src/model.cpp src/json.cpp)
add_library(common::model ALIAS dispenser_common)
target_include_directories(dispenser_common PUBLIC include)
target_compile_features(dispenser_common PUBLIC cxx_std_20)
target_link_libraries(dispenser_common PUBLIC nlohmann_json::nlohmann_json)
