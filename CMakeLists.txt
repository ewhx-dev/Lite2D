cmake_minimum_required(VERSION 3.10)
project(Lite2D CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(SDL2 REQUIRED) 

add_executable(lite2d 
    src/main.cpp
    src/Engine.cpp
    src/Engine.h
    src/Entity.h
    src/Components.h
)

target_link_libraries(lite2d 
    PRIVATE
        SDL2::SDL2
)

if(MSVC)
    target_compile_options(lite2d PRIVATE /W4)
else()
    target_compile_options(lite2d PRIVATE -Wall -Wextra -Wpedantic)
endif()