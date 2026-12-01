cmake_minimum_required(VERSION 3.16)
project(rogue_paddle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(rogue_paddle
    src/main.cpp
    src/game.cpp
    src/terminal.cpp
)

target_include_directories(rogue_paddle PRIVATE src)
target_compile_options(rogue_paddle PRIVATE -Wall -Wextra -Wpedantic)
