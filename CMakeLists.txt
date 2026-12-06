cmake_minimum_required(VERSION 4.0)

project(reflection
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS "-freflection")

# Executable
add_executable(reflection)

# Source files
target_sources(reflection
    PRIVATE
        main.cpp

    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            reflection.cppm
            tree.cppm
            arena.cppm
            parser.cppm
)

set_property(TARGET reflection PROPERTY CXX_MODULE_STD ON)


