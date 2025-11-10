#include "UITheme.hpp"

const ImVec4 UITheme::BUTTON_COLOR = ImVec4(0.4f, 0.7f, 1.0f, 1.0f);
const ImVec4 UITheme::BUTTON_HOVER_COLOR = ImVec4(0.5f, 0.8f, 1.0f, 1.0f);
const ImVec4 UITheme::BUTTON_ACTIVE_COLOR = ImVec4(0.3f, 0.6f, 0.9f, 1.0f);

void UITheme::setProfessionalTheme() {
  ImGuiStyle& style = ImGui::GetStyle();

  // Colors
  ImVec4* colors = style.Colors;
  colors[ImGuiCol_Text] = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
  colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
  colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.09f, 0.09f, 0.94f);
  colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
  colors[ImGuiCol_PopupBg] = ImVec4(0.11f, 0.11f, 0.14f, 0.92f);
  colors[ImGuiCol_Border] = ImVec4(0.50f, 0.50f, 0.50f, 0.50f);
  colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

  // Buttons
  colors[ImGuiCol_Button] = BUTTON_COLOR;
  colors[ImGuiCol_ButtonHovered] = BUTTON_HOVER_COLOR;
  colors[ImGuiCol_ButtonActive] = BUTTON_ACTIVE_COLOR;

  // Style settings
  style.WindowRounding = 5.0f;
  style.FrameRounding = 3.0f;
  style.ScrollbarRounding = 5.0f;
  style.GrabRounding = 3.0f;
}

void UITheme::setButtonColors() {
  ImGui::PushStyleColor(ImGuiCol_Button, BUTTON_COLOR);
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered, BUTTON_HOVER_COLOR);
  ImGui::PushStyleColor(ImGuiCol_ButtonActive, BUTTON_ACTIVE_COLOR);
}