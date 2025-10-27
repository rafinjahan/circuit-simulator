cmake_minimum_required(VERSION 3.11.0)

project(circuit-simulator VERSION 0.1.0 LANGUAGES CXX)

# C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Set build type to Debug if not specified
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# --- Header-Only Library Targets (Modern CMake Approach) ---
add_library(Eigen INTERFACE)
target_include_directories(Eigen INTERFACE
    "${CMAKE_SOURCE_DIR}/libs/eigen"
)

add_library(Odeint INTERFACE)
target_include_directories(Odeint INTERFACE
    "${CMAKE_SOURCE_DIR}/libs/odeint-v2/include"
)

# --- Project Sources ---
set(PROJECT_SOURCES
    src/main.cpp
    src/Circuit.cpp
    src/MNASolver.cpp
    src/components/Resistor.cpp
    src/components/Capacitor.cpp
    src/components/Inductor.cpp
    src/components/VoltageSource.cpp
    src/components/CurrentSource.cpp
)

# --- Executable Target ---
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# --- Target Properties ---
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
)

# Link the executable against our header-only library targets.
# This automatically adds the include directories from Eigen and Odeint
# to our executable's build process.
target_link_libraries(${PROJECT_NAME} PRIVATE
    Eigen
    Odeint
)

# --- Tests ---
enable_testing()

# Test sources (without main.cpp)
set(TEST_COMMON_SOURCES
    src/Circuit.cpp
    src/MNASolver.cpp
    src/components/Resistor.cpp
    src/components/Capacitor.cpp
    src/components/Inductor.cpp
    src/components/VoltageSource.cpp
    src/components/CurrentSource.cpp
)

# Voltage Divider Test
add_executable(test_voltage_divider
    tests/test_voltage_divider.cpp
    ${TEST_COMMON_SOURCES}
)

target_include_directories(test_voltage_divider PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
)

target_link_libraries(test_voltage_divider PRIVATE
    Eigen
    Odeint
)

add_test(NAME VoltageDidividerTest COMMAND test_voltage_divider)

# Series Resistors Test
add_executable(test_series_resistors
    tests/test_series_resistors.cpp
    ${TEST_COMMON_SOURCES}
)

target_include_directories(test_series_resistors PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
)

target_link_libraries(test_series_resistors PRIVATE
    Eigen
    Odeint
)

add_test(NAME SeriesResistorsTest COMMAND test_series_resistors)