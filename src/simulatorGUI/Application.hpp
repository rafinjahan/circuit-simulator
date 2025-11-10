#pragma once

#include <SFML/Graphics.hpp>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "Circuit.hpp"
#include "MNASolver.hpp"
#include "imgui-SFML.h"
#include "imgui.h"

// Forward declarations for GUI components
class MenuBar;
class Toolbar;
class Canvas;
class WireManager;
class ComponentRenderer;

// Circuit Simulator Main Application
class Application {
 public:
  Application();
  ~Application();

  void run();

 private:
  // Core systems
  sf::RenderWindow window;
  sf::Clock deltaClock;
  ImVec2 windowSize;
  bool isFullScreen;

  // GUI components
  std::unique_ptr<MenuBar> menuBar;
  std::unique_ptr<Toolbar> toolbar;
  std::unique_ptr<Canvas> canvas;
  std::unique_ptr<WireManager> wireManager;
  std::unique_ptr<ComponentRenderer> componentRenderer;

  // Application state
  bool measureRMS;
  bool measureMean;
  bool measureMax;
  bool measureMin;
  bool showGraph;

  // Circuit simulation
  Circuit circuit;
  Eigen::VectorXd solution_;

  // Main loop functions
  void handleEvents();
  void update();
  void render();

  // Initialization
  void initializeGUI();
  void setupTheme();
};