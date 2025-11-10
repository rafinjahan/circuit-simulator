#include "MenuBar.hpp"

MenuBar::MenuBar() : exitRequested(false) {}

MenuBar::~MenuBar() {}

void MenuBar::render() {
  if (ImGui::BeginMainMenuBar()) {
    renderFileMenu();
    renderEditMenu();
    renderWindowMenu();
    renderHelpMenu();
    ImGui::EndMainMenuBar();
  }
}

void MenuBar::renderFileMenu() {
  if (ImGui::BeginMenu("File")) {
    if (ImGui::MenuItem("New", "Ctrl+N")) {
      // TODO: Implement new file
    }
    if (ImGui::MenuItem("Open", "Ctrl+O")) {
      // TODO: Implement open file
    }
    if (ImGui::MenuItem("Save", "Ctrl+S")) {
      // TODO: Implement save
    }
    ImGui::Separator();
    if (ImGui::MenuItem("Exit", "Alt+F4")) {
      exitRequested = true;
    }
    ImGui::EndMenu();
  }
}

void MenuBar::renderEditMenu() {
  if (ImGui::BeginMenu("Edit")) {
    if (ImGui::MenuItem("Undo", "Ctrl+Z")) {
      // TODO: Implement undo
    }
    if (ImGui::MenuItem("Redo", "Ctrl+Y")) {
      // TODO: Implement redo
    }
    ImGui::EndMenu();
  }
}

void MenuBar::renderWindowMenu() {
  if (ImGui::BeginMenu("Window")) {
    if (ImGui::MenuItem("Fullscreen", "F11")) {
      // TODO: Implement fullscreen toggle
    }
    ImGui::EndMenu();
  }
}

void MenuBar::renderHelpMenu() {
  if (ImGui::BeginMenu("Help")) {
    if (ImGui::MenuItem("About")) {
      // TODO: Implement about dialog
    }
    ImGui::EndMenu();
  }
}