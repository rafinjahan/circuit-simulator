# Circuit Simulator Project - Quick Start Guide

## What's Done

You now have a **working blank canvas** using SFML that:

- Opens a 1280x720 window with a dark theme
- Displays a grid overlay (32px spacing)
- Shows a center crosshair
- Responds to ESC key to close
- Builds successfully with CMake

## Build & Run

```bash
cd /home/devcontainers/cpp-course/circuit-simulator-3
mkdir -p build && cd build
cmake ..
cmake --build . -j4
./circuit-simulator
```

## Project Structure

```
circuit-simulator-3/
├── CMakeLists.txt          # Build configuration (SFML)
├── src/
│   ├── main_simple.cpp     # Blank canvas demo (current executable)
│   └── main.cpp            # ImGui version (not working yet - version issues)
├── libs/
│   ├── imgui/              # ImGui v1.91.5 (compatibility issues)
│   └── imgui-sfml/         # ImGui-SFML v2.6 (compatibility issues)
├── doc/
│   └── SETUP_GUIDE.md      # Detailed setup and next steps
└── build/                  # Build artifacts
    └── circuit-simulator   # Executable
```

## What Matters Most (Priority Order)

### 1. **Solver Correctness** (Critical)

The MNA (Modified Nodal Analysis) solver must be correct. Everything else is
secondary.

- Start with DC analysis (resistors + voltage source)
- Unit test with voltage divider, series/parallel circuits
- Compare against hand calculations

### 2. **Clean Component Model** (Critical)

Design a simple, extensible interface:

```cpp
class Component {
    virtual void stamp(Matrix& G, Vector& I, NodeMap& nodes) = 0;
    virtual ~Component() = default;
};
```

### 3. **Reproducible Build** (High Priority)

- CMake Done
- Unit tests with Catch2/GoogleTest (add next)
- CI pipeline to auto-build and test

### 4. **Minimal GUI** (Medium Priority)

- Basic canvas to place/connect components Blank canvas done
- Property editing
- Save/load

### 5. **Example Circuits** (Medium Priority)

- Voltage divider
- RC low-pass filter
- RLC resonance

## Immediate Next Steps for Your Team

### Option A: Continue with SFML (Recommended for Learning)

1. **Resolve ImGui version mismatch:**
   ```bash
   cd libs
   rm -rf imgui
   git clone --depth 1 --branch v1.88 https://github.com/ocornut/imgui.git
   cd imgui-sfml
   git checkout v2.5  # Use compatible version
   ```

2. **Or use pure SFML widgets** (more work, full control)

### Option B: Switch to Qt (Recommended for Polish)

```bash
sudo apt-get install qt5-default qtcreator
```

- Much easier UI development
- Professional-looking result
- Trade-off: heavier dependency

### For the Solver (Start This First!)

1. **Install Eigen:**
   ```bash
   sudo apt-get install libeigen3-dev
   ```

2. **Create basic files:**
   ```bash
   mkdir -p src/core src/solver tests
   touch src/core/component.hpp
   touch src/core/netlist.hpp
   touch src/solver/mna.hpp
   touch src/solver/mna.cpp
   touch tests/test_voltage_divider.cpp
   ```

3. **Implement resistor stamping first:**
   - Resistor between nodes i and j adds conductance G=1/R to matrix positions
     (i,i), (j,j), (i,j), (j,i)
   - Voltage source requires extra equation (modified nodal analysis)

## Key Resources

- **MNA Tutorial:** Search "Modified Nodal Analysis tutorial" or check
  university circuit analysis notes
- **SFML Docs:** https://www.sfml-dev.org/documentation/2.5.1/
- **Eigen Tutorial:** https://eigen.tuxfamily.org/dox/GettingStarted.html
- **Circuit Analysis:** "Fundamentals of Electric Circuits" by Alexander &
  Sadiku (any edition)

## Team Workflow

### Git Best Practices

```bash
# Create feature branch
git checkout -b feature/mna-solver

# Make changes, commit often
git add src/solver/mna.cpp
git commit -m "Implement resistor stamping for MNA"

# Push and create merge request
git push origin feature/mna-solver
```

### Meeting Template (use Meeting-notes.md)

```
# Meeting DD.MM.2025 HH:MM

**Participants:** [List]

## What was done?
- Member 1: Implemented resistor stamping
- Member 2: Created GUI canvas prototype
- ...

## Challenges?
- Matrix solver giving wrong results → need to review ground node handling
- ...

## Next sprint actions?
- Member 1: Add voltage source stamping + unit test
- Member 2: Add component drag-and-drop
- ...
```

## Common Pitfalls to Avoid

1. **Don't start with the GUI** - Get the solver working first!
2. **Don't skip unit tests** - How else will you know it's correct?
3. **Don't make huge commits** - Small, focused changes are easier to review
4. **Don't ignore warnings** - Fix them as they appear
5. **Don't forget documentation** - Future you will thank present you

## Learning Path

1. **Week 1:** Resistor + DC voltage source + MNA solver + 1 unit test
2. **Week 2:** Add capacitor/inductor (phasor domain) + save/load JSON
3. **Week 3:** GUI for placing components + wiring
4. **Week 4:** RMS display + example circuits + polish
5. **Week 5-6:** Additional features (time-domain, frequency sweep, etc.)

##  Known Issues

- **ImGui compatibility:** v1.91.5 + ImGui-SFML v2.6 don't work together
  - **Fix:** Downgrade to ImGui 1.88 + ImGui-SFML 2.5, or switch to Qt

## Getting Help

- **Course TA:** For circuit analysis theory and project requirements
- **Stack Overflow:** For SFML, CMake, C++ questions (search first!)
- **SFML Discord:** For SFML-specific questions
- **Eigen Forum:** For linear algebra questions


You have:

-  Working build system
-  SFML installed and tested
-  Blank canvas running
-  Clear roadmap and priorities
-  Team workflow recommendations

**Next:** Pick one team member to start the MNA solver while another explores
ImGui/Qt for the UI. Run in parallel!

---

**Note:** See `doc/SETUP_GUIDE.md` for more detailed technical information.
