#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

// Simple test program to verify the grid functionality
class GridTest {
 private:
  sf::RenderWindow window;
  bool showGrid = true;
  bool darkLightMode = false;
  int gridSpacing = 20;
  std::vector<sf::RectangleShape> vLines;
  std::vector<sf::RectangleShape> hLines;
  sf::Color gridColor = sf::Color(100, 105, 110, 50);
  sf::Color backColor = sf::Color(23, 24, 25);

 public:
  GridTest() {
    window.create(sf::VideoMode(800, 600), "Grid Test");
    window.setFramerateLimit(60);
    generateGridLines();
  }

  void generateGridLines() {
    vLines.clear();
    hLines.clear();

    float canvasWidth = window.getSize().x;
    float canvasHeight = window.getSize().y;

    // Generate vertical lines
    for (float x = 0; x <= canvasWidth; x += gridSpacing) {
      sf::RectangleShape line(sf::Vector2f(1.0f, canvasHeight));
      line.setPosition(x, 0);
      line.setFillColor(gridColor);
      vLines.push_back(line);
    }

    // Generate horizontal lines
    for (float y = 0; y <= canvasHeight; y += gridSpacing) {
      sf::RectangleShape line(sf::Vector2f(canvasWidth, 1.0f));
      line.setPosition(0, y);
      line.setFillColor(gridColor);
      hLines.push_back(line);
    }
  }

  void drawGrid() {
    if (!showGrid) return;

    for (const auto& line : vLines) {
      window.draw(line);
    }
    for (const auto& line : hLines) {
      window.draw(line);
    }
  }

  void handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
      }
      if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::G) {
          showGrid = !showGrid;
          std::cout << "Grid " << (showGrid ? "enabled" : "disabled")
                    << std::endl;
        }
        if (event.key.code == sf::Keyboard::T) {
          darkLightMode = !darkLightMode;
          if (darkLightMode) {
            gridColor = sf::Color(212, 232, 247, 50);
            backColor = sf::Color(36, 133, 202);
          } else {
            gridColor = sf::Color(100, 105, 110, 50);
            backColor = sf::Color(23, 24, 25);
          }
          generateGridLines();
          std::cout << "Theme switched to "
                    << (darkLightMode ? "light" : "dark") << std::endl;
        }
        if (event.key.code == sf::Keyboard::Equal) {  // + key
          gridSpacing = std::min(50, gridSpacing + 5);
          generateGridLines();
          std::cout << "Grid spacing: " << gridSpacing << std::endl;
        }
        if (event.key.code == sf::Keyboard::Hyphen) {  // - key
          gridSpacing = std::max(10, gridSpacing - 5);
          generateGridLines();
          std::cout << "Grid spacing: " << gridSpacing << std::endl;
        }
      }
      if (event.type == sf::Event::Resized) {
        window.setView(
            sf::View(sf::FloatRect(0, 0, event.size.width, event.size.height)));
        generateGridLines();
      }
    }
  }

  void run() {
    std::cout << "Grid Test Controls:" << std::endl;
    std::cout << "G - Toggle grid on/off" << std::endl;
    std::cout << "T - Toggle theme (dark/light)" << std::endl;
    std::cout << "+ - Increase grid spacing" << std::endl;
    std::cout << "- - Decrease grid spacing" << std::endl;

    while (window.isOpen()) {
      handleEvents();

      window.clear(backColor);
      drawGrid();
      window.display();
    }
  }
};

int main() {
  GridTest test;
  test.run();
  return 0;
}