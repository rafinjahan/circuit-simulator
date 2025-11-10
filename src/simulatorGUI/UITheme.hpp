#pragma once

#include "imgui.h"

class UITheme {
 public:
  static void setProfessionalTheme();
  static void setButtonColors();

 private:
  // Color constants
  static const ImVec4 BUTTON_COLOR;
  static const ImVec4 BUTTON_HOVER_COLOR;
  static const ImVec4 BUTTON_ACTIVE_COLOR;
};