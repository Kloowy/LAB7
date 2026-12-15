cmake_minimum_required(VERSION 3.16)
project(LAB7 C)

set(CMAKE_C_STANDARD 11)
set(RAYLIB_PATH "D:/raylib/w64devkit" CACHE PATH "Path to raylib")

add_executable(LAB7
    src/main.c
    src/game.c
    src/paddle.c
    src/ball.c
    src/bricks.c
    src/levels.c
    src/powerup.c
    src/ui.c
)

target_include_directories(LAB7 PRIVATE include "${RAYLIB_PATH}/include")
target_link_directories(LAB7 PRIVATE "${RAYLIB_PATH}/lib")
target_link_libraries(LAB7 PRIVATE raylib opengl32 gdi32 winmm)