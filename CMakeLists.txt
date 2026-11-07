cmake_minimum_required(VERSION 3.20)
project(glimmy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(glimmy
    src/main.cpp
    src/debug/log/Log.cpp
    src/debug/log/logTypes/errors/Report.cpp
)

if(MSVC)
    target_compile_options(glimmy PRIVATE /W4)
else()
    target_compile_options(glimmy PRIVATE -Wall -Wextra -g)
    if(NOT WIN32)
        target_compile_options(glimmy PRIVATE -fsanitize=address,undefined)
        target_link_options(glimmy PRIVATE -fsanitize=address,undefined)
    endif()
endif()