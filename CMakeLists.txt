cmake_minimum_required(VERSION 3.14)
project(Agorio CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        raylib
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
)

set(SOURCES
        main.cpp
        src/constants.hpp
        src/utils.hpp
        src/food_particle/food.hpp
        src/food_particle/food.cpp
        src/cell/ameba.hpp
        src/cell/ameba.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE include)

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
