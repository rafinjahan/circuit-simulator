#include <SFML/Graphics.hpp>

#include "imgui-SFML.h"
#include "imgui.h"

class App {
 private:
  sf::RenderWindow window;
  sf::Clock deltaClock;  // Add clock for delta time
  bool isFullScreen;
  ImVec2 windowSize;

 public:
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

  void renderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
      if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New")) {
          // Handle New
        }
        if (ImGui::MenuItem("Open")) {
          // Handle Open
        }
        if (ImGui::MenuItem("Save")) {
          // Handle Save
        }
        if (ImGui::MenuItem("Close")) {
          window.close();
        }
        ImGui::EndMenu();
      }
      ImGui::EndMainMenuBar();
    }
  }

  void renderToolbar() {
    ImGui::SetNextWindowPos(ImVec2(0, ImGui::GetFrameHeight()));
    ImGui::SetNextWindowSize(ImVec2(windowSize.x, 50));
    ImGui::Begin("Toolbar", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoTitleBar);
    ImGui::Text("Toolbar");
    // Add toolbar buttons
    ImGui::End();
  }

  void renderComponentBar() {
    ImGui::SetNextWindowPos(ImVec2(0, ImGui::GetFrameHeight() + 50));
    ImGui::SetNextWindowSize(
        ImVec2(200, windowSize.y - ImGui::GetFrameHeight() - 50));
    ImGui::Begin("Components", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);
    ImGui::Text("Components");
    // Add component buttons
    ImGui::End();
  }

  void renderCanvas() {
    ImGui::SetNextWindowPos(ImVec2(200, ImGui::GetFrameHeight() + 50));
    ImGui::SetNextWindowSize(ImVec2(
        windowSize.x - 400, windowSize.y - ImGui::GetFrameHeight() - 50));
    ImGui::Begin("Canvas", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);
    ImGui::Text("Canvas Area");
    // Add canvas drawing area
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
    ImGui::End();
  }

  void update() {
    ImGui::SFML::Update(window, deltaClock.restart());  // Use actual delta time
    renderMenuBar();
    renderToolbar();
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
