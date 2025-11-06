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

class App {
 public:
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
  // state
  std::map<Component*, ImVec2> componentPositions;
  Eigen::VectorXd solution_;

  sf::RenderWindow window;
  sf::Clock deltaClock;
  bool isFullScreen;
  ImVec2 windowSize;

  // measurement toggles
  bool measureRMS;
  bool measureMean;
  bool measureMax;
  bool measureMin;
  bool showGraph;

  // wire drawing (single source of truth!)
  bool wireMode;
  bool isDrawingWire;
  ImVec2 wireStart;

  // NEW: wire endpoints attached to component legs
  struct WireEndpoint {
    Component* comp = nullptr;
    int leg = 0;  // 0 = left, 1 = right
  };
  struct Wire {
    WireEndpoint a;
    WireEndpoint b;
  };
  std::vector<Wire> completedWires;  // now stores attached wires

 public:
  Circuit circuit;

 private:
  void handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
      ImGui::SFML::ProcessEvent(window, event);
      if (event.type == sf::Event::Closed) window.close();

      if (event.type == sf::Event::Resized) {
        window.setView(
            sf::View(sf::FloatRect(0, 0, event.size.width, event.size.height)));
        windowSize = ImVec2(event.size.width, event.size.height);
      }
    }
  }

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
      ImGui::MenuItem("RMS", nullptr, &measureRMS);
      ImGui::MenuItem("Mean", nullptr, &measureMean);
      ImGui::MenuItem("Max", nullptr, &measureMax);
      ImGui::MenuItem("Min", nullptr, &measureMin);
      ImGui::MenuItem("Show Graph", nullptr, &showGraph);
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

  void renderCanvas() {
    ImGui::SetNextWindowPos(ImVec2(200, ImGui::GetFrameHeight() + 50));
    ImGui::SetNextWindowSize(ImVec2(
        windowSize.x - 400, windowSize.y - ImGui::GetFrameHeight() - 50));
    ImGui::Begin("Canvas", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);

    ImGui::Text("Canvas Area");

    ImVec2 canvasPos = ImGui::GetCursorScreenPos();
    ImVec2 canvasSize = ImGui::GetContentRegionAvail();
    ImDrawList* drawList = ImGui::GetWindowDrawList();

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

  void update() {
    ImGui::SFML::Update(window, deltaClock.restart());
    renderMenuBar();
    renderSimpleToolbar();
    renderComponentBar();
    renderCanvas();
    renderMeasurements();
  }

  void render() {
    window.clear(sf::Color(45, 45, 48));
    ImGui::SFML::Render(window);
    window.display();
  }
};
