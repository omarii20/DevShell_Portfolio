cmake_minimum_required(VERSION 3.20)

project(DevShell LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(nlohmann_json REQUIRED)

include(FetchContent)

set(CROW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CROW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CROW_USE_BOOST OFF CACHE BOOL "" FORCE)
set(CROW_ENABLE_SSL OFF CACHE BOOL "" FORCE)
set(CROW_ENABLE_COMPRESSION OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    Crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG v1.3.4
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(Crow)

add_library(devshell_core STATIC
    src/CommandRegistry.cpp
    src/CommandEngine.cpp
    src/CommandParser.cpp
    src/PortfolioRepository.cpp
    src/commands/HelpCommand.cpp
    src/commands/AboutCommand.cpp
    src/commands/SkillsCommand.cpp
    src/commands/ProjectsCommand.cpp
    src/commands/ExperienceCommand.cpp
    src/commands/ContactCommand.cpp
    src/commands/ResumeCommand.cpp
    src/commands/NeofetchCommand.cpp
    src/commands/EducationCommand.cpp
    src/commands/CertificationsCommand.cpp
    src/utils/JsonUtils.cpp
    src/utils/FormatUtils.cpp
)

target_include_directories(devshell_core PUBLIC include)

target_compile_options(devshell_core PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(devshell_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(devshell_cli src/main.cpp)

target_compile_options(devshell_cli PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(devshell_cli PRIVATE devshell_core)

add_executable(devshell_server src/server.cpp)

target_compile_options(devshell_server PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(devshell_server PRIVATE
    devshell_core
    Crow::Crow
)