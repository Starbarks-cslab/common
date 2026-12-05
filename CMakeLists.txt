cmake_minimum_required(VERSION 3.18)
project(dispenser_common LANGUAGES CXX)

add_library(dispenser_common STATIC src/model.cpp src/json.cpp)
add_library(common::model ALIAS dispenser_common)
target_include_directories(dispenser_common PUBLIC include external/nlohmann/include)
target_compile_features(dispenser_common PUBLIC cxx_std_20)
