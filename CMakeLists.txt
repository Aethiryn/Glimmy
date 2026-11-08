cmake_minimum_required(VERSION 3.20)
project(glimmy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(glimmy ${SOURCES})


target_include_directories(glimmy PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

if(MSVC)
    target_compile_options(glimmy PRIVATE /W4 /utf-8)
else()
    target_compile_options(glimmy PRIVATE -Wall -Wextra -g)
    if(NOT WIN32)
        target_compile_options(glimmy PRIVATE -fsanitize=address,undefined)
        target_link_options(glimmy PRIVATE -fsanitize=address,undefined)
    endif()
endif()