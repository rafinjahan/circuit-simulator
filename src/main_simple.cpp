#include <SFML/Graphics.hpp>
#include <cmath>
#include <sstream>

int main() {
  // Create the main window
  sf::RenderWindow window(sf::VideoMode(1280, 720),
                          "Circuit Simulator - Canvas Demo");
  window.setFramerateLimit(60);

  // Main canvas background color
  sf::Color backgroundColor(45, 45, 48);
  sf::Color gridColor(80, 80, 80, 100);
  sf::Color canvasColor(60, 60, 60);

  // Font for text
  sf::Font font;
  // Note: You'll need to add a font file or use system fonts
  // For now, we'll skip text rendering if font loading fails

  const float GRID_STEP = 32.0f;
  sf::Vector2f canvasOffset(0.0f, 0.0f);

  // Main loop
  while (window.isOpen()) {
    // Event handling
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
      }

      if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
          window.close();
        }
      }
    }

    // Get mouse position
    sf::Vector2i mousePixelPos = sf::Mouse::getPosition(window);
    sf::Vector2f mousePos = window.mapPixelToCoords(mousePixelPos);

    // Clear window
    window.clear(backgroundColor);

    // Draw canvas background
    sf::RectangleShape canvas(sf::Vector2f(1280, 720));
    canvas.setPosition(0, 0);
    canvas.setFillColor(canvasColor);
    window.draw(canvas);

    // Draw grid
    for (float x = std::fmod(canvasOffset.x, GRID_STEP); x < 1280;
         x += GRID_STEP) {
      sf::Vertex line[] = {sf::Vertex(sf::Vector2f(x, 0), gridColor),
                           sf::Vertex(sf::Vector2f(x, 720), gridColor)};
      window.draw(line, 2, sf::Lines);
    }

    for (float y = std::fmod(canvasOffset.y, GRID_STEP); y < 720;
         y += GRID_STEP) {
      sf::Vertex line[] = {sf::Vertex(sf::Vector2f(0, y), gridColor),
                           sf::Vertex(sf::Vector2f(1280, y), gridColor)};
      window.draw(line, 2, sf::Lines);
    }

    // Draw center crosshair
    float centerX = 1280 / 2.0f;
    float centerY = 720 / 2.0f;

    sf::Vertex crosshairH[] = {sf::Vertex(sf::Vector2f(centerX - 10, centerY),
                                          sf::Color(200, 200, 200)),
                               sf::Vertex(sf::Vector2f(centerX + 10, centerY),
                                          sf::Color(200, 200, 200))};
    window.draw(crosshairH, 2, sf::Lines);

    sf::Vertex crosshairV[] = {sf::Vertex(sf::Vector2f(centerX, centerY - 10),
                                          sf::Color(200, 200, 200)),
                               sf::Vertex(sf::Vector2f(centerX, centerY + 10),
                                          sf::Color(200, 200, 200))};
    window.draw(crosshairV, 2, sf::Lines);

    // Draw a simple title rectangle at the top
    sf::RectangleShape titleBar(sf::Vector2f(1280, 40));
    titleBar.setPosition(0, 0);
    titleBar.setFillColor(sf::Color(30, 30, 32));
    window.draw(titleBar);

    // Draw instruction text (simple, using vertex rendering as fallback)
    // We'll add proper text when font is available

    window.display();
  }

  return 0;
}
