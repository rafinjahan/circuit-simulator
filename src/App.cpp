#include <SFML/Graphics.hpp>
#include <cmath>
#include <map>
#include <string>
#include <vector>

#include "Circuit.hpp"
#include "MNASolver.hpp"
#include "imgui-SFML.h"
#include "imgui.h"
#include "imgui_internal.h"

/**
 * Main Application Class for Circuit Simulator
 *
 * This class manages the entire circuit simulation application including:
 * - SFML window and graphics rendering
 * - ImGui user interface system
 * - Circuit component management and visualization
 * - Interactive wire drawing and component placement
 * - Grid system for precise component alignment
 * - Measurement and analysis display
 *
 * Architecture:
 * - Uses SFML for low-level graphics and window management
 * - Uses ImGui for immediate-mode GUI elements
 * - Integrates with Circuit/MNASolver for electrical simulation
 * - Maintains separate areas: menu, toolbar, component list, canvas,
 * measurements
 */
class App {
 public:
  /**
   * Constructor - Initializes the application
   * Sets up SFML window, ImGui integration, and canvas grid system
   */
  App()
      : isFullScreen(false),
        measureRMS(false),
        measureMean(false),
        measureMax(false),
        measureMin(false),
        showGraph(false),
        wireMode(false),
        isDrawingWire(false) {
    window.create(sf::VideoMode(1280, 720), "Circuit Simulator");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window)) {
      window.close();
    }

    windowSize = ImVec2(window.getSize().x, window.getSize().y);

    // Initialize grid system
    initCanvasGrids();
  }

  ~App() { ImGui::SFML::Shutdown(); }

  void run() {
    while (window.isOpen()) {
      handleEvents();
      update();
      render();
    }
  }

 private:
  // ===== APPLICATION STATE =====
  std::map<Component*, ImVec2>
      componentPositions;     // Track component positions on canvas
  Eigen::VectorXd solution_;  // Current simulation solution vector

  // ===== SFML GRAPHICS SYSTEM =====
  sf::RenderWindow window;  // Main application window
  sf::Clock deltaClock;     // Frame timing for ImGui
  bool isFullScreen;        // Fullscreen mode toggle
  ImVec2 windowSize;        // Current window dimensions

  // ===== MEASUREMENT AND ANALYSIS =====
  bool measureRMS;   // Show RMS values in measurements
  bool measureMean;  // Show mean values in measurements
  bool measureMax;   // Show maximum values in measurements
  bool measureMin;   // Show minimum values in measurements
  bool showGraph;    // Display analysis graphs

  // ===== INTERACTIVE WIRE DRAWING SYSTEM =====
  bool wireMode;       // Currently in wire drawing mode
  bool isDrawingWire;  // User is actively drawing a wire
  ImVec2 wireStart;    // Starting position for current wire

  // Wire connection system - wires connect to component legs
  struct WireEndpoint {
    Component* comp = nullptr;  // Component this endpoint connects to
    int leg = 0;                // Which leg (0 = left, 1 = right)
  };
  struct Wire {
    WireEndpoint a;  // First endpoint of wire
    WireEndpoint b;  // Second endpoint of wire
  };
  std::vector<Wire> completedWires;  // All completed wire connections

  // ===== CANVAS GRID SYSTEM =====
  int gridSpacing = 20;          // Spacing between grid lines (pixels)
  bool gridInitialized = false;  // Has grid been initialized after ImGui setup
  std::vector<sf::RectangleShape> vLines;  // Vertical grid lines for canvas
  std::vector<sf::RectangleShape> hLines;  // Horizontal grid lines for canvas
  sf::Color gridColor =
      sf::Color(180, 50, 50, 150);  // Grid line color (deep red)
  sf::Color canvasBackColor =
      sf::Color(255, 253, 248);  // Canvas background (cream paper)
  sf::Color appBackColor =
      sf::Color(45, 45, 48);  // Application background (dark)

 public:
  Circuit circuit;

 private:
  /**
   * Handles SFML window events (close, resize, etc.)
   * Also passes events to ImGui for UI interaction.
   * Window resize triggers canvas grid regeneration.
   */
  void handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
      ImGui::SFML::ProcessEvent(window, event);  // Let ImGui handle UI events

      if (event.type == sf::Event::Closed) window.close();

      if (event.type == sf::Event::Resized) {
        window.setView(
            sf::View(sf::FloatRect(0, 0, event.size.width, event.size.height)));
        windowSize = ImVec2(event.size.width, event.size.height);
        generateCanvasGrid();  // Regenerate canvas grid for new window size
      }
    }
  }

  /**
   * Renders the main menu bar at the top of the application.
   * Contains: File, Edit, Window, and Help menus with standard actions.
   */
  void renderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
      if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New")) {
          // ...
        }
        if (ImGui::MenuItem("Open")) {
          // ...
        }
        if (ImGui::BeginMenu("Save")) {
          if (ImGui::MenuItem("Canvas as PNG")) {
            // ...
          }
          if (ImGui::MenuItem("Measurements as TXT")) {
            // ...
          }
          if (ImGui::MenuItem("Graph as PNG")) {
            // ...
          }
          if (ImGui::MenuItem("Simulation Results")) {
            // ...
          }
          ImGui::EndMenu();
        }
        if (ImGui::MenuItem("Close Window")) {
          window.close();
        }
        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Edit")) {
        if (ImGui::MenuItem("Undo")) {
          // ...
        }
        if (ImGui::MenuItem("Redo")) {
          // ...
        }
        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Window")) {
        if (ImGui::MenuItem(isFullScreen ? "Exit Full Screen"
                                         : "Full Screen")) {
          isFullScreen = !isFullScreen;
          // toggle
        }
        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Help")) {
        if (ImGui::MenuItem("Documentation")) {
          std::string url =
              "https://version.aalto.fi/gitlab/elec-a7151-2023/"
              "circuit-simulator-3/-/blob/main/README.md";
#ifdef _WIN32
          system(("start " + url).c_str());
#elif __APPLE__
          system(("open " + url).c_str());
#else
          system(("xdg-open " + url).c_str());
#endif
        }
        ImGui::EndMenu();
      }

      ImGui::EndMainMenuBar();
    }
  }

  /**
   * Renders the main toolbar below the menu bar.
   * Contains: Settings popup, Play button, Zoom controls, and component
   * buttons. Settings popup includes measurement options and grid spacing
   * control.
   */
  void renderSimpleToolbar() {
    ImGui::SetNextWindowPos(ImVec2(0, ImGui::GetFrameHeight()));
    ImGui::SetNextWindowSize(ImVec2(windowSize.x, 50));
    ImGui::Begin("Toolbar", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoTitleBar);

    if (ImGui::Button("Settings")) {
      ImGui::OpenPopup("SettingsPopup");
    }
    if (ImGui::BeginPopup("SettingsPopup")) {
      // Measurement settings
      ImGui::Text("Measurements:");
      ImGui::MenuItem("RMS", nullptr, &measureRMS);
      ImGui::MenuItem("Mean", nullptr, &measureMean);
      ImGui::MenuItem("Max", nullptr, &measureMax);
      ImGui::MenuItem("Min", nullptr, &measureMin);
      ImGui::MenuItem("Show Graph", nullptr, &showGraph);

      ImGui::Separator();

      // Grid settings for canvas
      ImGui::Text("Canvas Grid:");
      bool gridSpacingChanged =
          ImGui::SliderInt("Grid Spacing", &gridSpacing, 10, 50);
      if (gridSpacingChanged) {
        generateCanvasGrid();
      }

      ImGui::EndPopup();
    }

    ImGui::SameLine();
    if (ImGui::Button("Play")) {
      solution_ = MNASolver::solveDC(circuit);
    }

    ImGui::SameLine();
    if (ImGui::Button("Zoom In")) {
      // ...
    }

    ImGui::SameLine();
    ImGui::Separator();
    ImGui::SameLine();

    renderComponentButtons();

    ImGui::End();
  }

  /**
   * Renders component creation buttons and their popup dialogs.
   * Available components: Resistor, Inductor, Capacitor, Wire, Voltage Source,
   * Ground. Each button opens a popup for entering component parameters (name,
   * nodes, value).
   */
  void renderComponentButtons() {
    // Resistor
    if (ImGui::Button("Resistor")) {
      ImGui::OpenPopup("ResistorPopup");
    }

    ImGui::SameLine();
    if (ImGui::Button("Inductor")) {
      ImGui::OpenPopup("InductorPopup");
    }

    ImGui::SameLine();
    if (ImGui::Button("Capacitor")) {
      ImGui::OpenPopup("CapacitorPopup");
    }

    ImGui::SameLine();
    // WIRE: no popup, directly start wire mode
    if (ImGui::Button("Wire")) {
      wireMode = true;
      isDrawingWire = false;
    }

    ImGui::SameLine();
    if (ImGui::Button("Voltage Source")) {
      ImGui::OpenPopup("VoltagePopup");
    }

    ImGui::SameLine();
    if (ImGui::Button("GND")) {
      ImGui::OpenPopup("GNDPopup");
    }

    // popups
    if (ImGui::BeginPopup("ResistorPopup")) {
      ImGui::Text("Add Resistor");
      static char name[32] = "";
      static int nodeA = 0, nodeB = 0;
      static float value = 0.0f;

      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (ohm)", &value);

      if (ImGui::Button("Add")) {
        circuit.addResistor(name, value, nodeA, nodeB);
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }

    if (ImGui::BeginPopup("InductorPopup")) {
      ImGui::Text("Add Inductor");
      static char name[32] = "";
      static int nodeA = 0, nodeB = 0;
      static float value = 0.0f;
      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (H)", &value);

      if (ImGui::Button("Add")) {
        // circuit.addInductor(...)
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }

    if (ImGui::BeginPopup("CapacitorPopup")) {
      ImGui::Text("Add Capacitor");
      static char name[32] = "";
      static int nodeA = 0, nodeB = 0;
      static float value = 0.0f;
      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (F)", &value);

      if (ImGui::Button("Add")) {
        // circuit.addCapacitor(...)
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }

    if (ImGui::BeginPopup("VoltagePopup")) {
      ImGui::Text("Add Voltage Source");
      static char name[32] = "";
      static int nodeA = 0, nodeB = 0;
      static float value = 0.0f;
      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (V)", &value);

      if (ImGui::Button("Add")) {
        circuit.addVoltageSource(name, value, nodeA, nodeB);
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }

    if (ImGui::BeginPopup("GNDPopup")) {
      ImGui::Text("Add Ground");
      static char name[32] = "";
      static int node = 0;
      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node", &node);

      if (ImGui::Button("Add")) {
        // circuit.addGround(...)
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }
  }

  /**
   * Renders the left sidebar showing the list of components in the circuit.
   * Displays each component with its name, connected nodes, and value.
   * Updates automatically when components are added or modified.
   */
  void renderComponentBar() {
    ImGui::SetNextWindowPos(ImVec2(0, ImGui::GetFrameHeight() + 50));
    ImGui::SetNextWindowSize(
        ImVec2(200, windowSize.y - ImGui::GetFrameHeight() - 50));
    ImGui::Begin("Components", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);
    ImGui::Text("Components");

    if (!circuit.getComponents().empty()) {
      for (const auto& comp : circuit.getComponents()) {
        ImGui::Text("%s %d %d %.2f", comp->getName().c_str(),
                    comp->getNodes()[0], comp->getNodes()[1], comp->getValue());
      }
    } else {
      ImGui::Text("No components added");
    }

    ImGui::End();
  }

  /**
   * Renders the main canvas area where circuit components are placed and
   * edited. Features:
   * - Grid background for component alignment
   * - Draggable components with rotation support (Ctrl+R)
   * - Interactive wire drawing system with anchor snapping
   * - Real-time wire preview with axis locking
   * - Component leg visualization and connection points
   */
  void renderCanvas() {
    // Set canvas window position and size
    ImVec2 canvasWindowPos = ImVec2(200, ImGui::GetFrameHeight() + 50);
    ImVec2 canvasWindowSize =
        ImVec2(windowSize.x - 400, windowSize.y - ImGui::GetFrameHeight() - 50);

    ImGui::SetNextWindowPos(canvasWindowPos);
    ImGui::SetNextWindowSize(canvasWindowSize);
    ImGui::Begin("Canvas", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);

    ImGui::Text("Canvas Area");

    ImVec2 canvasPos = ImGui::GetCursorScreenPos();
    ImVec2 canvasSize = ImGui::GetContentRegionAvail();
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    // Draw canvas background and grid
    drawCanvasBackground();

    // --- init component positions
    int compIndex = 0;
    for (const auto& comp : circuit.getComponents()) {
      if (componentPositions.find(comp.get()) == componentPositions.end()) {
        componentPositions[comp.get()] =
            ImVec2(canvasPos.x + 50.0f + (compIndex * 100.0f),
                   canvasPos.y + 50.0f + (compIndex * 50.0f));
      }
      compIndex++;
    }

    // map nodes to average positions of connected components
    static std::map<int, ImVec2> nodePositions;
    nodePositions.clear();

    std::map<int, std::vector<Component*>> nodeToComponents;
    for (const auto& comp : circuit.getComponents()) {
      for (int node : comp->getNodes()) {
        nodeToComponents[node].push_back(comp.get());
      }
    }
    for (const auto& [node, comps] : nodeToComponents) {
      ImVec2 avg(0, 0);
      for (Component* c : comps) {
        avg.x += componentPositions[c].x;
        avg.y += componentPositions[c].y;
      }
      avg.x /= comps.size();
      avg.y /= comps.size();
      nodePositions[node] = avg;
    }

    //
    // we need component state (pos + rotation) to get leg positions
    //
    struct ComponentState {
      ImVec2 pos;
      float rotation;
    };
    static std::map<Component*, ComponentState> componentStates;

    float componentRadius = 10.0f;
    float legLength = (10.0f * 96.0f) / 25.4f;  // ~26px

    // collect all leg anchors so wire mode can snap to them
    struct Anchor {
      Component* comp;
      int leg;  // 0 = left, 1 = right
      ImVec2 pos;
    };
    std::vector<Anchor> anchors;
    anchors.reserve(circuit.getComponents().size() * 2);

    //
    // DRAGGABLE COMPONENTS + collect anchors
    //
    for (const auto& comp : circuit.getComponents()) {
      if (componentStates.find(comp.get()) == componentStates.end()) {
        componentStates[comp.get()] = {componentPositions[comp.get()], 0.0f};
      }

      ComponentState& state = componentStates[comp.get()];
      ImVec2& pos = state.pos;

      std::string label = "##comp" + comp->getName();
      ImGui::SetCursorScreenPos(
          ImVec2(pos.x - componentRadius, pos.y - componentRadius));
      ImGui::InvisibleButton(label.c_str(),
                             ImVec2(componentRadius * 2, componentRadius * 2));

      if (ImGui::IsItemActive() &&
          ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
        pos.x += ImGui::GetIO().MouseDelta.x;
        pos.y += ImGui::GetIO().MouseDelta.y;
      }

      if (ImGui::IsItemActive() && ImGui::GetIO().KeyCtrl &&
          ImGui::IsKeyPressed(ImGuiKey_R)) {
        state.rotation += 90.0f;
        if (state.rotation >= 360.0f) state.rotation = 0.0f;
      }

      float angle = state.rotation * 3.14159f / 180.0f;
      ImVec2 leftEnd(pos.x - componentRadius - legLength, pos.y);
      ImVec2 rightEnd(pos.x + componentRadius + legLength, pos.y);
      ImVec2 namePos(pos.x - componentRadius, pos.y - componentRadius - 15);

      auto rotatePoint = [&pos, angle](ImVec2& p) {
        float s = sin(angle);
        float co = cos(angle);
        float dx = p.x - pos.x;
        float dy = p.y - pos.y;
        p.x = pos.x + (dx * co - dy * s);
        p.y = pos.y + (dx * s + dy * co);
      };

      rotatePoint(leftEnd);
      rotatePoint(rightEnd);
      rotatePoint(namePos);

      drawList->AddCircleFilled(pos, componentRadius, IM_COL32(255, 0, 0, 255));
      drawList->AddLine(pos, leftEnd, IM_COL32(255, 0, 0, 255), 2.0f);
      drawList->AddLine(pos, rightEnd, IM_COL32(255, 0, 0, 255), 2.0f);
      drawList->AddText(namePos, IM_COL32(255, 255, 255, 255),
                        comp->getName().c_str());

      // collect this component's leg anchors
      anchors.push_back({comp.get(), 0, leftEnd});
      anchors.push_back({comp.get(), 1, rightEnd});
    }

    // ---- WIRE INTERACTION ----
    // keep these across frames
    static bool hasStart = false;
    static bool startIsAnchor = false;
    static WireEndpoint startAnchor;  // when start is on a component leg
    static ImVec2 startFreePos;       // when start is just on canvas

    auto getLegPos = [&](Component* compPtr, int leg) -> ImVec2 {
      auto it = componentStates.find(compPtr);
      if (it == componentStates.end()) return ImVec2(0, 0);
      ComponentState st = it->second;
      ImVec2 pos = st.pos;
      float angle = st.rotation * 3.14159f / 180.0f;
      ImVec2 pt;
      if (leg == 0) {
        pt = ImVec2(pos.x - componentRadius - legLength, pos.y);
      } else {
        pt = ImVec2(pos.x + componentRadius + legLength, pos.y);
      }
      float s = sin(angle);
      float co = cos(angle);
      float dx = pt.x - pos.x;
      float dy = pt.y - pos.y;
      pt.x = pos.x + (dx * co - dy * s);
      pt.y = pos.y + (dx * s + dy * co);
      return pt;
    };

    if (wireMode) {
      ImVec2 mousePos = ImGui::GetMousePos();

      // ✅ use the canvas area from the top
      bool mouseInCanvas = (mousePos.x >= canvasPos.x &&
                            mousePos.x <= canvasPos.x + canvasSize.x &&
                            mousePos.y >= canvasPos.y &&
                            mousePos.y <= canvasPos.y + canvasSize.y);

      const float cursorSize = 16.0f;
      const float SNAP_RADIUS = 28.0f;

      // find nearest anchor (for snap)
      int nearestIdx = -1;
      if (mouseInCanvas) {
        float nearestDist2 = SNAP_RADIUS * SNAP_RADIUS;
        for (int i = 0; i < (int)anchors.size(); ++i) {
          float dx = anchors[i].pos.x - mousePos.x;
          float dy = anchors[i].pos.y - mousePos.y;
          float d2 = dx * dx + dy * dy;
          if (d2 < nearestDist2) {
            nearestDist2 = d2;
            nearestIdx = i;
          }
        }
      }

      if (mouseInCanvas) {
        // crosshair
        drawList->AddLine(ImVec2(mousePos.x - cursorSize, mousePos.y),
                          ImVec2(mousePos.x + cursorSize, mousePos.y),
                          IM_COL32(255, 255, 255, 255), 1.0f);
        drawList->AddLine(ImVec2(mousePos.x, mousePos.y - cursorSize),
                          ImVec2(mousePos.x, mousePos.y + cursorSize),
                          IM_COL32(255, 255, 255, 255), 1.0f);
        ImGui::SetMouseCursor(ImGuiMouseCursor_None);

        // highlight snap anchor
        if (nearestIdx != -1) {
          drawList->AddCircleFilled(anchors[nearestIdx].pos, 5.0f,
                                    IM_COL32(255, 230, 0, 255));
        }

        // FIRST CLICK: start wire EVEN IF NO ANCHOR
        if (!isDrawingWire && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
          if (nearestIdx != -1) {
            startAnchor.comp = anchors[nearestIdx].comp;
            startAnchor.leg = anchors[nearestIdx].leg;
            startIsAnchor = true;
          } else {
            startFreePos = mousePos;
            startIsAnchor = false;
          }
          isDrawingWire = true;
          hasStart = true;
        }

        // PREVIEW
        if (isDrawingWire && hasStart) {
          // start position
          ImVec2 startPos = startIsAnchor
                                ? getLegPos(startAnchor.comp, startAnchor.leg)
                                : startFreePos;

          // end position (snap if near anchor)
          ImVec2 endPos = mousePos;
          WireEndpoint endAnchor;
          bool haveEndAnchor = false;
          if (nearestIdx != -1) {
            endPos = anchors[nearestIdx].pos;
            endAnchor.comp = anchors[nearestIdx].comp;
            endAnchor.leg = anchors[nearestIdx].leg;
            haveEndAnchor = true;
          }

          // axis lock
          float dx = endPos.x - startPos.x;
          float dy = endPos.y - startPos.y;
          if (fabsf(dx) >= fabsf(dy))
            endPos.y = startPos.y;
          else
            endPos.x = startPos.x;

          // ALWAYS draw preview
          drawList->AddLine(startPos, endPos,
                            haveEndAnchor ? IM_COL32(100, 200, 255, 255)
                                          : IM_COL32(100, 200, 255, 128),
                            2.0f);

          // SECOND CLICK: finish
          if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            // only store if both ends are on components (your old model)
            if (startIsAnchor && haveEndAnchor &&
                endAnchor.comp != startAnchor.comp) {
              Wire w;
              w.a = startAnchor;
              w.b = endAnchor;
              completedWires.push_back(w);
            }
            // stop drawing either way
            isDrawingWire = false;
            hasStart = false;
          }
        }

      } else {
        ImGui::SetMouseCursor(ImGuiMouseCursor_Arrow);
      }

      // right click cancels
      if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        isDrawingWire = false;
        hasStart = false;
        wireMode = false;
        ImGui::SetMouseCursor(ImGuiMouseCursor_Arrow);
      }
    } else {
      ImGui::SetMouseCursor(ImGuiMouseCursor_Arrow);
    }

    // always draw stored wires, but recompute positions from components
    for (const auto& w : completedWires) {
      ImVec2 p1 = getLegPos(w.a.comp, w.a.leg);
      ImVec2 p2 = getLegPos(w.b.comp, w.b.leg);

      // keep straight 0/90 degrees
      float dx = p2.x - p1.x;
      float dy = p2.y - p1.y;
      if (fabsf(dx) >= fabsf(dy)) {
        p2.y = p1.y;
      } else {
        p2.x = p1.x;
      }

      drawList->AddLine(p1, p2, IM_COL32(100, 200, 255, 255), 2.0f);
    }

    // draw node points
    for (const auto& [node, pos] : nodePositions) {
      ImU32 nodeColor =
          (node == 0) ? IM_COL32(128, 128, 128, 255) : IM_COL32(0, 255, 0, 255);
      drawList->AddCircleFilled(pos, 2.0f, nodeColor);
    }

    ImGui::End();
  }

  /**
   * Renders the right sidebar showing simulation measurements and results.
   * Displays node voltages, component currents, and analysis graphs.
   * Content depends on measurement options selected in settings.
   */
  void renderMeasurements() {
    ImGui::SetNextWindowPos(
        ImVec2(windowSize.x - 200, ImGui::GetFrameHeight() + 50));
    ImGui::SetNextWindowSize(
        ImVec2(200, windowSize.y - ImGui::GetFrameHeight() - 50));
    ImGui::Begin("Measurements", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);
    ImGui::Text("Measurements");

    if (measureRMS || measureMean || measureMax || measureMin) {
      int num_nodes = circuit.getNodeCount();
      if (solution_.size() >= num_nodes) {
        for (int i = 0; i < num_nodes; ++i) {
          ImGui::Text("Node %d Voltage: %.4f V", (i + 1), solution_(i));
        }
        std::vector<std::string> current_names;
        for (const auto& comp : circuit.getComponents()) {
          if (dynamic_cast<VoltageSource*>(comp.get()) ||
              dynamic_cast<Inductor*>(comp.get())) {
            current_names.push_back(comp->getName());
          }
        }
        int current_idx_offset = num_nodes;
        for (size_t i = 0; i < current_names.size(); ++i) {
          if (current_idx_offset + (int)i < solution_.size()) {
            ImGui::Text("%s Current: %.4f A", current_names[i].c_str(),
                        solution_(current_idx_offset + i));
          }
        }
      } else {
        ImGui::Text("No simulation data.");
      }
    } else {
      ImGui::Text("No measurements selected");
    }

    if (showGraph) {
      ImGui::Text("Graph display not implemented");
    }

    ImGui::End();
  }

  /**
   * Main update loop - handles ImGui updates and renders all UI panels.
   * Called every frame before render().
   * Order: ImGui update -> Initialize grid -> Render all panels
   */
  void update() {
    ImGui::SFML::Update(window, deltaClock.restart());

    // Initialize canvas grid after ImGui is ready (first frame only)
    if (!gridInitialized) {
      generateCanvasGrid();
      gridInitialized = true;
    }

    // Render all UI panels in order
    renderMenuBar();        // Top menu (File, Edit, Window, Help)
    renderSimpleToolbar();  // Toolbar with settings and component buttons
    renderComponentBar();   // Left sidebar with component list
    renderCanvas();         // Main canvas area with grid and components
    renderMeasurements();   // Right sidebar with simulation results
  }

  /**
   * Main render function - draws the entire application frame.
   * Order: Background -> SFML shapes -> ImGui content -> Display
   */
  void render() {
    window.clear(appBackColor);  // Dark background for application
    ImGui::SFML::Render(window);
    window.display();
  }

  /**
   * Canvas Grid System Functions
   * These functions handle the grid that appears only in the canvas area
   */

  /**
   * Initializes the canvas grid system.
   * Called once in constructor after SFML/ImGui setup.
   */
  void initCanvasGrids() { generateCanvasGrid(); }

  /**
   * Generates grid lines for the canvas area only.
   * Creates both vertical and horizontal lines based on current canvas
   * dimensions. Grid is positioned to align with the canvas window area.
   */
  void generateCanvasGrid() {
    vLines.clear();
    hLines.clear();

    // Calculate canvas area dimensions
    float canvasStartX = 200.0f;  // Offset for component sidebar
    float canvasStartY =
        ImGui::GetFrameHeight() + 50.0f;        // Menu + toolbar height
    float canvasWidth = windowSize.x - 400.0f;  // Subtract sidebars (200 + 200)
    float canvasHeight = windowSize.y - ImGui::GetFrameHeight() - 50.0f;

    // Safety check for valid dimensions
    if (canvasWidth <= 0 || canvasHeight <= 0) return;

    // Generate vertical grid lines
    for (float x = canvasStartX; x <= canvasStartX + canvasWidth;
         x += gridSpacing) {
      sf::RectangleShape line(sf::Vector2f(1.0f, canvasHeight));
      line.setPosition(x, canvasStartY);
      line.setFillColor(gridColor);
      vLines.push_back(line);
    }

    // Generate horizontal grid lines
    for (float y = canvasStartY; y <= canvasStartY + canvasHeight;
         y += gridSpacing) {
      sf::RectangleShape line(sf::Vector2f(canvasWidth, 1.0f));
      line.setPosition(canvasStartX, y);
      line.setFillColor(gridColor);
      hLines.push_back(line);
    }
  }

  /**
   * Draws the canvas background and grid.
   * This function draws the background and grid using ImGui's draw list
   * to ensure proper layering within the canvas window.
   */
  void drawCanvasBackground() {
    ImVec2 canvasPos = ImGui::GetCursorScreenPos();
    ImVec2 canvasSize = ImGui::GetContentRegionAvail();
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    // Convert SFML colors to ImGui format
    ImU32 paperColor = IM_COL32(255, 253, 248, 255);  // Cream paper color
    ImU32 redGridColor = IM_COL32(180, 50, 50, 150);  // Deep red grid

    // Draw paper background
    drawList->AddRectFilled(
        canvasPos,
        ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y),
        paperColor);

    // Draw grid lines within canvas area
    // Vertical lines
    for (float x = canvasPos.x; x <= canvasPos.x + canvasSize.x;
         x += gridSpacing) {
      drawList->AddLine(ImVec2(x, canvasPos.y),
                        ImVec2(x, canvasPos.y + canvasSize.y), redGridColor,
                        1.0f);
    }

    // Horizontal lines
    for (float y = canvasPos.y; y <= canvasPos.y + canvasSize.y;
         y += gridSpacing) {
      drawList->AddLine(ImVec2(canvasPos.x, y),
                        ImVec2(canvasPos.x + canvasSize.x, y), redGridColor,
                        1.0f);
    }
  }
};
