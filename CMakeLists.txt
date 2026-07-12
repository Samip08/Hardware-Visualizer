cmake_minimum_required(VERSION 3.10)
project(HWVisualizer VERSION 1.0.0 LANGUAGES CXX)

add_library(hwviz STATIC src/hwviz.cpp)
target_include_directories(hwviz PUBLIC include)

# Require C++11 for basic modern features
target_compile_features(hwviz PUBLIC cxx_std_11)