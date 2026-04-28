cmake_minimum_required(VERSION 3.15)
project(todo_cli VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(todo_cli
    src/main.cpp
    src/todo.cpp
)

target_compile_options(todo_cli PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)