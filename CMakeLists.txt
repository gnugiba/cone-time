cmake_minimum_required(VERSION 3.16)

project(conetime VERSION 1.0 LANGUAGES CXX)

# Enforce Modern C++20 Standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for Neovim (clangd LSP)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Output executable directly to apps/ folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/apps)

# Base sources
set(SOURCES
    src/main.cpp
    src/timer.cpp
    src/csv_export.cpp
)

# Build executable
add_executable(conetime ${SOURCES})

# Include directory attached to target
target_include_directories(conetime PRIVATE include)

# Strict warnings
target_compile_options(conetime PRIVATE -Wall -Wextra -Wpedantic -Werror)