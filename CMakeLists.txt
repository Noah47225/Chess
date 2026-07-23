cmake_minimum_required(VERSION 3.16)

project(chess)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

include_directories(
    include
)

add_executable(
    chess
    src/main.cpp
    src/board.cpp
    src/Piece.cpp
)

target_link_libraries(
    chess
)