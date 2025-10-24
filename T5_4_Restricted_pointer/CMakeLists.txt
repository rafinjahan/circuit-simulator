cmake_minimum_required(VERSION 3.24)

project(restricted_pointer
    VERSION 0.1
    LANGUAGES CXX
)

# --- language setup ---------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- dependencies via FetchContent ------------------------------------------
include(FetchContent)

#
# SFML (3.x)
#
# We'll build SFML ourselves instead of relying on a system install.
# We only really need Graphics (which pulls in Window + System).
#
option(SFML_BUILD_AUDIO   "Build SFML Audio module"   OFF)
option(SFML_BUILD_NETWORK "Build SFML Network module" OFF)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.0.2
)
FetchContent_MakeAvailable(SFML)

#
# Dear ImGui
#
# Dear ImGui doesn't ship a CMake target normally. We:
#   1. Fetch it
#   2. Make a static lib target called imgui
#   3. Alias that as imgui::imgui so ImGui-SFML can link it.
#
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.91.9
)

FetchContent_GetProperties(imgui)
if(NOT imgui_POPULATED)
    FetchContent_Populate(imgui)

    add_library(imgui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_demo.cpp
    )

    target_include_directories(imgui PUBLIC
        ${imgui_SOURCE_DIR}
    )

    add_library(imgui::imgui ALIAS imgui)
endif()

#
# OpenGL (used by ImGui-SFML's rendering path)
#
find_package(OpenGL REQUIRED)

#
# ImGui-SFML (glue layer between SFML and Dear ImGui)
#
# We tell it not to look for system SFML because we're already fetching SFML.
# We also enable the ImGui demo helpers, which is nice for debugging.
#
set(IMGUI_SFML_FIND_SFML OFF CACHE BOOL "" FORCE)
set(IMGUI_SFML_IMGUI_DEMO ON  CACHE BOOL "" FORCE)

# Some versions of ImGui-SFML still check IMGUI_DIR for headers.
set(IMGUI_DIR ${imgui_SOURCE_DIR})

FetchContent_Declare(
    ImGui-SFML
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG        master
)
FetchContent_MakeAvailable(ImGui-SFML)

#
# Eigen (header-only linear algebra)
#
# Your code includes <Eigen/Dense>, so we vendor Eigen too.
#
FetchContent_Declare(
    eigen
    GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
    GIT_TAG        3.4.0
)
FetchContent_MakeAvailable(eigen)
# Eigen exports a target called 'eigen' with proper include dirs.

# --- our executable ---------------------------------------------------------

# Grab every .cpp in src/. (CONFIGURE_DEPENDS lets CMake notice new files on reconfigure)
file(GLOB_RECURSE PROJECT_SOURCES
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link against ImGui-SFML, which already links:
#   - SFML::Graphics (and thus SFML::Window / SFML::System)
#   - imgui::imgui
#   - OpenGL
#
# We also "link" eigen, which is an interface target so this just exposes headers.
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        ImGui-SFML::ImGui-SFML
        eigen
)

# --- warnings / nice-to-haves ----------------------------------------------
if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /permissive-)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()
