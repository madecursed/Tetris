cmake_minimum_required(VERSION 3.20)
project(Tetris C)

set(CMAKE_C_STANDARD 11)

add_executable(Tetris
        src/main.c
        src/field.c
        src/piece.c
        src/render.c
        src/game.c
        src/terminal.c
)

target_include_directories(Tetris PRIVATE include)