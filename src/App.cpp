#include <SFML/Graphics.hpp>

#include "Circuit.hpp"
#include "MNASolver.hpp"
#include "imgui-SFML.h"
#include "imgui.h"
class App {
 private:
 private:
  std::map<Component*, ImVec2> componentPositions;
  Eigen::VectorXd solution_;

  sf::RenderWindow window;
  sf::Clock deltaClock;  // Add clock for delta time
  bool isFullScreen;
  ImVec2 windowSize;
  bool measureRMS = false;
  bool measureMean = false;
  bool measureMax = false;
  bool measureMin = false;
  bool showGraph = false;

 public:
  Circuit circuit;
  App() : isFullScreen(false) {
    window.create(sf::VideoMode(1280, 720),
                  "Circuit Simulator");  // Use specific resolution
    window.setFramerateLimit(60);        // Set framerate limit
    // ImGui-SFML init can be [[nodiscard]], so check it:
    if (!ImGui::SFML::Init(window)) {
      // handle error somehow — for now just close the window
      window.close();
    }
    windowSize = ImVec2(window.getSize().x, window.getSize().y);
  }

  void run() {
    while (window.isOpen()) {
      handleEvents();
      update();
      render();
    }
  }

  ~App() { ImGui::SFML::Shutdown(); }

 private:
  void handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
      ImGui::SFML::ProcessEvent(window,
                                event);  // Pass window as first parameter
      if (event.type == sf::Event::Closed) window.close();

      // Handle window resize
      if (event.type == sf::Event::Resized) {
        window.setView(
            sf::View(sf::FloatRect(0, 0, event.size.width, event.size.height)));
        windowSize = ImVec2(event.size.width, event.size.height);
      }
    }
  }

  //   Menubar:
  // 	File -> New, Open, Save, Close window
  // 	              Save -> save canvas drawing in png file
  // 			Measurements in txt file
  // 			Graph in png file (if window opened on canvas)
  // 			** Simulation Ran 	-> all measurements done
  // -> graph window opened (if selected)
  // -> Hit save to save in a folder
  // 	Edit -> Undo, Redo
  // 	Window -> Exit Full Screen, Full Screen
  // Help -> click to version.aalto.fi Readme page

  void renderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
      if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New")) {
          // Handle New
        }
        if (ImGui::MenuItem("Open")) {
          // Handle Open
        }
        if (ImGui::BeginMenu("Save")) {
          if (ImGui::MenuItem("Canvas as PNG")) {
            // Save canvas
          }
          if (ImGui::MenuItem("Measurements as TXT")) {
            // Save measurements
          }
          if (ImGui::MenuItem("Graph as PNG")) {
            // Save graph
          }
          if (ImGui::MenuItem("Simulation Results")) {
            // Save all measurements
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
          // Handle Undo
        }
        if (ImGui::MenuItem("Redo")) {
          // Handle Redo
        }
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Window")) {
        if (ImGui::MenuItem(isFullScreen ? "Exit Full Screen"
                                         : "Full Screen")) {
          isFullScreen = !isFullScreen;
          // Handle fullscreen toggle
        }
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Help")) {
        if (ImGui::MenuItem("Documentation")) {
          // Open version.aalto.fi Readme page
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

    // Toolbar buttons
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
      // make runsimulator
      solution_ = MNASolver::solveDC(circuit);
    }

    ImGui::SameLine();
    if (ImGui::Button("Zoom In")) {
      // Handle zoom in
    }

    // Add vertical separator
    ImGui::SameLine();
    ImGui::Separator();
    ImGui::SameLine();

    // Component buttons on the same line
    renderComponentButtons();

    ImGui::End();
  }

  void renderComponentButtons() {
    // Component buttons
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
    if (ImGui::Button("Wire")) {
      ImGui::OpenPopup("WirePopup");
    }

    ImGui::SameLine();
    if (ImGui::Button("Voltage Source")) {
      ImGui::OpenPopup("VoltagePopup");
    }

    ImGui::SameLine();
    if (ImGui::Button("GND")) {
      ImGui::OpenPopup("GNDPopup");
    }

    // Popups for each component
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
        // Call your addResistor function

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

      ImGui::Separator();

      if (ImGui::Button("Add")) {
        // Handle adding inductor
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

      ImGui::Separator();

      if (ImGui::Button("Add")) {
        // Handle adding capacitor
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }

    if (ImGui::BeginPopup("WirePopup")) {
      ImGui::Text("Add Wire");
      static char name[32] = "";
      static int nodeA = 0, nodeB = 0;

      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);

      ImGui::Separator();

      if (ImGui::Button("Add")) {
        // Handle adding wire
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
      // Popups for each component
      static char name[32] = "";
      static int nodeA = 0, nodeB = 0;
      static float value = 0.0f;

      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (V)", &value);

      ImGui::Separator();

      if (ImGui::Button("Add")) {
        // Add voltage source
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

      ImGui::Separator();

      if (ImGui::Button("Add")) {
        // Handle adding ground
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
    // Add component list here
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

    float componentRadius = (5.0f * 96.0f) / (2.0f * 25.4f);
    float nodeRadius = 3.0f;  // Small dot for node connection points

    // Store component and node positions
    static std::map<int, ImVec2>
        nodePositions;  // Position for each node number

    // Initialize component positions
    int compIndex = 0;
    for (const auto& comp : circuit.getComponents()) {
      if (componentPositions.find(comp.get()) == componentPositions.end()) {
        componentPositions[comp.get()] =
            ImVec2(canvasPos.x + 50.0f + (compIndex * 100.0f),
                   canvasPos.y + 50.0f + (compIndex * 50.0f));
      }
      compIndex++;
    }

    // Calculate node positions (average of all components connected to that
    // node)
    std::map<int, std::vector<Component*>> nodeToComponents;
    for (const auto& comp : circuit.getComponents()) {
      for (int node : comp->getNodes()) {
        nodeToComponents[node].push_back(comp.get());
      }
    }

    // Calculate average position for each node
    for (const auto& [node, components] : nodeToComponents) {
      ImVec2 avgPos(0, 0);
      for (Component* comp : components) {
        avgPos.x += componentPositions[comp].x;
        avgPos.y += componentPositions[comp].y;
      }
      avgPos.x /= components.size();
      avgPos.y /= components.size();
      nodePositions[node] = avgPos;
    }

    // ===== DRAW LINES FROM COMPONENTS TO THEIR NODES =====
    for (const auto& comp : circuit.getComponents()) {
      ImVec2 compPos = componentPositions[comp.get()];

      // Draw line from component to each of its nodes
      for (int node : comp->getNodes()) {
        ImVec2 nodePos = nodePositions[node];

        // Draw wire from component to node
        drawList->AddLine(compPos, nodePos,
                          IM_COL32(100, 200, 255, 255),  // Light blue wire
                          2.0f);
      }
    }

    // ===== DRAW NODE POINTS =====
    for (const auto& [node, pos] : nodePositions) {
      // Draw node as a small circle
      ImU32 nodeColor = IM_COL32(0, 255, 0, 255);  // Green for nodes
      if (node == 0) {
        nodeColor = IM_COL32(128, 128, 128, 255);  // Gray for ground
      }

      drawList->AddCircleFilled(pos, nodeRadius, nodeColor);

      // Draw node number
      char nodeLabel[16];
      snprintf(nodeLabel, sizeof(nodeLabel), "%d", node);
      drawList->AddText(ImVec2(pos.x + nodeRadius + 3, pos.y - 7),
                        IM_COL32(255, 255, 0, 255),  // Yellow text
                        nodeLabel);
    }

    // ===== DRAW DRAGGABLE COMPONENTS =====
    for (const auto& comp : circuit.getComponents()) {
      ImVec2& pos = componentPositions[comp.get()];

      // Create invisible button for interaction
      std::string label = "##comp" + comp->getName();
      ImGui::SetCursorScreenPos(
          ImVec2(pos.x - componentRadius, pos.y - componentRadius));
      ImGui::InvisibleButton(label.c_str(),
                             ImVec2(componentRadius * 2, componentRadius * 2));

      // Handle dragging
      if (ImGui::IsItemActive() &&
          ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
        pos.x += ImGui::GetIO().MouseDelta.x;
        pos.y += ImGui::GetIO().MouseDelta.y;
      }

      // Change color when hovering or dragging
      // ImU32 color = IM_COL32(255, 0, 0, 255);
      // if (ImGui::IsItemHovered()) {
      //   color = IM_COL32(255, 100, 100, 255);
      // }
      // if (ImGui::IsItemActive()) {
      //   color = IM_COL32(255, 150, 0, 255);
      // }

      // Draw the component
      drawList->AddCircleFilled(pos, componentRadius, IM_COL32(255, 0, 0, 255));

      // Draw component name
      drawList->AddText(ImVec2(pos.x + componentRadius + 5, pos.y - 7),
                        IM_COL32(255, 255, 255, 255), comp->getName().c_str());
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
    // Add measurement display
    if (measureRMS || measureMean || measureMax || measureMin) {
      // Display voltage measurements for each node
      const int num_nodes = circuit.getNodeCount();
      for (int i = 0; i < num_nodes; ++i) {
        ImGui::Text("Node %d Voltage: %.4f V", (i + 1), solution_(i));
      }

      // Display current measurements for voltage sources and inductors
      std::vector<std::string> current_names;
      for (const auto& comp : circuit.getComponents()) {
        if (dynamic_cast<VoltageSource*>(comp.get()) ||
            dynamic_cast<Inductor*>(comp.get())) {
          current_names.push_back(comp->getName());
        }
      }

      int current_idx_offset = num_nodes;
      for (size_t i = 0; i < current_names.size(); ++i) {
        ImGui::Text("%s Current: %.4f A", current_names[i].c_str(),
                    solution_(current_idx_offset + i));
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
    ImGui::SFML::Update(window, deltaClock.restart());  // Use actual delta time
    renderMenuBar();
    renderSimpleToolbar();
    renderComponentBar();
    renderCanvas();
    renderMeasurements();
  }

  void render() {
    window.clear(sf::Color(45, 45, 48));  // Dark background
    ImGui::SFML::Render(window);
    window.display();
  }
};
