#pragma once

#include <SFML/Graphics.hpp>
#include <string>

#include "imgui.h"

// Forward declaration
struct VisualComponent;

class ComponentRenderer {
 public:
  ComponentRenderer();
  ~ComponentRenderer();

  // Component drawing
  void drawComponent(const VisualComponent& comp, ImDrawList* drawList,
                     ImVec2 canvasPos, bool isSelected = false);
  void drawComponentLabel(const VisualComponent& comp, ImDrawList* drawList,
                          ImVec2 canvasPos);

  // Component shapes (fallback when textures not available)
  void drawResistorShape(ImVec2 center, float rotation, ImDrawList* drawList,
                         ImU32 color);
  void drawCapacitorShape(ImVec2 center, float rotation, ImDrawList* drawList,
                          ImU32 color);
  void drawInductorShape(ImVec2 center, float rotation, ImDrawList* drawList,
                         ImU32 color);
  void drawVoltageSourceShape(ImVec2 center, float rotation,
                              ImDrawList* drawList, ImU32 color);
  void drawCurrentSourceShape(ImVec2 center, float rotation,
                              ImDrawList* drawList, ImU32 color);
  void drawGroundShape(ImVec2 center, float rotation, ImDrawList* drawList,
                       ImU32 color);

  // Utility functions
  ImVec2 getDefaultLabelOffset(const std::string& componentType,
                               float rotation = 0.0f);
  std::pair<ImVec2, ImVec2> getComponentNodePositions(
      const VisualComponent& comp);
  void getRotatedTerminalPositions(const VisualComponent& comp,
                                   ImVec2& terminal1, ImVec2& terminal2);

 private:
  // Fonts
  ImFont* arialFont;

  // Helper functions
  ImVec2 rotatePoint(ImVec2 point, ImVec2 center, float angle);
  std::string formatValue(float value, const std::string& unit);
};