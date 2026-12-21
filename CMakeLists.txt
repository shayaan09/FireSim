cmake_minimum_required(VERSION 3.16)

project(FireSim VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt5 REQUIRED COMPONENTS Widgets)
find_package(Eigen3 REQUIRED)
find_package(Boost REQUIRED COMPONENTS thread)
find_package(Protobuf REQUIRED)

add_executable(FireSim
    src/main.cpp
    src/grid.cpp
    src/simulation.cpp
    src/gridwidget.cpp
    src/terrain.cpp
    src/montecarlo.cpp
    src/serialization.cpp
)

target_sources(FireSim PRIVATE proto/scenario.proto)

protobuf_generate(TARGET FireSim LANGUAGE cpp APPEND_PATH)

target_include_directories(FireSim PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

target_include_directories(FireSim PRIVATE include)

target_link_libraries(FireSim PRIVATE Qt5::Widgets Eigen3::Eigen Boost::thread protobuf::libprotobuf)