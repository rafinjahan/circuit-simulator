cmake_minimum_required(VERSION 3.11.0)

project(circuit-simulator VERSION 0.1.0 LANGUAGES CXX)

# C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Set build type to Debug if not specified
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# Add submodule paths to CMake
set(EIGEN3_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/libs/eigen")
set(ODEINT_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/libs/odeint-v2/include")

# Gather project source files
file(GLOB SOURCES "src/*.cpp" "src/*.c" "src/*.h" "src/*.hpp")
message(STATUS "Source files: ${SOURCES}")

# Create the executable target
add_executable(${PROJECT_NAME} ${SOURCES})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/src/include"
    "${EIGEN3_INCLUDE_DIR}"       # Eigen headers from Git submodule
    "${ODEINT_INCLUDE_DIR}"       # Odeint headers from Git submodule
)
