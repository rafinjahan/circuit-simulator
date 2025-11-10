#pragma once

#include <Eigen/Dense>

#include "Circuit.hpp"
#include "MNASolver.hpp"
#include "imgui.h"

class Toolbar {
 public:
  Toolbar(Circuit& circuit);
  ~Toolbar();

  void render();

  // Getters for state
  bool isWireMode() const { return wireMode; }
  const std::string& getSelectedComponent() const { return selectedComponent; }

  // Setters
  void setWireMode(bool mode) { wireMode = mode; }

 private:
  Circuit& circuit;
  Eigen::VectorXd solution_;

  // Toolbar state
  bool wireMode;
  std::string selectedComponent;

  // Measurement settings
  bool measureRMS;
  bool measureMean;
  bool measureMax;
  bool measureMin;
  bool showGraph;

  // Rendering functions
  void renderSettingsButton();
  void renderRunButton();
  void renderZoomControls();
  void renderComponentButtons();
  void renderWireButton();

  // Test circuit functionality
  void loadTestCircuit();
};