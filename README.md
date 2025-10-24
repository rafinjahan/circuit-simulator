# Circuit Simulator

A graphical circuit simulator built with C++ and SFML, featuring Modified Nodal
Analysis (MNA) for solving circuit equations.

## Project Description

This project implements a circuit simulation tool that allows users to:

- Build circuits graphically with basic components (resistors, capacitors,
  inductors, voltage sources)
- Analyze circuits using Modified Nodal Analysis
- Display RMS voltage and current values
- Save and load circuits from files
- Visualize results in time and frequency domains (advanced features)

## Group

- Member 1
- Member 2
- Member 3
- Member 4

# Repository organization

Your project implementation should follow the organization in this repository.
See readme.md files in each folder.

```
circuit-simulator-3/
├── CMakeLists.txt          # Build configuration
├── build.sh                # Convenient build script
├── QUICKSTART.md           # Quick start guide for team
├── Meeting-notes.md        # Sprint meeting notes
├── src/                    # Source code
│   ├── main_simple.cpp     # Current SFML blank canvas
│   ├── main.cpp            # ImGui version (WIP)
│   ├── core/               # Component models (TODO)
│   └── solver/             # MNA solver (TODO)
├── libs/                   # Third-party libraries
│   ├── imgui/              # ImGui library
│   └── imgui-sfml/         # ImGui-SFML bindings
├── tests/                  # Unit tests (TODO)
├── doc/                    # Documentation
│   └── SETUP_GUIDE.md      # Detailed setup instructions
├── examples/               # Example circuits (TODO)
└── build/                  # Build artifacts (generated)
```

## Quick Start

### Prerequisites

- CMake 3.16+
- C++17 compiler (GCC 11+ or Clang 12+)
- SFML 2.5+
- Eigen3 (for matrix operations, install later)

### Building

```bash
# Quick build
./build.sh

# Or manually
mkdir -p build && cd build
cmake ..
cmake --build . -j4
```

### Running

```bash
./build/circuit-simulator
```

**Note:** Press ESC to close the window.

## Current Status

✅ Build system configured (CMake + SFML)\
✅ Blank canvas with grid rendering\
⏳ Core solver (TODO)\
⏳ Component models (TODO)\
⏳ GUI editor (TODO)\
⏳ File I/O (TODO)

See `QUICKSTART.md` for detailed next steps.

# Project Implementation

You must use git repository for the work on the project, making frequent enough
commits so that the project group (and course staff) can follow the progress.

The course staff should be able to easily compile the project work using
makefile and related instructions provided in the git repository. The final
output should be in the **master branch** of the git repository.

# Source code documentation

It is recommended to use Doxygen to document your source code. Please go over
the _Project Guidelines_ for details.
