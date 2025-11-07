# Grid System Implementation

## Overview

This document describes the grid background system that has been implemented in the circuit simulator app based on the provided example code.

## Features Added

### 1. Grid Variables

- `showGrid`: Boolean to toggle grid visibility
- `darkLightMode`: Boolean for theme switching (false = dark, true = light)
- `gridSpacing`: Integer for grid spacing in pixels (default: 20)
- `virtualBorder`: Border area around the canvas (default: 80)
- `vLines`: Vector of vertical grid lines (sf::RectangleShape)
- `hLines`: Vector of horizontal grid lines (sf::RectangleShape)
- `gridColor`: Current grid line color
- `backColor`: Current background color

### 2. Core Functions

#### `initializeGrid()`

- Initializes the grid system
- Called in the constructor
- Sets up colors and generates initial grid lines

#### `updateGridColors()`

- Updates colors based on current theme
- Dark theme: Grid (100,105,110,20), Background (23,24,25)
- Light theme: Grid (212,232,247,50), Background (36,133,202)

#### `generateGridLines()`

- Creates grid line shapes based on current canvas size
- Avoids UI areas (toolbar, menu)
- Calculates proper canvas dimensions
- Generates both vertical and horizontal lines

#### `drawGrid()`

- Renders the grid lines to the window
- Respects the `showGrid` toggle
- Draws all vertical lines first, then horizontal lines

#### `toggleTheme()`

- Switches between dark and light themes
- Updates colors and regenerates grid lines

### 3. UI Integration

#### Menu Integration

- Added theme toggle to Window menu
- Menu item text changes based on current theme

#### Settings Popup

- Added "Show Grid" toggle
- Added theme switcher
- Added grid spacing slider (10-50 pixels)
- Organized into sections (Measurements, Grid Settings)

#### Event Handling

- Grid regenerates on window resize
- All settings are interactive and update in real-time

### 4. Render Integration

- Background color now uses dynamic `backColor`
- Grid is drawn before ImGui content
- Proper layering ensures grid appears behind UI elements

## Usage

### Theme Switching

- Use Window menu → "Switch to Dark/Light Theme"
- Or use Settings popup → Theme toggle

### Grid Controls

- Toggle visibility: Settings popup → "Show Grid"
- Adjust spacing: Settings popup → Grid Spacing slider
- Spacing range: 10-50 pixels

### Canvas Area

The grid is intelligently positioned to avoid UI elements:

- Left margin: 200px (component toolbar area)
- Top margin: Menu height + 50px (menu + toolbar)
- Right/bottom margins: virtualBorder (80px)

## Code Structure

The implementation follows the exact pattern from the provided example:

- Member variables for grid state
- Color management functions
- Grid generation and drawing functions
- UI integration for controls

## Testing

A separate test program (`test_grid.cpp`) has been created to verify the grid functionality:

- Keyboard controls for all grid features
- Visual confirmation of grid behavior
- Independent of the main application

## Future Enhancements

Possible improvements:

1. Grid snapping for component placement
2. Different grid styles (dots, crosses)
3. Grid opacity control
4. Custom grid colors
5. Multiple grid levels (major/minor)
6. Grid export for documentation
