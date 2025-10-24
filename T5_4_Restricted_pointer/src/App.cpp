#include "App.hpp"

#include <imgui-SFML.h>
#include <imgui.h>

#include <SFML/Graphics.hpp>
#include <cstdio>
#include <optional>

#include "Simulator.hpp"

// --- Constructor / Destructor ------------------------------------------------

App::App() : window(sf::VideoMode({1100u, 720u}), "Simple Circuit Sim") {
  window.setFramerateLimit(60);

  bool ok = ImGui::SFML::Init(window);
  (void)ok;  // you can check this if you want

  // any initial simulator setup if needed
}

App::~App() { ImGui::SFML::Shutdown(); }

// --- Public main loop -------------------------------------------------------

void App::run() {
  while (window.isOpen()) {
    processEvents();
    update();
    render();
  }
}

// --- Internal helpers -------------------------------------------------------

void App::processEvents() {
  while (true) {
    std::optional<sf::Event> optEvent = window.pollEvent();
    if (!optEvent.has_value()) break;

    const sf::Event& event = *optEvent;

    // feed to ImGui
    ImGui::SFML::ProcessEvent(window, event);

    // handle close
    if (event.is<sf::Event::Closed>()) {
      window.close();
    }
  }
}

void App::update() {
  // advance ImGui frame
  sf::Time dt = deltaClock.restart();
  ImGui::SFML::Update(window, dt);

  // run circuit solve / simulation step if you have one
  simulator.solve();

  // GUI windows
  drawLeftPanel();
  drawCanvas();
  drawStatusBar();
}

void App::render() {
  window.clear(sf::Color(30, 30, 30));
  ImGui::SFML::Render(window);
  window.display();
}

// --- UI panels --------------------------------------------------------------

void App::drawLeftPanel() {
  // a sidebar with component palette + basic circuit settings
  ImGui::Begin("Components / Settings");

  // Simple palette list
  static int selectedType = 0;
  const char* paletteItems[] = {"Voltage Source", "Resistor", "Wire / Node"};

  ImGui::TextUnformatted("Palette:");
  for (int i = 0; i < 3; ++i) {
    // Selectable returns true when clicked
    if (ImGui::Selectable(paletteItems[i], selectedType == i)) {
      selectedType = i;
    }
  }

  ImGui::Separator();

  // Example controls for supply voltage
  {
    ImGui::TextUnformatted("Supply");
    int node = simulator.getSupplyNode();
    float v = simulator.getSupplyVoltage();

    if (ImGui::InputInt("Supply Node", &node)) {
      simulator.setSupplyNode(node);
    }
    if (ImGui::InputFloat("Supply Voltage (V)", &v, 0.1f, 1.0f, "%.3f")) {
      simulator.setSupplyVoltage(v);
    }
  }

  ImGui::Separator();

  // Add resistor UI (demo)
  static int nA = 1;
  static int nB = 0;
  static float rOhm = 1000.0f;
  ImGui::TextUnformatted("Add Resistor");
  ImGui::InputInt("Node A", &nA);
  ImGui::InputInt("Node B", &nB);
  ImGui::InputFloat("R (Ohm)", &rOhm);
  if (ImGui::Button("Add")) {
    simulator.addResistor(nA, nB, rOhm);
  }

  // Node voltages
  ImGui::Separator();
  ImGui::TextUnformatted("Node Voltages:");
  const auto& volts = simulator.getNodeVoltages();
  for (size_t i = 0; i < volts.size(); ++i) {
    ImGui::Text("Node %zu: %.3f V%s%s", i, volts[i], (i == 0 ? " (GND)" : ""),
                (i == (size_t)simulator.getSupplyNode() ? " (Vsrc)" : ""));
  }

  ImGui::End();
}

void App::drawCanvas() {
  // This is a dumb canvas to preview the circuit visually.
  // We just draw nodes and resistors like we did before.

  ImGui::Begin("Schematic View");

  ImDrawList* dl = ImGui::GetWindowDrawList();
  ImVec2 origin = ImGui::GetCursorScreenPos();
  ImVec2 canvasSize = ImGui::GetContentRegionAvail();

  if (canvasSize.x < 200) canvasSize.x = 200;
  if (canvasSize.y < 200) canvasSize.y = 200;

  ImGui::InvisibleButton(
      "canvas", canvasSize,
      ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
  bool canvasHovered = ImGui::IsItemHovered();
  ImVec2 mousePos = ImGui::GetIO().MousePos;

  // basic dragging for nodes:
  static int dragging = -1;
  if (canvasHovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
    const float grabR = 10.f;
    // iterate from last to first so topmost wins
    for (int i = simulator.getNodeCount() - 1; i >= 0; --i) {
      ImVec2 p{origin.x + simulator.getNodePos(i).x,
               origin.y + simulator.getNodePos(i).y};
      float dx = mousePos.x - p.x;
      float dy = mousePos.y - p.y;
      if (dx * dx + dy * dy <= grabR * grabR) {
        dragging = i;
        break;
      }
    }
  }
  if (dragging >= 0 && ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
    ImVec2 d = ImGui::GetIO().MouseDelta;
    simulator.moveNode(dragging, d.x, d.y);
  } else if (dragging >= 0 && ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
    dragging = -1;
  }

  // Draw resistors (lines + Ω label)
  for (const auto& r : simulator.getResistors()) {
    auto paLocal = simulator.getNodePos(r.a);
    auto pbLocal = simulator.getNodePos(r.b);

    ImVec2 pa{origin.x + paLocal.x, origin.y + paLocal.y};
    ImVec2 pb{origin.x + pbLocal.x, origin.y + pbLocal.y};

    dl->AddLine(pa, pb, IM_COL32(200, 200, 100, 255), 2.0f);

    ImVec2 mid{0.5f * (pa.x + pb.x), 0.5f * (pa.y + pb.y)};

    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.0fΩ", r.r_ohm);
    dl->AddText(mid, IM_COL32(255, 255, 150, 255), buf);
  }

  // Draw nodes (colored dots)
  for (int i = 0; i < simulator.getNodeCount(); ++i) {
    auto np = simulator.getNodePos(i);

    ImVec2 p{origin.x + np.x, origin.y + np.y};

    bool isGnd = (i == 0);
    bool isVcc = (i == simulator.getSupplyNode());

    ImU32 fillCol = isGnd ? IM_COL32(100, 180, 255, 255)
                          : (isVcc ? IM_COL32(255, 100, 100, 255)
                                   : IM_COL32(180, 180, 180, 255));

    dl->AddCircleFilled(p, 6.f, fillCol, 16);
    dl->AddCircle(p, 6.f, IM_COL32(20, 20, 20, 255), 16, 1.5f);

    char lbl[16];
    std::snprintf(lbl, sizeof(lbl), "N%d", i);

    ImVec2 textPos{p.x + 8.f, p.y - 8.f};
    dl->AddText(textPos, IM_COL32(255, 255, 255, 255), lbl);
  }

  // helper text
  ImVec2 o{origin.x, origin.y};
  dl->AddText(ImVec2(o.x + 8.f, o.y + 8.f), IM_COL32(200, 200, 200, 255),
              "(Sketch canvas) — drag nodes with LMB");

  ImGui::End();
}

void App::drawStatusBar() {
  ImGui::Begin("Status");
  ImGui::Text("FPS ~ %.1f", ImGui::GetIO().Framerate);
  ImGui::Text("Node count: %d", simulator.getNodeCount());
  ImGui::Text("Resistors: %zu", simulator.getResistors().size());
  ImGui::End();
}
