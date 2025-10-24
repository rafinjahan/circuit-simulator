# Circuit Simulator - ImGui + SFML Setup

## Project Status

✅ **Build system configured** - CMake setup complete\
✅ **SFML installed** - Graphics library ready\
✅ **Blank canvas working** - Basic window and grid rendering functional\
⏳ **ImGui integration** - Pending (version compatibility to be resolved)

## What's Been Implemented

### 1. Build Configuration

- `CMakeLists.txt` with SFML 2.5 support
- C++17 standard
- Compiler warnings enabled
- Testing framework enabled (not yet populated)

### 2. Blank Canvas Demo (`src/main_simple.cpp`)

Features:

- 1280x720 window with dark theme
- Grid overlay (32px spacing)
- Center crosshair marker
- Title bar
- ESC key to close
- 60 FPS limit

### 3. Dependencies

- **SFML 2.5.1** - Simple and Fast Multimedia Library
  - Modules: graphics, window, system
  - Installed via `apt` on Ubuntu

## Building the Project

```bash
# From project root
mkdir -p build
cd build
cmake ..
cmake --build . -j4
```

## Running the Application

```bash
# From build directory
./circuit-simulator
```

**Note:** Requires X11 display. In a headless environment, you may need to set
up X virtual framebuffer (Xvfb) or use VNC.

## Next Steps for Team

### Immediate (Week 1)

1. **Resolve ImGui integration**
   - Option A: Use ImGui 1.88 with ImGui-SFML 2.5
   - Option B: Use Qt instead of ImGui+SFML for a more integrated solution
   - Option C: Continue with pure SFML and custom UI widgets

2. **Start core circuit model**
   - `src/core/component.hpp` - Abstract component interface
   - `src/core/netlist.hpp` - Circuit netlist representation
   - `src/core/node.hpp` - Node/terminal types

3. **Add Eigen library for linear algebra**
   ```bash
   sudo apt-get install libeigen3-dev
   ```

### Short-term (Weeks 2-3)

4. **Implement MNA solver**
   - `src/solver/mna.hpp` and `src/solver/mna.cpp`
   - Matrix stamping for resistors, voltage sources
   - Unit tests with known circuits

5. **Build GUI editor**
   - Component palette
   - Drag-and-drop on canvas
   - Connection drawing
   - Property inspector

6. **File I/O**
   - JSON-based circuit save/load
   - Example circuits in `examples/`

### Mid-term (Week 4+)

7. **RMS calculations and results display**
8. **Reactive components (C, L)**
9. **AC analysis** (frequency domain)
10. **Time-domain simulation** (with Boost.Odeint)

## ImGui Integration Notes

**Issue encountered:** Version mismatch between ImGui and ImGui-SFML.

**Attempted:**

- ImGui v1.89.9 + ImGui-SFML v2.6 → Compilation errors (missing
  `ImGuiKey_ModCtrl`, API changes)
- ImGui v1.91.5 + ImGui-SFML v2.6 → More API incompatibilities

**Recommended solutions:**

1. **Use known compatible versions:**
   - ImGui 1.88.x + ImGui-SFML 2.5.x
   - Or check ImGui-SFML repo for tested ImGui version

2. **Switch to Qt:**
   - More mature, integrated toolkit
   - Built-in widgets, layout managers
   - Easier to build polished UIs
   - Trade-off: heavier dependency

3. **Stick with pure SFML + custom widgets:**
   - Lightweight
   - Full control
   - More implementation work

## Library Versions Currently in `libs/`

- `libs/imgui/` - ImGui v1.91.5 (not yet working)
- `libs/imgui-sfml/` - ImGui-SFML v2.6 (not yet working)

## Team Workflow Recommendations

### Git Branching

- `main` - protected, only merge after review
- `feature/<name>` - feature branches
- Small, focused commits with descriptive messages

### Issue Tracking

- Create GitLab issues for each task
- Assign to team members
- Link commits to issues (`Fixes #123`)

### Code Reviews

- At least one reviewer per merge request
- Run tests before merging
- Check for warnings and style

### Meetings

- Weekly sprint meetings
- Update `Meeting-notes.md` after each meeting
- Track: what was done, challenges, next actions

## Documentation

- Use Doxygen for inline code documentation
- Keep `README.md` updated with build instructions
- Document design decisions in `doc/readme.md`

## Testing

- Add unit tests in `tests/` using Catch2 or GoogleTest
- Test solver correctness with known circuits:
  - Voltage divider
  - RC/RL/RLC circuits with analytic solutions
- CI pipeline to run tests on each MR

## Contact & Resources

- SFML Documentation: https://www.sfml-dev.org/documentation/2.5.1/
- ImGui Documentation: https://github.com/ocornut/imgui
- ImGui-SFML: https://github.com/SFML/imgui-sfml
- Eigen: https://eigen.tuxfamily.org/
- Boost.Odeint: https://www.boost.org/doc/libs/release/libs/numeric/odeint/

---

**Created:** October 24, 2025\
**Last Updated:** October 24, 2025\
**Status:** Bootstrap complete, ready for team development
