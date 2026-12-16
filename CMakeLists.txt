cmake_minimum_required(VERSION 3.16)
project(kernel_lab LANGUAGES CXX)

add_executable(kernel-lab main.cpp)
target_compile_features(kernel-lab PRIVATE cxx_std_17)
