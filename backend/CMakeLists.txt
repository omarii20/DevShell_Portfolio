cmake_minimum_required(VERSION 3.20)

project(DevShell LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(nlohmann_json REQUIRED)

add_library(devshell_core STATIC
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
