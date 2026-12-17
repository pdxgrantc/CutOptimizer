cmake_minimum_required(VERSION 3.22)

include(cmake/SetupVcpkg.cmake)

project(CutOptimizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_subdirectory(optimizer)
add_subdirectory(gui)

add_executable(CutOptimizer main.cpp)

target_link_libraries(CutOptimizer PRIVATE gui)