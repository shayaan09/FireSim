cmake_minimum_required(VERSION 3.16)

project(FireSim VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(FireSim
    src/main.cpp
    src/grid.cpp
    src/simulation.cpp

)

target_include_directories(FireSim PRIVATE include)