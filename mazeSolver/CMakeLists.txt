cmake_minimum_required(VERSION 4.5)

project(maze_solver C)

set(CMAKE_C_STANDARD 17)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
)

FetchContent_MakeAvailable(raylib)

add_executable(maze_solver main.c finished.c)

target_link_libraries(maze_solver PRIVATE raylib)