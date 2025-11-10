#pragma once

#include <vector>

#include "imgui.h"

struct VisualWire {
  std::vector<ImVec2> points;
  int startComponentIndex;
  int endComponentIndex;
  int startNodeIndex;
  int endNodeIndex;
};

class WireManager {
 public:
  WireManager();
  ~WireManager();

  void render(ImDrawList* drawList, ImVec2 canvasPos);
  void handleInput(ImVec2 mousePos, bool isMouseDown, bool isWireMode);

  // Wire management
  void startWire(ImVec2 position, int componentIndex = -1, int nodeIndex = -1);
  void updateWire(ImVec2 position);
  void finishWire(int componentIndex = -1, int nodeIndex = -1);
  void deleteSelectedWires();

  // Selection
  void clearSelection();
  bool selectWireAt(ImVec2 position);

  // Getters
  const std::vector<VisualWire>& getWires() const { return visualWires; }
  bool isDrawing() const { return isDrawingWire; }

 private:
  std::vector<VisualWire> visualWires;
  std::vector<int> selectedWires;

  // Wire drawing state
  bool isDrawingWire;
  VisualWire currentWire;
  ImVec2 wireCurrentEnd;

  // Node connection system
  struct NodeConnection {
    int componentIndex;
    int nodeIndex;
    int nodeNumber;
    NodeConnection(int number) : nodeNumber(number) {}
  };
  std::vector<NodeConnection> nodeConnections;
  int nextNodeNumber;

  // Drawing functions
  void drawVisualWires(ImDrawList* drawList, ImVec2 canvasPos);
  void drawCurrentWire(ImDrawList* drawList);

  // Node management
  int getNodeNumber(int componentIndex, int nodeIndex);
  int getWireNodeNumber(int wireIndex);
  void updateCircuitConnections();
};