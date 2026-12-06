cmake_minimum_required(VERSION 3.16)
project(rogue_paddle LANGUAGES CXX)

# C++17 用于编译课程作业和两个游戏目标。
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(rogue_paddle
    src/main.cpp
    src/game.cpp
    src/terminal.cpp
)

add_executable(rogue_paddle_workshop
    practice/main.cpp
    practice/character.cpp
    practice/record.cpp
    practice/game.cpp
    practice/terminal.cpp
)

target_include_directories(rogue_paddle PRIVATE src)
# -Wall/-Wextra 开启常见警告，-Wpedantic 检查非标准语言扩展。
target_compile_options(rogue_paddle PRIVATE -Wall -Wextra -Wpedantic)
target_compile_options(rogue_paddle_workshop PRIVATE -Wall -Wextra -Wpedantic)
