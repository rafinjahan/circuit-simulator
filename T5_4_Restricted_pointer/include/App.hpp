#pragma once
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>

#include "Simulator.hpp"

class App {
 public:
  App();
  ~App();

  void run();

 private:
  sf::RenderWindow window;
  sf::Clock deltaClock;
  Simulator simulator;

  void processEvents();
  void update();
  void render();

  void drawLeftPanel();
  void drawCanvas();
  void drawStatusBar();
};
