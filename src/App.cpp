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

    // Set professional dark theme
    setProfessionalTheme();

    windowSize = ImVec2(window.getSize().x, window.getSize().y);

    // Initialize grid system
    initCanvasGrids();

    // Load component images
    loadComponentImages();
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

  // Visual wire structure for drawing persistent wires on canvas
  struct VisualWire {
    ImVec2 startPos;  // Start position of wire
    ImVec2 endPos;    // End position of wire
    int startComponentIndex =
        -1;                      // Component index for start (-1 = free point)
    int startNodeIndex = -1;     // Node index for start
    int endComponentIndex = -1;  // Component index for end (-1 = free point)
    int endNodeIndex = -1;       // Node index for end
    ImU32 color = IM_COL32(255, 0, 0, 255);  // Wire color
    float thickness = 2.5f;                  // Wire line thickness
  };
  std::vector<VisualWire> visualWires;  // All wires drawn on canvas

  // Wire drawing state
  bool isWireSnapped = false;      // Is cursor currently snapped to a node
  ImVec2 wireCurrentEnd;           // Current wire end position (follows cursor)
  int snappedComponentIndex = -1;  // Component index that cursor is snapped to
  int snappedNodeIndex =
      -1;  // Node index (0=nodeA, 1=nodeB) that cursor is snapped to
  ImVec2 snappedNodePosition;  // Actual position of the snapped node

  // Wire start connection info
  int wireStartComponentIndex = -1;  // Component index where wire started
  int wireStartNodeIndex = -1;       // Node index where wire started

  // ===== CANVAS GRID SYSTEM =====
  static const int gridSpacing =
      30;  // Fixed spacing for component node alignment (pixels)
  bool gridInitialized = false;  // Has grid been initialized after ImGui setup
  std::vector<sf::RectangleShape> vLines;  // Vertical grid lines for canvas
  std::vector<sf::RectangleShape> hLines;  // Horizontal grid lines for canvas
  sf::Color gridColor =
      sf::Color(180, 180, 180, 100);  // Grid line color (subtle grey)
  sf::Color canvasBackColor =
      sf::Color(250, 250, 250);  // Canvas background (clean white)
  sf::Color appBackColor =
      sf::Color(37, 37, 38);  // Application background (professional dark)

  // ===== COMPONENT IMAGE SYSTEM =====
  std::map<std::string, sf::Texture>
      componentTextures;  // Component image textures
  std::map<std::string, sf::Sprite>
      componentSprites;       // Component sprites for rendering
  bool imagesLoaded = false;  // Images loaded flag

  // ===== VISUAL COMPONENT SYSTEM =====
  struct VisualComponent {
    std::string name;          // Component name (R1, L1, C1, etc.)
    std::string type;          // Component type (resistor, inductor, etc.)
    ImVec2 position;           // Position on canvas
    ImVec2 size;               // Component size
    float rotation = 0.0f;     // Rotation angle in degrees
    float value = 0.0f;        // Component value
    int nodeA = 0, nodeB = 0;  // Connected nodes
    ImU32 color =
        IM_COL32(70, 130, 180, 255);  // Professional steel blue component color
    bool isSelected = false;          // Selection state

    VisualComponent(const std::string& n, const std::string& t, ImVec2 pos)
        : name(n), type(t), position(pos), size(60, 20) {}
  };

  std::vector<VisualComponent>
      visualComponents;              // All visual components on canvas
  int selectedComponentIndex = -1;   // Currently selected component (-1 = none)
  bool isDraggingComponent = false;  // Is user dragging a component
  ImVec2 dragOffset;                 // Offset for smooth dragging

  // ===== MULTI-SELECTION SYSTEM =====
  bool isSelecting = false;  // Is user currently drag-selecting
  ImVec2 selectionStart;     // Starting position of selection rectangle
  ImVec2 selectionEnd;       // Current end position of selection rectangle
  std::vector<int> selectedComponents;  // Indices of all selected components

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

    // Set uniform button dimensions
    float buttonHeight = 50.0f;  // Full toolbar height
    float buttonWidth = 80.0f;   // Fixed width for all buttons

    // Add spacing between buttons and remove button rounding
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(4.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);  // No button radius

    // Light blue color for all toolbar buttons
    ImGui::PushStyleColor(ImGuiCol_Button,
                          ImVec4(0.4f, 0.7f, 1.0f, 1.0f));  // Light blue
    ImGui::PushStyleColor(
        ImGuiCol_ButtonHovered,
        ImVec4(0.5f, 0.8f, 1.0f, 1.0f));  // Lighter blue on hover
    ImGui::PushStyleColor(
        ImGuiCol_ButtonActive,
        ImVec4(0.3f, 0.6f, 0.9f, 1.0f));  // Darker blue when clicked

    if (ImGui::Button("Settings", ImVec2(buttonWidth, buttonHeight))) {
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
      ImGui::Text("Canvas Grid: Fixed 30px spacing");
      ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f),
                         "Grid optimized for component alignment");

      ImGui::EndPopup();
    }

    ImGui::SameLine();
    if (ImGui::Button("Play", ImVec2(buttonWidth, buttonHeight))) {
      solution_ = MNASolver::solveDC(circuit);
    }

    ImGui::SameLine();
    if (ImGui::Button("Zoom In", ImVec2(buttonWidth, buttonHeight))) {
      // ...
    }

    ImGui::SameLine();
    ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
    ImGui::SameLine();

    renderComponentButtons();

    // Restore original colors and spacing
    ImGui::PopStyleColor(3);  // Pop button colors
    ImGui::PopStyleVar(2);    // Pop spacing and rounding

    ImGui::End();
  }

  /**
   * Renders component creation buttons and their popup dialogs.
   * Available components: Resistor, Inductor, Capacitor, Wire, Voltage Source,
   * Ground. Each button opens a popup for entering component parameters (name,
   * nodes, value).
   */
  void renderComponentButtons() {
    // Use same button dimensions as toolbar
    float buttonHeight = 50.0f;
    float buttonWidth = 80.0f;  // Fixed width for all buttons

    // Component buttons with images
    // Resistor
    bool resistorClicked = false;
    if (componentTextures.find("resistor") != componentTextures.end()) {
      ImGui::PushID("resistor");
      resistorClicked =
          ImGui::ImageButton(componentTextures["resistor"],
                             sf::Vector2f(buttonWidth, buttonHeight));
      ImGui::PopID();
    } else {
      resistorClicked =
          ImGui::Button("Resistor", ImVec2(buttonWidth, buttonHeight));
    }
    if (resistorClicked) {
      wireMode = false;  // Disable wire mode when other component is selected
      ImGui::OpenPopup("ResistorPopup");
    }

    ImGui::SameLine();
    // Inductor
    bool inductorClicked = false;
    if (componentTextures.find("inductor") != componentTextures.end()) {
      ImGui::PushID("inductor");
      inductorClicked =
          ImGui::ImageButton(componentTextures["inductor"],
                             sf::Vector2f(buttonWidth - 40, buttonHeight - 25));
      ImGui::PopID();
    } else {
      inductorClicked =
          ImGui::Button("Inductor", ImVec2(buttonWidth, buttonHeight));
    }
    if (inductorClicked) {
      wireMode = false;  // Disable wire mode when other component is selected
      ImGui::OpenPopup("InductorPopup");
    }

    ImGui::SameLine();
    // Capacitor
    bool capacitorClicked = false;
    if (componentTextures.find("capacitor") != componentTextures.end()) {
      ImGui::PushID("capacitor");
      capacitorClicked =
          ImGui::ImageButton(componentTextures["capacitor"],
                             sf::Vector2f(buttonWidth - 40, buttonHeight - 25));
      ImGui::PopID();
    } else {
      capacitorClicked =
          ImGui::Button("Capacitor", ImVec2(buttonWidth, buttonHeight));
    }
    if (capacitorClicked) {
      wireMode = false;  // Disable wire mode when other component is selected
      ImGui::OpenPopup("CapacitorPopup");
    }

    ImGui::SameLine();
    // Wire
    bool wireClicked = false;
    if (componentTextures.find("wire") != componentTextures.end()) {
      ImGui::PushID("wire");
      wireClicked =
          ImGui::ImageButton(componentTextures["wire"],
                             sf::Vector2f(buttonWidth - 40, buttonHeight - 25));
      ImGui::PopID();
    } else {
      wireClicked = ImGui::Button("Wire", ImVec2(buttonWidth, buttonHeight));
    }
    if (wireClicked) {
      wireMode = true;
      isDrawingWire = false;
    }

    ImGui::SameLine();
    // Voltage Source
    bool voltageClicked = false;
    if (componentTextures.find("voltage_source") != componentTextures.end()) {
      ImGui::PushID("voltage_source");
      voltageClicked =
          ImGui::ImageButton(componentTextures["voltage_source"],
                             sf::Vector2f(buttonWidth - 40, buttonHeight - 25));
      ImGui::PopID();
    } else {
      voltageClicked =
          ImGui::Button("Voltage\nSource", ImVec2(buttonWidth, buttonHeight));
    }
    if (voltageClicked) {
      wireMode = false;  // Disable wire mode when other component is selected
      ImGui::OpenPopup("VoltagePopup");
    }

    ImGui::SameLine();
    // Current Source
    bool currentClicked = false;
    if (componentTextures.find("current_source") != componentTextures.end()) {
      ImGui::PushID("current_source");
      currentClicked =
          ImGui::ImageButton(componentTextures["current_source"],
                             sf::Vector2f(buttonWidth - 40, buttonHeight - 25));
      ImGui::PopID();
    } else {
      currentClicked =
          ImGui::Button("Current\nSource", ImVec2(buttonWidth, buttonHeight));
    }
    if (currentClicked) {
      wireMode = false;  // Disable wire mode when other component is selected
      ImGui::OpenPopup("CurrentPopup");
    }

    ImGui::SameLine();
    // Ground
    bool groundClicked = false;
    if (componentTextures.find("ground") != componentTextures.end()) {
      ImGui::PushID("ground");
      groundClicked =
          ImGui::ImageButton(componentTextures["ground"],
                             sf::Vector2f(buttonWidth - 40, buttonHeight - 25));
      ImGui::PopID();
    } else {
      groundClicked = ImGui::Button("GND", ImVec2(buttonWidth, buttonHeight));
    }
    if (groundClicked) {
      wireMode = false;  // Disable wire mode when other component is selected
      ImGui::OpenPopup("GNDPopup");
    }

    // Component creation popups
    if (ImGui::BeginPopup("ResistorPopup")) {
      ImGui::Text("Add Resistor");
      static char name[32] = "R1";
      static int nodeA = 0, nodeB = 0;
      static float value = 1000.0f;

      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (ohm)", &value);

      if (ImGui::Button("Add")) {
        // Add to circuit logic
        circuit.addResistor(name, value, nodeA, nodeB);

        // Add visual component to canvas
        ImVec2 canvasCenter = ImVec2(windowSize.x / 2, windowSize.y / 2);
        VisualComponent resistor(name, "resistor", canvasCenter);
        resistor.value = value;
        resistor.nodeA = nodeA;
        resistor.nodeB = nodeB;
        resistor.color =
            IM_COL32(101, 67, 33, 255);  // Professional brown for resistors
        visualComponents.push_back(resistor);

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
      static char name[32] = "L1";
      static int nodeA = 0, nodeB = 0;
      static float value = 0.001f;
      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (H)", &value);

      if (ImGui::Button("Add")) {
        // circuit.addInductor(...) - implement when available

        // Add visual component to canvas
        ImVec2 canvasCenter = ImVec2(windowSize.x / 2, windowSize.y / 2);
        VisualComponent inductor(name, "inductor", canvasCenter);
        inductor.value = value;
        inductor.nodeA = nodeA;
        inductor.nodeB = nodeB;
        inductor.color =
            IM_COL32(30, 144, 255, 255);  // Professional blue for inductors
        visualComponents.push_back(inductor);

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
      static char name[32] = "C1";
      static int nodeA = 0, nodeB = 0;
      static float value = 0.000001f;
      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (F)", &value);

      if (ImGui::Button("Add")) {
        // circuit.addCapacitor(...) - implement when available

        // Add visual component to canvas
        ImVec2 canvasCenter = ImVec2(windowSize.x / 2, windowSize.y / 2);
        VisualComponent capacitor(name, "capacitor", canvasCenter);
        capacitor.value = value;
        capacitor.nodeA = nodeA;
        capacitor.nodeB = nodeB;
        capacitor.color =
            IM_COL32(255, 140, 0, 255);  // Professional orange for capacitors
        visualComponents.push_back(capacitor);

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
      static char name[32] = "V1";
      static int nodeA = 0, nodeB = 0;
      static float value = 5.0f;
      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (V)", &value);

      if (ImGui::Button("Add")) {
        // Add to circuit logic
        circuit.addVoltageSource(name, value, nodeA, nodeB);

        // Add visual component to canvas
        ImVec2 canvasCenter = ImVec2(windowSize.x / 2, windowSize.y / 2);
        VisualComponent voltageSource(name, "voltage_source", canvasCenter);
        voltageSource.value = value;
        voltageSource.nodeA = nodeA;
        voltageSource.nodeB = nodeB;
        voltageSource.color = IM_COL32(
            220, 20, 60, 255);  // Professional crimson for voltage sources
        voltageSource.size = ImVec2(50, 50);  // Make it circular/square
        voltageSource.rotation = 90.0f;  // Set vertical orientation by default
        visualComponents.push_back(voltageSource);

        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }

    if (ImGui::BeginPopup("CurrentPopup")) {
      ImGui::Text("Add Current Source");
      static char name[32] = "I1";
      static int nodeA = 0, nodeB = 0;
      static float value = 0.001f;
      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node A", &nodeA);
      ImGui::InputInt("Node B", &nodeB);
      ImGui::InputFloat("Value (A)", &value);

      if (ImGui::Button("Add")) {
        // circuit.addCurrentSource(...) - implement when available

        // Add visual component to canvas
        ImVec2 canvasCenter = ImVec2(windowSize.x / 2, windowSize.y / 2);
        VisualComponent currentSource(name, "current_source", canvasCenter);
        currentSource.value = value;
        currentSource.nodeA = nodeA;
        currentSource.nodeB = nodeB;
        currentSource.color = IM_COL32(
            34, 139, 34, 255);  // Professional forest green for current sources
        currentSource.size =
            ImVec2(50, 50);  // Make it circular/square like voltage source
        currentSource.rotation = 90.0f;  // Set vertical orientation by default
        visualComponents.push_back(currentSource);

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
      static char name[32] = "GND";
      static int node = 0;
      ImGui::InputText("Name", name, 32);
      ImGui::InputInt("Node", &node);

      if (ImGui::Button("Add")) {
        // circuit.addGround(...) - implement when available

        // Add visual component to canvas
        ImVec2 canvasCenter = ImVec2(windowSize.x / 2, windowSize.y / 2);
        VisualComponent ground(name, "ground", canvasCenter);
        ground.nodeA = node;
        ground.nodeB = node;  // Ground only has one connection
        ground.color =
            IM_COL32(64, 64, 64, 255);  // Professional dark grey for ground
        ground.size = ImVec2(30, 30);   // Smaller size for ground symbol
        visualComponents.push_back(ground);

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
        ImVec2(150, windowSize.y - ImGui::GetFrameHeight() - 50));
    ImGui::Begin("Components", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);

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
    ImVec2 canvasWindowPos = ImVec2(150, ImGui::GetFrameHeight() + 50);
    ImVec2 canvasWindowSize =
        ImVec2(windowSize.x - 350, windowSize.y - ImGui::GetFrameHeight() - 50);

    ImGui::SetNextWindowPos(canvasWindowPos);
    ImGui::SetNextWindowSize(canvasWindowSize);
    ImGui::Begin("##Canvas", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoTitleBar);

    ImVec2 canvasPos = ImGui::GetCursorScreenPos();
    ImVec2 canvasSize = ImGui::GetContentRegionAvail();
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    // Draw canvas background and grid
    drawCanvasBackground();

    // Draw and handle visual components
    drawAndHandleVisualComponents(canvasPos, canvasSize, drawList);

    // Draw all completed wires
    drawVisualWires(drawList);

    // Wire mode with snapping and drawing functionality
    if (wireMode) {
      ImVec2 mousePos = ImGui::GetMousePos();

      // Check if mouse is within canvas area
      bool mouseInCanvas = (mousePos.x >= canvasPos.x &&
                            mousePos.x <= canvasPos.x + canvasSize.x &&
                            mousePos.y >= canvasPos.y &&
                            mousePos.y <= canvasPos.y + canvasSize.y);

      // Check if any popup is currently open (this would override the cursor)
      bool anyPopupOpen = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId);

      if (mouseInCanvas && !anyPopupOpen) {
        // Hide system cursor
        ImGui::SetMouseCursor(ImGuiMouseCursor_None);

        // Find closest component node for snapping
        auto [componentIndex, nodeIndex] = findClosestComponentNode(mousePos);

        ImVec2 cursorPos = mousePos;
        bool snapToNode = (componentIndex != -1);

        if (snapToNode) {
          // Snap to component node
          auto [nodeA, nodeB] =
              getComponentNodePositions(visualComponents[componentIndex]);
          cursorPos = (nodeIndex == 0) ? nodeA : nodeB;

          // Store snapping info
          isWireSnapped = true;
          snappedComponentIndex = componentIndex;
          snappedNodeIndex = nodeIndex;
          snappedNodePosition = cursorPos;

          // Draw highlighted node circle
          const float nodeRadius = 8.0f;
          const ImU32 nodeHighlightColor =
              IM_COL32(255, 255, 0, 200);  // Yellow highlight
          drawList->AddCircleFilled(cursorPos, nodeRadius, nodeHighlightColor);
          drawList->AddCircle(cursorPos, nodeRadius, IM_COL32(255, 0, 0, 255),
                              0, 2.0f);
        } else {
          isWireSnapped = false;
          snappedComponentIndex = -1;
        }

        // Draw custom red crosshair cursor
        const float crossSize = 12.0f;
        const ImU32 crossColor = IM_COL32(255, 0, 0, 255);
        drawList->AddLine(ImVec2(cursorPos.x - crossSize, cursorPos.y),
                          ImVec2(cursorPos.x + crossSize, cursorPos.y),
                          crossColor, 2.5f);
        drawList->AddLine(ImVec2(cursorPos.x, cursorPos.y - crossSize),
                          ImVec2(cursorPos.x, cursorPos.y + crossSize),
                          crossColor, 2.5f);

        // Handle wire drawing
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
          if (!isDrawingWire) {
            // Start new wire
            wireStart = cursorPos;
            isDrawingWire = true;
            wireCurrentEnd = cursorPos;

            // Store start connection info
            if (isWireSnapped) {
              wireStartComponentIndex = snappedComponentIndex;
              wireStartNodeIndex = snappedNodeIndex;
            } else {
              wireStartComponentIndex = -1;
              wireStartNodeIndex = -1;
            }
          } else {
            // End current wire - create and store the visual wire
            ImVec2 wireEnd = wireCurrentEnd;  // Use constrained position
                                              // instead of raw cursor

            VisualWire newWire;
            newWire.startPos = wireStart;
            newWire.endPos = wireEnd;

            // Set start connection info
            newWire.startComponentIndex = wireStartComponentIndex;
            newWire.startNodeIndex = wireStartNodeIndex;

            // Set end connection info
            if (isWireSnapped) {
              newWire.endComponentIndex = snappedComponentIndex;
              newWire.endNodeIndex = snappedNodeIndex;
            } else {
              newWire.endComponentIndex = -1;
              newWire.endNodeIndex = -1;
            }

            // Add wire to collection
            visualWires.push_back(newWire);

            // Continue drawing from the end point (chained wiring)
            wireStart = wireEnd;  // End becomes new start
            wireCurrentEnd = wireEnd;

            // Transfer end connection info to start connection info for next
            // wire
            if (isWireSnapped) {
              wireStartComponentIndex = snappedComponentIndex;
              wireStartNodeIndex = snappedNodeIndex;
            } else {
              wireStartComponentIndex = -1;
              wireStartNodeIndex = -1;
            }
            // Note: isDrawingWire remains true to continue chained drawing

            printf(
                "Wire created from (%.1f, %.1f) to (%.1f, %.1f) - continuing "
                "from end point\n",
                newWire.startPos.x, newWire.startPos.y, wireEnd.x, wireEnd.y);
          }
        }

        // Update wire end position while drawing
        if (isDrawingWire) {
          // Constrain wire to 90-degree angles (horizontal or vertical only)
          ImVec2 constrainedEnd = cursorPos;
          float deltaX = abs(cursorPos.x - wireStart.x);
          float deltaY = abs(cursorPos.y - wireStart.y);

          // Choose direction with larger movement
          if (deltaX > deltaY) {
            // Horizontal movement - lock Y to start position
            constrainedEnd.y = wireStart.y;
          } else {
            // Vertical movement - lock X to start position
            constrainedEnd.x = wireStart.x;
          }

          wireCurrentEnd = constrainedEnd;

          // Draw the wire being drawn (constrained to orthogonal)
          const ImU32 wireColor = IM_COL32(255, 0, 0, 255);
          drawList->AddLine(wireStart, wireCurrentEnd, wireColor, 3.0f);

          // Draw start point
          drawList->AddCircleFilled(wireStart, 4.0f, IM_COL32(0, 255, 0, 255));

          // Draw guide lines to show the orthogonal constraint
          const ImU32 guideColor =
              IM_COL32(255, 255, 0, 100);  // Semi-transparent yellow

          // Draw horizontal guide line
          drawList->AddLine(ImVec2(wireStart.x - 20, wireStart.y),
                            ImVec2(wireStart.x + 20, wireStart.y), guideColor,
                            1.0f);
          // Draw vertical guide line
          drawList->AddLine(ImVec2(wireStart.x, wireStart.y - 20),
                            ImVec2(wireStart.x, wireStart.y + 20), guideColor,
                            1.0f);
        }

      } else {
        // Restore original cursor when outside canvas or popup is open
        ImGui::SetMouseCursor(ImGuiMouseCursor_Arrow);
      }

      // Right-click to end current wire chain without starting new wire
      if (ImGui::IsMouseClicked(ImGuiMouseButton_Right) && isDrawingWire) {
        isDrawingWire = false;         // Stop drawing chain
        wireStartComponentIndex = -1;  // Reset start connection info
        wireStartNodeIndex = -1;
      }

      // ESC key to exit wire mode or cancel current wire
      if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
        if (isDrawingWire) {
          isDrawingWire = false;         // Cancel current wire
          wireStartComponentIndex = -1;  // Reset start connection info
          wireStartNodeIndex = -1;
        } else {
          wireMode = false;  // Exit wire mode
        }
      }
    } else {
      // Ensure cursor is reset to normal when wire mode is not active
      ImGui::SetMouseCursor(ImGuiMouseCursor_Arrow);
      isDrawingWire = false;  // Reset drawing state
    }

    // Remove old component position initialization - using new visual component
    // system instead

    // ---- WIRE INTERACTION (DISABLED - needs to be updated for new visual
    // component system) ----
    // TODO: Implement wire system for visual components
    /*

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

    */
    // Wire system commented out - needs to be reimplemented for new visual
    // component system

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
   * Order: Background -> ImGui content -> SFML component sprites -> Display
   */
  void render() {
    window.clear(appBackColor);  // Dark background for application
    ImGui::SFML::Render(window);

    // Draw component sprites on top of ImGui
    for (const auto& pair : componentSprites) {
      window.draw(pair.second);
    }

    window.display();
  }

  /**
   * Sets up professional dark theme for ImGui interface
   */
  void setProfessionalTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    // Professional dark theme colors
    colors[ImGuiCol_Text] = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.15f, 0.15f, 0.15f, 0.94f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.18f, 0.18f, 0.18f, 1.00f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.12f, 0.12f, 0.12f, 0.94f);
    colors[ImGuiCol_Border] = ImVec4(0.30f, 0.30f, 0.30f, 0.50f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.20f, 0.20f, 0.20f, 0.54f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.30f, 0.30f, 0.30f, 0.40f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.35f, 0.35f, 0.35f, 0.67f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 0.51f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.12f, 0.12f, 0.12f, 0.53f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.41f, 0.41f, 0.41f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.51f, 0.51f, 0.51f, 1.00f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.52f, 0.88f, 1.00f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.26f, 0.59f, 0.98f, 0.40f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.06f, 0.53f, 0.98f, 1.00f);
    colors[ImGuiCol_Header] = ImVec4(0.26f, 0.59f, 0.98f, 0.31f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.80f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_Separator] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.10f, 0.40f, 0.75f, 0.78f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.10f, 0.40f, 0.75f, 1.00f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(0.26f, 0.59f, 0.98f, 0.20f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.67f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.26f, 0.59f, 0.98f, 0.95f);
    colors[ImGuiCol_Tab] = ImVec4(0.18f, 0.35f, 0.58f, 0.86f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.80f);
    colors[ImGuiCol_TabActive] = ImVec4(0.20f, 0.41f, 0.68f, 1.00f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.07f, 0.10f, 0.15f, 0.97f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.14f, 0.26f, 0.42f, 1.00f);
    colors[ImGuiCol_PlotLines] = ImVec4(0.61f, 0.61f, 0.61f, 1.00f);
    colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
    colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    colors[ImGuiCol_TableHeaderBg] = ImVec4(0.19f, 0.19f, 0.20f, 1.00f);
    colors[ImGuiCol_TableBorderStrong] = ImVec4(0.31f, 0.31f, 0.35f, 1.00f);
    colors[ImGuiCol_TableBorderLight] = ImVec4(0.23f, 0.23f, 0.25f, 1.00f);
    colors[ImGuiCol_TableRowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(0.26f, 0.59f, 0.98f, 0.35f);
    colors[ImGuiCol_DragDropTarget] = ImVec4(1.00f, 1.00f, 0.00f, 0.90f);
    colors[ImGuiCol_NavHighlight] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
    colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.20f);
    colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.35f);

    // Professional styling
    style.WindowRounding = 5.0f;
    style.ChildRounding = 3.0f;
    style.FrameRounding = 3.0f;
    style.PopupRounding = 3.0f;
    style.ScrollbarRounding = 3.0f;
    style.GrabRounding = 3.0f;
    style.TabRounding = 3.0f;
    style.WindowBorderSize = 1.0f;
    style.ChildBorderSize = 1.0f;
    style.PopupBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;
    style.TabBorderSize = 0.0f;
    style.WindowPadding = ImVec2(8.0f, 8.0f);
    style.FramePadding = ImVec2(8.0f, 4.0f);
    style.ItemSpacing = ImVec2(8.0f, 4.0f);
    style.ItemInnerSpacing = ImVec2(4.0f, 4.0f);
    style.TouchExtraPadding = ImVec2(0.0f, 0.0f);
    style.IndentSpacing = 21.0f;
    style.ScrollbarSize = 14.0f;
    style.GrabMinSize = 10.0f;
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
    ImU32 paperColor = IM_COL32(250, 250, 250, 255);  // Clean white canvas
    ImU32 lightGreyGridColor =
        IM_COL32(180, 180, 180, 100);  // Subtle grid lines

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
                        ImVec2(x, canvasPos.y + canvasSize.y),
                        lightGreyGridColor, 1.0f);
    }

    // Horizontal lines
    for (float y = canvasPos.y; y <= canvasPos.y + canvasSize.y;
         y += gridSpacing) {
      drawList->AddLine(ImVec2(canvasPos.x, y),
                        ImVec2(canvasPos.x + canvasSize.x, y),
                        lightGreyGridColor, 1.0f);
    }
  }

  /**
   * Draws and handles interaction with visual components on canvas.
   * Features: Drawing components, selection, dragging, rotation with Ctrl+R,
   * multi-selection with drag rectangle
   */
  void drawAndHandleVisualComponents(ImVec2 canvasPos, ImVec2 canvasSize,
                                     ImDrawList* drawList) {
    ImVec2 mousePos = ImGui::GetMousePos();
    bool mouseInCanvas =
        (mousePos.x >= canvasPos.x &&
         mousePos.x <= canvasPos.x + canvasSize.x &&
         mousePos.y >= canvasPos.y && mousePos.y <= canvasPos.y + canvasSize.y);

    // Handle mouse input for component interaction
    if (mouseInCanvas && !wireMode) {
      handleComponentSelection(mousePos, drawList);
    }

    // Handle dragging of selected components
    handleComponentDragging(mousePos);

    // Handle rotation with Ctrl+R for selected components
    handleComponentRotation();

    // Draw all visual components
    for (const auto& comp : visualComponents) {
      drawVisualComponentWithImage(comp, drawList);
    }

    // Draw group bounding box for selected components
    if (selectedComponents.size() > 1) {
      drawGroupBoundingBox(drawList);
    }
  }

  /**
   * Handles component selection logic including single-click, multi-selection,
   * and drag-selection rectangle. Selected components remain grouped until
   * mouse click on empty space or ESC key is pressed.
   */
  void handleComponentSelection(ImVec2 mousePos, ImDrawList* drawList) {
    // Handle ESC key to clear selection
    if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
      clearAllSelections();
      selectedComponents.clear();
      selectedComponentIndex = -1;
      isDraggingComponent = false;
      isSelecting = false;
      return;
    }

    // Left mouse button pressed
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
      int clickedComponent = getComponentAtPosition(mousePos);

      if (clickedComponent >= 0) {
        // Clicked on a component
        if (!ImGui::GetIO().KeyCtrl) {
          // Check if clicked component is already in selection
          bool isAlreadySelected =
              std::find(selectedComponents.begin(), selectedComponents.end(),
                        clickedComponent) != selectedComponents.end();

          if (!isAlreadySelected) {
            // Single selection (clear others unless component is already
            // selected)
            clearAllSelections();
            selectedComponents.clear();
          }
        }

        // Toggle or add to selection
        if (std::find(selectedComponents.begin(), selectedComponents.end(),
                      clickedComponent) != selectedComponents.end()) {
          // Component already selected
          if (ImGui::GetIO().KeyCtrl) {
            // Remove from selection only if Ctrl is held
            selectedComponents.erase(
                std::remove(selectedComponents.begin(),
                            selectedComponents.end(), clickedComponent),
                selectedComponents.end());
            visualComponents[clickedComponent].isSelected = false;

            // Update selectedComponentIndex if we removed the current one
            if (selectedComponentIndex == clickedComponent) {
              selectedComponentIndex =
                  selectedComponents.empty() ? -1 : selectedComponents[0];
            }
          } else {
            // Component is already selected and no Ctrl - just setup dragging
            // for the group
            selectedComponentIndex = clickedComponent;
          }
        } else {
          // Add component to selection
          selectedComponents.push_back(clickedComponent);
          visualComponents[clickedComponent].isSelected = true;
          selectedComponentIndex = clickedComponent;
        }

        // Setup dragging for single component or group if we have selections
        if (!selectedComponents.empty()) {
          isDraggingComponent = true;
          dragOffset = ImVec2(
              mousePos.x - visualComponents[selectedComponentIndex].position.x,
              mousePos.y - visualComponents[selectedComponentIndex].position.y);
        }
      } else {
        // Clicked on empty space - clear selection or start drag selection
        if (!ImGui::GetIO().KeyCtrl) {
          clearAllSelections();
          selectedComponents.clear();
          selectedComponentIndex = -1;
        }

        // Start selection rectangle
        isSelecting = true;
        selectionStart = mousePos;
        selectionEnd = mousePos;
      }
    }

    // Handle drag selection rectangle
    if (isSelecting && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
      selectionEnd = mousePos;

      // Draw selection rectangle
      ImVec2 rectMin = ImVec2(std::min(selectionStart.x, selectionEnd.x),
                              std::min(selectionStart.y, selectionEnd.y));
      ImVec2 rectMax = ImVec2(std::max(selectionStart.x, selectionEnd.x),
                              std::max(selectionStart.y, selectionEnd.y));

      drawList->AddRect(rectMin, rectMax, IM_COL32(66, 135, 245, 255), 0.0f, 0,
                        2.0f);
      drawList->AddRectFilled(rectMin, rectMax, IM_COL32(66, 135, 245, 60));

      // Update selection based on rectangle
      updateRectangleSelection(rectMin, rectMax);
    }

    // Finish drag selection - keep components selected
    if (isSelecting && ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
      isSelecting = false;
      // Don't clear selection here - components remain selected
    }

    // Stop component dragging but keep selection
    if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
      isDraggingComponent = false;
      // Don't clear selection here - components remain selected as a group
    }
  }

  /**
   * Returns the index of the component at the given position, or -1 if none.
   */
  int getComponentAtPosition(ImVec2 mousePos) {
    // Check components in reverse order for top-most selection
    for (int i = visualComponents.size() - 1; i >= 0; i--) {
      const VisualComponent& comp = visualComponents[i];
      ImVec2 compMin = ImVec2(comp.position.x - comp.size.x / 2,
                              comp.position.y - comp.size.y / 2);
      ImVec2 compMax = ImVec2(comp.position.x + comp.size.x / 2,
                              comp.position.y + comp.size.y / 2);

      if (mousePos.x >= compMin.x && mousePos.x <= compMax.x &&
          mousePos.y >= compMin.y && mousePos.y <= compMax.y) {
        return i;
      }
    }
    return -1;
  }

  /**
   * Clears selection state for all components.
   */
  void clearAllSelections() {
    for (auto& comp : visualComponents) {
      comp.isSelected = false;
    }
  }

  /**
   * Updates component selection based on selection rectangle.
   */
  void updateRectangleSelection(ImVec2 rectMin, ImVec2 rectMax) {
    if (!ImGui::GetIO().KeyCtrl) {
      clearAllSelections();
      selectedComponents.clear();
    }

    for (int i = 0; i < visualComponents.size(); i++) {
      const VisualComponent& comp = visualComponents[i];
      ImVec2 compMin = ImVec2(comp.position.x - comp.size.x / 2,
                              comp.position.y - comp.size.y / 2);
      ImVec2 compMax = ImVec2(comp.position.x + comp.size.x / 2,
                              comp.position.y + comp.size.y / 2);

      // Check if component intersects with selection rectangle
      bool intersects = !(compMax.x < rectMin.x || compMin.x > rectMax.x ||
                          compMax.y < rectMin.y || compMin.y > rectMax.y);

      if (intersects) {
        if (std::find(selectedComponents.begin(), selectedComponents.end(),
                      i) == selectedComponents.end()) {
          selectedComponents.push_back(i);
          visualComponents[i].isSelected = true;
        }
      }
    }
  }

  /**
   * Handles dragging of selected components with grid snapping.
   */
  void handleComponentDragging(ImVec2 mousePos) {
    if (isDraggingComponent && !selectedComponents.empty() &&
        ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
      // Calculate movement delta
      ImVec2 newPos =
          ImVec2(mousePos.x - dragOffset.x, mousePos.y - dragOffset.y);

      // Snap to grid
      int snapX =
          ((int)(newPos.x + gridSpacing / 2) / gridSpacing) * gridSpacing;
      int snapY =
          ((int)(newPos.y + gridSpacing / 2) / gridSpacing) * gridSpacing;
      ImVec2 snappedPos = ImVec2(snapX, snapY);

      // Get reference component for calculating delta
      if (selectedComponentIndex >= 0 &&
          selectedComponentIndex < visualComponents.size()) {
        ImVec2 delta = ImVec2(
            snappedPos.x - visualComponents[selectedComponentIndex].position.x,
            snappedPos.y - visualComponents[selectedComponentIndex].position.y);

        // Move all selected components by the same delta
        for (int compIndex : selectedComponents) {
          if (compIndex >= 0 && compIndex < visualComponents.size()) {
            visualComponents[compIndex].position.x += delta.x;
            visualComponents[compIndex].position.y += delta.y;
          }
        }
      }
    }
  }

  /**
   * Handles rotation of selected components with Ctrl+R.
   * Rotates the entire component including its visual representation and node
   * positions while maintaining original component dimensions.
   */
  void handleComponentRotation() {
    if (!selectedComponents.empty() && ImGui::GetIO().KeyCtrl &&
        ImGui::IsKeyPressed(ImGuiKey_R)) {
      for (int compIndex : selectedComponents) {
        if (compIndex >= 0 && compIndex < visualComponents.size()) {
          VisualComponent& comp = visualComponents[compIndex];

          // Update component rotation
          comp.rotation += 90.0f;
          if (comp.rotation >= 360.0f) {
            comp.rotation = 0.0f;
          }

          // Don't swap dimensions - let SFML handle the visual rotation
          // The component size should remain constant, only rotation changes
        }
      }
    }
  }

  /**
   * Draws a bounding box around all selected components to show they are
   * grouped.
   */
  void drawGroupBoundingBox(ImDrawList* drawList) {
    if (selectedComponents.empty()) return;

    // Calculate bounding box for all selected components
    ImVec2 minPos = ImVec2(FLT_MAX, FLT_MAX);
    ImVec2 maxPos = ImVec2(-FLT_MAX, -FLT_MAX);

    for (int compIndex : selectedComponents) {
      if (compIndex >= 0 && compIndex < visualComponents.size()) {
        const VisualComponent& comp = visualComponents[compIndex];
        ImVec2 compMin = ImVec2(comp.position.x - comp.size.x / 2 - 5,
                                comp.position.y - comp.size.y / 2 - 5);
        ImVec2 compMax = ImVec2(comp.position.x + comp.size.x / 2 + 5,
                                comp.position.y + comp.size.y / 2 + 5);

        minPos.x = std::min(minPos.x, compMin.x);
        minPos.y = std::min(minPos.y, compMin.y);
        maxPos.x = std::max(maxPos.x, compMax.x);
        maxPos.y = std::max(maxPos.y, compMax.y);
      }
    }

    // Add padding around the group
    float padding = 10.0f;
    minPos.x -= padding;
    minPos.y -= padding;
    maxPos.x += padding;
    maxPos.y += padding;

    // Draw dashed bounding box
    ImU32 groupBoxColor = IM_COL32(66, 135, 245, 180);
    ImU32 groupFillColor = IM_COL32(66, 135, 245, 30);

    // Fill background
    drawList->AddRectFilled(minPos, maxPos, groupFillColor);

    // Draw dashed border
    float dashLength = 8.0f;
    float gapLength = 4.0f;

    // Top edge
    drawDashedLine(drawList, ImVec2(minPos.x, minPos.y),
                   ImVec2(maxPos.x, minPos.y), groupBoxColor, 2.0f, dashLength,
                   gapLength);
    // Bottom edge
    drawDashedLine(drawList, ImVec2(minPos.x, maxPos.y),
                   ImVec2(maxPos.x, maxPos.y), groupBoxColor, 2.0f, dashLength,
                   gapLength);
    // Left edge
    drawDashedLine(drawList, ImVec2(minPos.x, minPos.y),
                   ImVec2(minPos.x, maxPos.y), groupBoxColor, 2.0f, dashLength,
                   gapLength);
    // Right edge
    drawDashedLine(drawList, ImVec2(maxPos.x, minPos.y),
                   ImVec2(maxPos.x, maxPos.y), groupBoxColor, 2.0f, dashLength,
                   gapLength);

    // Draw corner handles to show it's a group
    float handleSize = 6.0f;
    ImU32 handleColor = IM_COL32(255, 255, 255, 255);

    // Corner handles
    drawList->AddRectFilled(
        ImVec2(minPos.x - handleSize / 2, minPos.y - handleSize / 2),
        ImVec2(minPos.x + handleSize / 2, minPos.y + handleSize / 2),
        handleColor);
    drawList->AddRectFilled(
        ImVec2(maxPos.x - handleSize / 2, minPos.y - handleSize / 2),
        ImVec2(maxPos.x + handleSize / 2, minPos.y + handleSize / 2),
        handleColor);
    drawList->AddRectFilled(
        ImVec2(minPos.x - handleSize / 2, maxPos.y - handleSize / 2),
        ImVec2(minPos.x + handleSize / 2, maxPos.y + handleSize / 2),
        handleColor);
    drawList->AddRectFilled(
        ImVec2(maxPos.x - handleSize / 2, maxPos.y - handleSize / 2),
        ImVec2(maxPos.x + handleSize / 2, maxPos.y + handleSize / 2),
        handleColor);
  }

  /**
   * Draws a dashed line between two points.
   */
  void drawDashedLine(ImDrawList* drawList, ImVec2 start, ImVec2 end,
                      ImU32 color, float thickness, float dashLength,
                      float gapLength) {
    ImVec2 direction = ImVec2(end.x - start.x, end.y - start.y);
    float totalLength =
        sqrtf(direction.x * direction.x + direction.y * direction.y);

    if (totalLength < 0.001f) return;

    direction.x /= totalLength;
    direction.y /= totalLength;

    float currentPos = 0.0f;
    bool drawing = true;

    while (currentPos < totalLength) {
      float segmentLength = drawing ? dashLength : gapLength;
      float nextPos = std::min(currentPos + segmentLength, totalLength);

      if (drawing) {
        ImVec2 segmentStart = ImVec2(start.x + direction.x * currentPos,
                                     start.y + direction.y * currentPos);
        ImVec2 segmentEnd = ImVec2(start.x + direction.x * nextPos,
                                   start.y + direction.y * nextPos);
        drawList->AddLine(segmentStart, segmentEnd, color, thickness);
      }

      currentPos = nextPos;
      drawing = !drawing;
    }
  }

  /**
   * Draws a single visual component with appropriate shape and style.
   */
  void drawVisualComponent(const VisualComponent& comp, ImDrawList* drawList) {
    ImU32 componentColor = comp.color;
    ImU32 borderColor =
        comp.isSelected ? IM_COL32(255, 255, 0, 255) : IM_COL32(0, 0, 0, 255);
    float borderThickness = comp.isSelected ? 3.0f : 1.0f;

    ImVec2 min = ImVec2(comp.position.x - comp.size.x / 2,
                        comp.position.y - comp.size.y / 2);
    ImVec2 max = ImVec2(comp.position.x + comp.size.x / 2,
                        comp.position.y + comp.size.y / 2);

    // Draw component based on type
    if (comp.type == "resistor") {
      // Draw resistor as rectangle with zigzag pattern
      drawList->AddRectFilled(min, max, componentColor);
      drawList->AddRect(min, max, borderColor, 0.0f, 0, borderThickness);

      // Zigzag pattern for resistor
      float zigzagY = comp.position.y;
      float startX = min.x + 5;
      float endX = max.x - 5;
      float segmentWidth = (endX - startX) / 6;

      for (int i = 0; i < 6; i++) {
        float x1 = startX + i * segmentWidth;
        float x2 = startX + (i + 1) * segmentWidth;
        float y1 = zigzagY + ((i % 2 == 0) ? -5 : 5);
        float y2 = zigzagY + ((i % 2 == 0) ? 5 : -5);
        drawList->AddLine(ImVec2(x1, y1), ImVec2(x2, y2),
                          IM_COL32(0, 0, 0, 255), 2.0f);
      }

    } else if (comp.type == "capacitor") {
      // Draw capacitor as two parallel lines
      drawList->AddRectFilled(min, max, componentColor);
      drawList->AddRect(min, max, borderColor, 0.0f, 0, borderThickness);

      float lineX1 = comp.position.x - 8;
      float lineX2 = comp.position.x + 8;
      drawList->AddLine(ImVec2(lineX1, min.y + 5), ImVec2(lineX1, max.y - 5),
                        IM_COL32(0, 0, 0, 255), 3.0f);
      drawList->AddLine(ImVec2(lineX2, min.y + 5), ImVec2(lineX2, max.y - 5),
                        IM_COL32(0, 0, 0, 255), 3.0f);

    } else if (comp.type == "inductor") {
      // Draw inductor as coil/loops
      drawList->AddRectFilled(min, max, componentColor);
      drawList->AddRect(min, max, borderColor, 0.0f, 0, borderThickness);

      // Draw coil loops
      float loopWidth = comp.size.x / 4;
      float centerY = comp.position.y;
      for (int i = 0; i < 3; i++) {
        float centerX = min.x + 10 + i * loopWidth;
        drawList->AddCircle(ImVec2(centerX, centerY), loopWidth / 2 - 2,
                            IM_COL32(0, 0, 0, 255), 12, 2.0f);
      }

    } else if (comp.type == "voltage_source") {
      // Draw voltage source as circle with + and - symbols
      float radius = comp.size.x / 2;
      drawList->AddCircleFilled(comp.position, radius, componentColor);
      drawList->AddCircle(comp.position, radius, borderColor, 24,
                          borderThickness);

      // Plus and minus symbols
      drawList->AddLine(ImVec2(comp.position.x - 5, comp.position.y - 15),
                        ImVec2(comp.position.x + 5, comp.position.y - 15),
                        IM_COL32(255, 255, 255, 255), 2.0f);
      drawList->AddLine(ImVec2(comp.position.x, comp.position.y - 20),
                        ImVec2(comp.position.x, comp.position.y - 10),
                        IM_COL32(255, 255, 255, 255), 2.0f);
      drawList->AddLine(ImVec2(comp.position.x - 5, comp.position.y + 15),
                        ImVec2(comp.position.x + 5, comp.position.y + 15),
                        IM_COL32(255, 255, 255, 255), 2.0f);

    } else if (comp.type == "ground") {
      // Draw ground as triangular symbol
      drawList->AddTriangleFilled(ImVec2(comp.position.x, min.y),
                                  ImVec2(min.x, max.y), ImVec2(max.x, max.y),
                                  componentColor);
      drawList->AddTriangle(ImVec2(comp.position.x, min.y),
                            ImVec2(min.x, max.y), ImVec2(max.x, max.y),
                            borderColor, borderThickness);

      // Ground lines
      drawList->AddLine(ImVec2(min.x - 5, max.y), ImVec2(max.x + 5, max.y),
                        IM_COL32(0, 0, 0, 255), 3.0f);
      drawList->AddLine(ImVec2(min.x - 2, max.y + 3),
                        ImVec2(max.x + 2, max.y + 3), IM_COL32(0, 0, 0, 255),
                        2.0f);
      drawList->AddLine(ImVec2(min.x + 1, max.y + 6),
                        ImVec2(max.x - 1, max.y + 6), IM_COL32(0, 0, 0, 255),
                        1.0f);
    }

    // Draw component connection points (terminals) with proper rotation
    ImVec2 terminal1, terminal2;
    getRotatedTerminalPositions(comp, terminal1, terminal2);

    float terminalSize = 2.0f;
    drawList->AddCircleFilled(terminal1, terminalSize,
                              IM_COL32(0, 51, 153, 255));  // Blue terminals
    drawList->AddCircleFilled(terminal2, terminalSize,
                              IM_COL32(0, 51, 153, 255));
    drawList->AddCircle(terminal1, terminalSize, IM_COL32(0, 0, 0, 255), 12,
                        1.0f);
    drawList->AddCircle(terminal2, terminalSize, IM_COL32(0, 0, 0, 255), 12,
                        1.0f);

    // Draw component label
    ImVec2 labelPos = ImVec2(comp.position.x - 10, min.y - 15);
    drawList->AddText(labelPos, IM_COL32(0, 0, 0, 255), comp.name.c_str());

    // Draw component value
    if (comp.value != 0.0f) {
      char valueText[32];
      if (comp.type == "resistor") {
        snprintf(valueText, sizeof(valueText), "%.0fΩ", comp.value);
      } else if (comp.type == "capacitor") {
        snprintf(valueText, sizeof(valueText), "%.2eF", comp.value);
      } else if (comp.type == "inductor") {
        snprintf(valueText, sizeof(valueText), "%.3fH", comp.value);
      } else if (comp.type == "voltage_source") {
        snprintf(valueText, sizeof(valueText), "%.1fV", comp.value);
      } else {
        snprintf(valueText, sizeof(valueText), "%.2f", comp.value);
      }

      ImVec2 valuePos = ImVec2(comp.position.x - 15, max.y + 5);
      drawList->AddText(valuePos, IM_COL32(100, 100, 100, 255), valueText);
    }
  }

  /**
   * Loads component images from the resources folder.
   * Creates textures for each component type.
   * Falls back to drawing shapes if images can't be loaded.
   */
  void loadComponentImages() {
    std::vector<std::string> componentTypes = {
        "resistor",       "capacitor", "inductor", "voltage_source",
        "current_source", "ground",    "wire"};

    for (const std::string& type : componentTypes) {
      std::string imagePath = "resources/components/" + type + ".png";

      sf::Texture& texture = componentTextures[type];
      if (texture.loadFromFile(imagePath)) {
        imagesLoaded = true;
        printf("Loaded image for %s\n", type.c_str());
      } else {
        // Image couldn't be loaded, will use fallback drawing
        componentTextures.erase(type);
        printf("Could not load image for %s, using shape fallback\n",
               type.c_str());
      }
    }
  } /**
     * Draws a visual component using image if available, otherwise draws
     * shapes. Handles rotation, selection highlighting, and proper positioning.
     */
  void drawVisualComponentWithImage(const VisualComponent& comp,
                                    ImDrawList* drawList) {
    ImU32 borderColor =
        comp.isSelected ? IM_COL32(255, 255, 0, 255) : IM_COL32(0, 0, 0, 255);
    float borderThickness = comp.isSelected ? 3.0f : 1.0f;

    // Check if we have a texture for this component type
    if (componentTextures.find(comp.type) != componentTextures.end()) {
      // Prepare sprite for SFML rendering (similar to your approach)
      sf::Sprite& sprite = componentSprites[comp.name];
      sprite.setTexture(componentTextures[comp.type]);

      // Set origin to center (like your setSerial function)
      sf::Vector2u texSize = componentTextures[comp.type].getSize();
      sprite.setOrigin(texSize.x / 2.0f, texSize.y / 2.0f);

      // Set position and rotation (like your stimuli function)
      sprite.setPosition(comp.position.x, comp.position.y);
      sprite.setRotation(comp.rotation);

      // Scale to fit component size if needed
      float scaleX = comp.size.x / texSize.x;
      float scaleY = comp.size.y / texSize.y;
      sprite.setScale(scaleX, scaleY);

      // Draw selection border in ImGui if selected
      if (comp.isSelected) {
        ImVec2 min = ImVec2(comp.position.x - comp.size.x / 2,
                            comp.position.y - comp.size.y / 2);
        ImVec2 max = ImVec2(comp.position.x + comp.size.x / 2,
                            comp.position.y + comp.size.y / 2);
        drawList->AddRect(min, max, borderColor, 0.0f, 0, borderThickness);
      }

    } else {
      // Fall back to drawing shapes (existing implementation)
      drawVisualComponentWithShapes(comp, drawList);
    }

    // Always draw terminals, labels, and values (common to both image and shape
    // modes)
    drawComponentExtras(comp, drawList);
  }

  /**
   * Draws component using original shape-based method.
   * Used as fallback when images aren't available.
   */
  void drawVisualComponentWithShapes(const VisualComponent& comp,
                                     ImDrawList* drawList) {
    ImU32 componentColor = comp.color;
    ImU32 borderColor =
        comp.isSelected ? IM_COL32(255, 255, 0, 255) : IM_COL32(0, 0, 0, 255);
    float borderThickness =
        comp.isSelected ? 4.0f : 2.0f;  // Make borders bolder

    ImVec2 min = ImVec2(comp.position.x - comp.size.x / 2,
                        comp.position.y - comp.size.y / 2);
    ImVec2 max = ImVec2(comp.position.x + comp.size.x / 2,
                        comp.position.y + comp.size.y / 2);

    // Draw component based on type (original implementation)
    if (comp.type == "resistor") {
      drawList->AddRectFilled(min, max, componentColor);
      drawList->AddRect(min, max, borderColor, 0.0f, 0, borderThickness);

      // Zigzag pattern for resistor (bolder)
      float zigzagY = comp.position.y;
      float startX = min.x + 5;
      float endX = max.x - 5;
      float segmentWidth = (endX - startX) / 6;

      for (int i = 0; i < 6; i++) {
        float x1 = startX + i * segmentWidth;
        float x2 = startX + (i + 1) * segmentWidth;
        float y1 = zigzagY + ((i % 2 == 0) ? -5 : 5);
        float y2 = zigzagY + ((i % 2 == 0) ? 5 : -5);
        drawList->AddLine(ImVec2(x1, y1), ImVec2(x2, y2),
                          IM_COL32(0, 0, 0, 255), 3.0f);  // Bolder zigzag
      }

    } else if (comp.type == "capacitor") {
      drawList->AddRectFilled(min, max, componentColor);
      drawList->AddRect(min, max, borderColor, 0.0f, 0, borderThickness);

      float lineX1 = comp.position.x - 8;
      float lineX2 = comp.position.x + 8;
      drawList->AddLine(ImVec2(lineX1, min.y + 5), ImVec2(lineX1, max.y - 5),
                        IM_COL32(0, 0, 0, 255),
                        4.0f);  // Bolder capacitor lines
      drawList->AddLine(ImVec2(lineX2, min.y + 5), ImVec2(lineX2, max.y - 5),
                        IM_COL32(0, 0, 0, 255),
                        4.0f);  // Bolder capacitor lines

    } else if (comp.type == "inductor") {
      drawList->AddRectFilled(min, max, componentColor);
      drawList->AddRect(min, max, borderColor, 0.0f, 0, borderThickness);

      float loopWidth = comp.size.x / 4;
      float centerY = comp.position.y;
      for (int i = 0; i < 3; i++) {
        float centerX = min.x + 10 + i * loopWidth;
        drawList->AddCircle(ImVec2(centerX, centerY), loopWidth / 2 - 2,
                            IM_COL32(0, 0, 0, 255), 12,
                            3.0f);  // Bolder inductor coils
      }

    } else if (comp.type == "voltage_source") {
      float radius = comp.size.x / 2;
      drawList->AddCircleFilled(comp.position, radius, componentColor);
      drawList->AddCircle(comp.position, radius, borderColor, 24,
                          borderThickness);

      drawList->AddLine(ImVec2(comp.position.x - 5, comp.position.y - 15),
                        ImVec2(comp.position.x + 5, comp.position.y - 15),
                        IM_COL32(255, 255, 255, 255), 3.0f);  // Bolder + symbol
      drawList->AddLine(ImVec2(comp.position.x, comp.position.y - 20),
                        ImVec2(comp.position.x, comp.position.y - 10),
                        IM_COL32(255, 255, 255, 255), 3.0f);  // Bolder + symbol
      drawList->AddLine(ImVec2(comp.position.x - 5, comp.position.y + 15),
                        ImVec2(comp.position.x + 5, comp.position.y + 15),
                        IM_COL32(255, 255, 255, 255), 3.0f);  // Bolder - symbol

    } else if (comp.type == "ground") {
      drawList->AddTriangleFilled(ImVec2(comp.position.x, min.y),
                                  ImVec2(min.x, max.y), ImVec2(max.x, max.y),
                                  componentColor);
      drawList->AddTriangle(ImVec2(comp.position.x, min.y),
                            ImVec2(min.x, max.y), ImVec2(max.x, max.y),
                            borderColor, borderThickness);

      drawList->AddLine(ImVec2(min.x - 5, max.y), ImVec2(max.x + 5, max.y),
                        IM_COL32(0, 0, 0, 255), 3.0f);
      drawList->AddLine(ImVec2(min.x - 2, max.y + 3),
                        ImVec2(max.x + 2, max.y + 3), IM_COL32(0, 0, 0, 255),
                        2.0f);
      drawList->AddLine(ImVec2(min.x + 1, max.y + 6),
                        ImVec2(max.x - 1, max.y + 6), IM_COL32(0, 0, 0, 255),
                        1.0f);
    }
  }

  /**
   * Draws common component elements: terminals, labels, and values.
   * Terminals are positioned based on component rotation.
   * Labels and values always remain horizontal regardless of component
   * rotation.
   */
  void drawComponentExtras(const VisualComponent& comp, ImDrawList* drawList) {
    // Calculate rotated terminal positions
    ImVec2 terminal1, terminal2;
    getRotatedTerminalPositions(comp, terminal1, terminal2);

    // Draw component connection points (terminals)
    float terminalSize = 2.0f;

    // Ground components have only one terminal
    if (comp.type == "ground") {
      drawList->AddCircleFilled(terminal1, terminalSize,
                                IM_COL32(0, 51, 153, 255));
      drawList->AddCircle(terminal1, terminalSize, IM_COL32(0, 0, 0, 255), 12,
                          1.0f);
    } else {
      // Other components have two terminals
      drawList->AddCircleFilled(terminal1, terminalSize,
                                IM_COL32(0, 51, 153, 255));
      drawList->AddCircleFilled(terminal2, terminalSize,
                                IM_COL32(0, 51, 153, 255));
      drawList->AddCircle(terminal1, terminalSize, IM_COL32(0, 0, 0, 255), 12,
                          1.0f);
      drawList->AddCircle(terminal2, terminalSize, IM_COL32(0, 0, 0, 255), 12,
                          1.0f);
    }

    // Calculate label position based on component type
    float maxDimension = std::max(comp.size.x, comp.size.y);
    ImVec2 namePos, valuePos;

    // Position labels based on component type
    if (comp.type == "voltage_source" || comp.type == "current_source" ||
        comp.type == "ground") {
      // Sources and ground: labels on the left side
      namePos =
          ImVec2(comp.position.x - maxDimension / 2 - 50,
                 comp.position.y - 8);  // Name on left, slightly above center
      valuePos = ImVec2(comp.position.x - maxDimension / 2 - 50,
                        comp.position.y + 8);  // Value below name
    } else {
      // Other components (resistor, capacitor, inductor): labels on top
      namePos = ImVec2(
          comp.position.x - 10,
          comp.position.y - maxDimension / 2 - 25);  // Name above component
      valuePos =
          ImVec2(comp.position.x - 15,
                 comp.position.y - maxDimension / 2 - 10);  // Value below name
    }

    // Draw component name (always horizontal)
    drawList->AddText(namePos, IM_COL32(0, 0, 0, 255), comp.name.c_str());

    // Draw component value (always horizontal, positioned below name)
    if (comp.value != 0.0f) {
      char valueText[32];
      if (comp.type == "resistor") {
        snprintf(valueText, sizeof(valueText), "%.0fΩ", comp.value);
      } else if (comp.type == "capacitor") {
        snprintf(valueText, sizeof(valueText), "%.2eF", comp.value);
      } else if (comp.type == "inductor") {
        snprintf(valueText, sizeof(valueText), "%.3fH", comp.value);
      } else if (comp.type == "voltage_source") {
        snprintf(valueText, sizeof(valueText), "%.1fV", comp.value);
      } else if (comp.type == "current_source") {
        snprintf(valueText, sizeof(valueText), "%.3fA", comp.value);
      } else {
        snprintf(valueText, sizeof(valueText), "%.2f", comp.value);
      }

      drawList->AddText(valuePos, IM_COL32(100, 100, 100, 255), valueText);
    }
  }

  /**
   * Calculates the rotated terminal positions for a component based on its
   * rotation angle. Uses original component dimensions to calculate proper
   * terminal positions.
   */
  void getRotatedTerminalPositions(const VisualComponent& comp,
                                   ImVec2& terminal1, ImVec2& terminal2) {
    float terminalDistance =
        0.0f;  // Distance from component edge (0 = touching)

    // Use original component dimensions (don't swap for rotated components)
    float halfWidth = comp.size.x / 2;
    float halfHeight = comp.size.y / 2;

    // Special case for ground components - only one terminal on top
    if (comp.type == "ground") {
      terminal1 = ImVec2(comp.position.x,
                         comp.position.y - halfHeight - terminalDistance);
      terminal2 = terminal1;  // Same position for both (only one terminal)
      return;
    }

    // Calculate terminal positions based on rotation
    // For rotated components, we calculate where the original left/right
    // terminals end up
    switch ((int)comp.rotation % 360) {
      case 0:  // Horizontal (original orientation)
        terminal1 = ImVec2(comp.position.x - halfWidth - terminalDistance,
                           comp.position.y);
        terminal2 = ImVec2(comp.position.x + halfWidth + terminalDistance,
                           comp.position.y);
        break;

      case 90:  // Rotated 90 degrees clockwise - left becomes top, right
                // becomes bottom
        terminal1 = ImVec2(comp.position.x,
                           comp.position.y - halfWidth - terminalDistance);
        terminal2 = ImVec2(comp.position.x,
                           comp.position.y + halfWidth + terminalDistance);
        break;

      case 180:  // Horizontal flipped - left becomes right, right becomes left
        terminal1 = ImVec2(comp.position.x + halfWidth + terminalDistance,
                           comp.position.y);
        terminal2 = ImVec2(comp.position.x - halfWidth - terminalDistance,
                           comp.position.y);
        break;

      case 270:  // Rotated 270 degrees clockwise - left becomes bottom, right
                 // becomes top
        terminal1 = ImVec2(comp.position.x,
                           comp.position.y + halfWidth + terminalDistance);
        terminal2 = ImVec2(comp.position.x,
                           comp.position.y - halfWidth - terminalDistance);
        break;

      default:  // Fallback to 0 degrees
        terminal1 = ImVec2(comp.position.x - halfWidth - terminalDistance,
                           comp.position.y);
        terminal2 = ImVec2(comp.position.x + halfWidth + terminalDistance,
                           comp.position.y);
        break;
    }
  }

  /**
   * Draw all visual wires on the canvas
   */
  void drawVisualWires(ImDrawList* drawList) {
    for (const auto& wire : visualWires) {
      ImVec2 startPos = wire.startPos;
      ImVec2 endPos = wire.endPos;

      // Update wire positions if connected to components (for dynamic
      // positioning)
      if (wire.startComponentIndex >= 0 &&
          wire.startComponentIndex < visualComponents.size()) {
        auto [nodeA, nodeB] = getComponentNodePositions(
            visualComponents[wire.startComponentIndex]);
        startPos = (wire.startNodeIndex == 0) ? nodeA : nodeB;
      }

      if (wire.endComponentIndex >= 0 &&
          wire.endComponentIndex < visualComponents.size()) {
        auto [nodeA, nodeB] =
            getComponentNodePositions(visualComponents[wire.endComponentIndex]);
        endPos = (wire.endNodeIndex == 0) ? nodeA : nodeB;
      }

      // Draw the wire line
      drawList->AddLine(startPos, endPos, wire.color, wire.thickness);
    }
  }

  /**
   * Get the positions of both connection nodes for a component
   */
  std::pair<ImVec2, ImVec2> getComponentNodePositions(
      const VisualComponent& comp) {
    ImVec2 nodeA, nodeB;

    // Component-specific node positioning based on type and rotation
    if (comp.type == "ground") {
      // Ground has only one connection point (nodeA) on top
      nodeA = ImVec2(comp.position.x, comp.position.y - comp.size.y / 2);
      nodeB = nodeA;  // Ground uses same position for both nodes
    } else {
      // Most components have nodes on left and right sides
      float halfWidth = comp.size.x / 2;

      // Calculate node positions based on rotation (simplified for now)
      switch ((int)comp.rotation) {
        case 90:
          nodeA = ImVec2(comp.position.x, comp.position.y - halfWidth);
          nodeB = ImVec2(comp.position.x, comp.position.y + halfWidth);
          break;
        case 180:
          nodeA = ImVec2(comp.position.x + halfWidth, comp.position.y);
          nodeB = ImVec2(comp.position.x - halfWidth, comp.position.y);
          break;
        case 270:
          nodeA = ImVec2(comp.position.x, comp.position.y + halfWidth);
          nodeB = ImVec2(comp.position.x, comp.position.y - halfWidth);
          break;
        default:  // 0 degrees
          nodeA = ImVec2(comp.position.x - halfWidth, comp.position.y);
          nodeB = ImVec2(comp.position.x + halfWidth, comp.position.y);
          break;
      }
    }

    return std::make_pair(nodeA, nodeB);
  }

  /**
   * Find the closest component node to the given position
   * Returns component index and node index (0=nodeA, 1=nodeB), or -1 if none
   * close enough
   */
  std::pair<int, int> findClosestComponentNode(ImVec2 position,
                                               float snapRadius = 20.0f) {
    int closestComponentIndex = -1;
    int closestNodeIndex = -1;
    float closestDistance = snapRadius;

    for (int i = 0; i < visualComponents.size(); i++) {
      auto [nodeA, nodeB] = getComponentNodePositions(visualComponents[i]);

      // Check nodeA
      float distA = sqrtf((nodeA.x - position.x) * (nodeA.x - position.x) +
                          (nodeA.y - position.y) * (nodeA.y - position.y));
      if (distA < closestDistance) {
        closestDistance = distA;
        closestComponentIndex = i;
        closestNodeIndex = 0;
      }

      // Check nodeB (only if different from nodeA)
      if (visualComponents[i].type != "ground") {
        float distB = sqrtf((nodeB.x - position.x) * (nodeB.x - position.x) +
                            (nodeB.y - position.y) * (nodeB.y - position.y));
        if (distB < closestDistance) {
          closestDistance = distB;
          closestComponentIndex = i;
          closestNodeIndex = 1;
        }
      }
    }

    return std::make_pair(closestComponentIndex, closestNodeIndex);
  }
};
