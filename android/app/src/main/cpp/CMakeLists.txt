cmake_minimum_required(VERSION 3.22)
project(yada LANGUAGES CXX)

add_library(yada SHARED bridge.cpp ../../../../../src/models/shuffle.cpp)
target_compile_features(yada PRIVATE cxx_std_20)
target_compile_options(yada PRIVATE -Wall -Wextra -O2)
target_include_directories(yada PRIVATE . ../../../../../src)
