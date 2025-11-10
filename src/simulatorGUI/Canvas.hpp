#pragma once

#include <SFML/Graphics.hpp>
#include <map>
#include <vector>

#include "imgui.h"

// Forward declarations
class WireManager;
class ComponentRenderer;

struct VisualComponent {
  std::string name;
  std::string type;
  float value;
  ImVec2 position;
  float rotation;
  bool isSelected;
  sf::Sprite sprite;
  bool spriteLoaded;
};

class Canvas {
 public:
  Canvas();
  ~Canvas();

  void render(sf::RenderWindow& window, WireManager& wireManager,
              ComponentRenderer& renderer);
  void handleInput(ImVec2 mousePos, bool isMouseDown, bool isRightClick);

  // Component management
  void addComponent(const std::string& type, ImVec2 position);
  void deleteSelectedComponents();
  void clearSelection();

  // Getters
  const std::vector<VisualComponent>& getComponents() const {
    return visualComponents;
  }
  ImVec2 getCanvasPosition() const { return canvasPos; }

 private:
  std::vector<VisualComponent> visualComponents;
  std::vector<int> selectedComponents;

  // Canvas state
  ImVec2 canvasPos;
  ImVec2 canvasSize;
  float zoom;
  ImVec2 gridOffset;
  float gridSpacing;

  // Selection
  bool isSelecting;
  ImVec2 selectionStart;
  ImVec2 selectionEnd;

  // Grid and background
  void generateCanvasGrid();
  void drawCanvasBackground(ImDrawList* drawList);
  void drawGrid(ImDrawList* drawList);

  // Component handling
  void drawAndHandleComponents(ImDrawList* drawList,
                               ComponentRenderer& renderer);
  void handleComponentSelection(ImVec2 mousePos);
  void handleRectangleSelection();

  // Component loading
  void loadComponentImages();
  std::map<std::string, sf::Texture> componentTextures;
};