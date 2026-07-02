cmake_minimum_required(VERSION 3.20)
project(Feature_1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
        src/*.cpp
        src/*.cc
        src/*.cxx)

add_executable(Feature_1
        main.cpp
        include/maze.cpp
        ${PROJECT_SOURCES})

target_include_directories(Feature_1 PRIVATE
        include
        external/eigen)
