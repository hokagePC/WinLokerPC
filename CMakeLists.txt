cmake_minimum_required(VERSION 3.20)
project(HokageVisualDemo LANGUAGES CXX)

add_executable(HokageVisualDemo WIN32 src/main.cpp)
target_compile_features(HokageVisualDemo PRIVATE cxx_std_17)
target_compile_options(HokageVisualDemo PRIVATE /utf-8)
