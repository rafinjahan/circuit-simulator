cmake_minimum_required(VERSION 3.16)
project(CircuitSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Add compile warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Simple SFML-only executable (for now)
add_executable(circuit-simulator
    src/main_simple.cpp
)

target_include_directories(circuit-simulator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(circuit-simulator PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)

# Enable testing
enable_testing()

# Tests will be added here later
# add_subdirectory(tests)
