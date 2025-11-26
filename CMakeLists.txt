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
    src/components/CCCS.cpp
    src/components/CCVS.cpp
    src/components/VCCS.cpp
    src/components/VCVS.cpp
    src/functions/SinFunction.cpp
    src/functions/SquareFunction.cpp
    src/functions/TriangleFunction.cpp
    src/functions/FunctionFactory.cpp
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

# # --- SFML ---
# # find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# # --- ImGui Setup ---
# set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/libs/imgui")
# set(IMGUI_SOURCES
#     ${IMGUI_DIR}/imgui.cpp
#     ${IMGUI_DIR}/imgui_demo.cpp
#     ${IMGUI_DIR}/imgui_draw.cpp
#     ${IMGUI_DIR}/imgui_tables.cpp
#     ${IMGUI_DIR}/imgui_widgets.cpp
# )

# # --- ImGui-SFML Setup ---
# set(IMGUI_SFML_DIR "${CMAKE_SOURCE_DIR}/libs/imgui-sfml")
# set(IMGUI_SFML_SOURCES
#     ${IMGUI_SFML_DIR}/imgui-SFML.cpp
# )

# # Create ImGui+SFML library
# add_library(ImGui-SFML STATIC
#     ${IMGUI_SOURCES}
#     ${IMGUI_SFML_SOURCES}
# )

# target_include_directories(ImGui-SFML PUBLIC
#     ${IMGUI_DIR}
#     ${IMGUI_SFML_DIR}
# )

# target_link_libraries(ImGui-SFML PUBLIC
#     sfml-graphics
#     sfml-window
#     sfml-system
#     GL  # OpenGL for rendering
# )

# target_compile_definitions(ImGui-SFML PUBLIC
#     IMGUI_USER_CONFIG="${IMGUI_SFML_DIR}/imconfig-SFML.h"
# )

# # --- Project Sources ---
# set(PROJECT_SOURCES
#     src/main.cpp
#     src/Circuit.cpp
#     src/MNASolver.cpp
#     src/components/Resistor.cpp
#     src/components/Capacitor.cpp
#     src/components/Inductor.cpp
#     src/components/VoltageSource.cpp
#     src/components/CurrentSource.cpp
# )

# # --- Executable Target ---
# add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# # --- Target Properties ---
# target_include_directories(${PROJECT_NAME} PRIVATE
#     "${CMAKE_SOURCE_DIR}/src"
# )

# # Link the executable against our header-only library targets.
# # This automatically adds the include directories from Eigen and Odeint
# # to our executable's build process.
# target_link_libraries(${PROJECT_NAME} PRIVATE
#     Eigen
#     Odeint
#     # Uncomment these when you want to use ImGui:
#     # ImGui-SFML
#     # sfml-graphics
#     # sfml-window
#     # sfml-system
# )

# # --- GoogleTest Setup ---
# # Disable GoogleTest install to avoid polluting system
# set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
# # Use C++17 for GoogleTest as well
# set(CMAKE_CXX_STANDARD 17)

# # Add GoogleTest subdirectory
# add_subdirectory(libs/googletest)

# # --- Tests ---
# enable_testing()

# # Test sources (without main.cpp)
# set(TEST_COMMON_SOURCES
#     src/Circuit.cpp
#     src/MNASolver.cpp
#     src/components/Resistor.cpp
#     src/components/Capacitor.cpp
#     src/components/Inductor.cpp
#     src/components/VoltageSource.cpp
#     src/components/CurrentSource.cpp
# )

# # Single test executable with all tests
# add_executable(circuit_tests
#     tests/test_voltage_divider.cpp
#     tests/test_series_resistors.cpp
#     ${TEST_COMMON_SOURCES}
# )

# target_include_directories(circuit_tests PRIVATE
#     "${CMAKE_SOURCE_DIR}/src"
# )

# target_link_libraries(circuit_tests PRIVATE
#     Eigen
#     Odeint
#     gtest
#     gtest_main
# )

# # Discover tests automatically
# include(GoogleTest)
# gtest_discover_tests(circuit_tests)