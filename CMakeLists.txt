cmake_minimum_required(VERSION 3.28.3)
project(CHIP8)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(MYGAME_VENDORED "use vendored libraries" OFF)

if (MYGAME_VENDORED)
    add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
else()
    find_package(SDL3 CONFIG REQUIRED COMPONENTS SDL3-shared)
endif()

add_library(Chip8Lib SHARED src/chip8.cpp)
target_link_libraries(Chip8Lib PRIVATE SDL3::SDL3)

add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE Chip8Lib)