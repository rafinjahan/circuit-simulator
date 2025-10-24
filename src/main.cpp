#include <imgui-SFML.h>
#include <imgui.h>

#include <SFML/Graphics.hpp>
#include <cmath>

int main() {
  // Create the main window
  sf::RenderWindow window(sf::VideoMode(1280, 720), "Circuit Simulator");
  window.setFramerateLimit(60);

  // Initialize ImGui-SFML
  if (!ImGui::SFML::Init(window)) {
    return -1;
  }

  // Main canvas background color
  sf::Color backgroundColor(45, 45, 48);

  sf::Clock deltaClock;

  // Main loop
  while (window.isOpen()) {
    // Event handling
    sf::Event event;
    while (window.pollEvent(event)) {
      ImGui::SFML::ProcessEvent(window, event);

      if (event.type == sf::Event::Closed) {
        window.close();
      }
    }

    // Update ImGui
    ImGui::SFML::Update(window, deltaClock.restart());

    // ImGui UI
    ImGui::Begin("Circuit Simulator", nullptr, ImGuiWindowFlags_MenuBar);

    // Menu bar
    if (ImGui::BeginMenuBar()) {
      if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New Circuit")) {
          // TODO: Clear circuit
        }
        if (ImGui::MenuItem("Open...")) {
          // TODO: Load circuit
        }
        if (ImGui::MenuItem("Save...")) {
          // TODO: Save circuit
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Exit")) {
          window.close();
        }
        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Components")) {
        if (ImGui::MenuItem("Resistor")) {
          // TODO: Add resistor
        }
        if (ImGui::MenuItem("Capacitor")) {
          // TODO: Add capacitor
        }
        if (ImGui::MenuItem("Inductor")) {
          // TODO: Add inductor
        }
        if (ImGui::MenuItem("Voltage Source")) {
          // TODO: Add voltage source
        }
        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Simulate")) {
        if (ImGui::MenuItem("Run Analysis")) {
          // TODO: Run circuit analysis
        }
        ImGui::EndMenu();
      }

      ImGui::EndMenuBar();
    }

    // Main canvas area
    ImGui::Text("Canvas Area - Circuit Editor");
    ImGui::Separator();

    // Placeholder canvas
    ImVec2 canvas_pos = ImGui::GetCursorScreenPos();
    ImVec2 canvas_size = ImGui::GetContentRegionAvail();

    if (canvas_size.x < 50.0f) canvas_size.x = 50.0f;
    if (canvas_size.y < 50.0f) canvas_size.y = 50.0f;

    ImDrawList* draw_list = ImGui::GetWindowDrawList();

    // Draw canvas background
    draw_list->AddRectFilled(
        canvas_pos,
        ImVec2(canvas_pos.x + canvas_size.x, canvas_pos.y + canvas_size.y),
        IM_COL32(60, 60, 60, 255));

    // Draw grid
    const float GRID_STEP = 32.0f;
    for (float x = fmodf(0, GRID_STEP); x < canvas_size.x; x += GRID_STEP) {
      draw_list->AddLine(ImVec2(canvas_pos.x + x, canvas_pos.y),
                         ImVec2(canvas_pos.x + x, canvas_pos.y + canvas_size.y),
                         IM_COL32(80, 80, 80, 100));
    }
    for (float y = fmodf(0, GRID_STEP); y < canvas_size.y; y += GRID_STEP) {
      draw_list->AddLine(ImVec2(canvas_pos.x, canvas_pos.y + y),
                         ImVec2(canvas_pos.x + canvas_size.x, canvas_pos.y + y),
                         IM_COL32(80, 80, 80, 100));
    }

    // Draw center crosshair
    draw_list->AddLine(ImVec2(canvas_pos.x + canvas_size.x / 2 - 10,
                              canvas_pos.y + canvas_size.y / 2),
                       ImVec2(canvas_pos.x + canvas_size.x / 2 + 10,
                              canvas_pos.y + canvas_size.y / 2),
                       IM_COL32(200, 200, 200, 255), 2.0f);
    draw_list->AddLine(ImVec2(canvas_pos.x + canvas_size.x / 2,
                              canvas_pos.y + canvas_size.y / 2 - 10),
                       ImVec2(canvas_pos.x + canvas_size.x / 2,
                              canvas_pos.y + canvas_size.y / 2 + 10),
                       IM_COL32(200, 200, 200, 255), 2.0f);

    // Make canvas interactive
    ImGui::InvisibleButton("canvas", canvas_size);

    // Show mouse position when hovering
    if (ImGui::IsItemHovered()) {
      ImVec2 mouse_pos = ImGui::GetMousePos();
      ImVec2 canvas_relative_pos(mouse_pos.x - canvas_pos.x,
                                 mouse_pos.y - canvas_pos.y);

      char buf[64];
      snprintf(buf, sizeof(buf), "Mouse: (%.0f, %.0f)", canvas_relative_pos.x,
               canvas_relative_pos.y);
      draw_list->AddText(ImVec2(canvas_pos.x + 10, canvas_pos.y + 10),
                         IM_COL32(255, 255, 255, 255), buf);
    }

    ImGui::End();

    // Render
    window.clear(backgroundColor);
    ImGui::SFML::Render(window);
    window.display();
  }

  // Cleanup
  ImGui::SFML::Shutdown();

  return 0;
}