cmake_minimum_required(VERSION 3.20)

project(DevShell LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(devshell_cli
    src/main.cpp
    src/CommandEngine.cpp
    src/CommandParser.cpp
    src/commands/HelpCommand.cpp
)

target_include_directories(devshell_cli PRIVATE
    include
)

target_compile_options(devshell_cli PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)