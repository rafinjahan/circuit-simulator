#pragma once

#include "imgui.h"

class MenuBar {
 public:
  MenuBar();
  ~MenuBar();

  void render();

  // Menu actions
  bool shouldExit() const { return exitRequested; }

 private:
  bool exitRequested;

  // Menu functions
  void renderFileMenu();
  void renderEditMenu();
  void renderWindowMenu();
  void renderHelpMenu();
};