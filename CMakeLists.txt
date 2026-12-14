cmake_minimum_required(VERSION 3.20)
project(RedBall360 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(RED_BALL_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/controls.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/physics.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/enemies.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/bosses.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/camera.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/levels.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/save.cpp"
)

foreach(src_file IN LISTS RED_BALL_SOURCES)
    if(NOT EXISTS "${src_file}")
        message(FATAL_ERROR "Ficheiro obrigatorio em falta: ${src_file}")
    endif()
endforeach()

if(DEFINED XSDK_TOOLCHAIN)
    add_executable(default.xex ${RED_BALL_SOURCES})
    target_compile_definitions(default.xex PRIVATE RED_BALL_USE_XSDK)
    target_include_directories(default.xex PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
else()
    add_executable(red_ball_360_sim ${RED_BALL_SOURCES})
    target_include_directories(red_ball_360_sim PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
endif()
