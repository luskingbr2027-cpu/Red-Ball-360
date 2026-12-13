cmake_minimum_required(VERSION 3.20)
project(RedBall360 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(RED_BALL_SOURCES
    src/main.cpp
    src/game.cpp
    src/controls.cpp
    src/physics.cpp
    src/camera.cpp
    src/levels.cpp
)

if(DEFINED XSDK_TOOLCHAIN)
    add_executable(default.xex ${RED_BALL_SOURCES})
    target_compile_definitions(default.xex PRIVATE RED_BALL_USE_XSDK)
    target_include_directories(default.xex PRIVATE include)
else()
    add_executable(red_ball_360_sim ${RED_BALL_SOURCES})
    target_include_directories(red_ball_360_sim PRIVATE include)
endif()
