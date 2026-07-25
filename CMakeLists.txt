cmake_minimum_required(VERSION 3.16)

project(chess)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

add_executable(chess
    src/main.cpp
    src/board.cpp
    src/Piece.cpp
    src/moveData.cpp
    render/render.cpp
)

target_include_directories(chess PRIVATE
    include
)