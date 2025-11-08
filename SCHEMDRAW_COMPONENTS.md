# High-Quality Component Images (Schemdraw)

This document describes the new high-quality component image generation using the Schemdraw library.

## Overview

The `create_component_images_schemdraw.py` script generates professional, high-quality circuit component images that are significantly better than the original PIL-based images.

## Key Improvements

### 1. **Higher Resolution**

- **Old (PIL)**: 72-200 DPI, basic resolution
- **New (Schemdraw)**: 300 DPI, crisp high-resolution output

### 2. **Vector-Based Rendering**

- **Old**: Pixel-based drawing with potential aliasing
- **New**: Vector-based symbols with smooth, anti-aliased lines

### 3. **Professional Symbols**

- **Old**: Custom-drawn basic shapes
- **New**: Industry-standard electrical engineering symbols

### 4. **Better Scaling**

- Images maintain quality when resized in the circuit simulator
- Transparent backgrounds for seamless integration
- Consistent styling across all components

## Generated Components

The script creates the following component images:

### Basic Passive Components

- `resistor.png` - Standard resistor symbol with leads
- `capacitor.png` - Parallel plate capacitor symbol
- `inductor.png` - Inductor coil symbol

### Sources

- `voltage_source.png` - Voltage source with 'V' label
- `current_source.png` - Current source with 'I' label

### Connections

- `ground.png` - Ground connection symbol
- `wire.png` - Wire/connection line

### Semiconductors

- `diode.png` - Standard diode symbol
- `led.png` - LED symbol with light rays
- `transistor_npn.png` - NPN transistor symbol
- `transistor_pnp.png` - PNP transistor symbol

### Other Components

- `op_amp.png` - Operational amplifier symbol
- `switch.png` - Switch symbol

## Technical Specifications

- **Format**: PNG with transparency (RGBA)
- **DPI**: 300 (high resolution)
- **Background**: Transparent
- **Colors**: Professional electrical schematic colors
- **Size**: Optimized for circuit simulator interface

## Usage

### Generate All Images

```bash
python3 create_component_images_schemdraw.py
```

### View Images

```bash
python3 view_component_images.py
```

## Dependencies

```bash
pip install schemdraw matplotlib
```

## File Structure

```
resources/components/
├── resistor.png          (488×114 px, 2.1 KB)
├── capacitor.png         (488×114 px, 1.2 KB)
├── inductor.png          (482×57 px, 2.2 KB)
├── voltage_source.png    (237×487 px, 7.2 KB)
├── current_source.png    (High quality)
├── ground.png            (114×210 px, 1.1 KB)
├── wire.png              (488×39 px, 544 bytes)
├── diode.png             (Professional quality)
├── led.png               (With light indicators)
├── transistor_npn.png    (3-terminal symbol)
├── transistor_pnp.png    (3-terminal symbol)
├── op_amp.png            (Triangle amplifier)
└── switch.png            (Mechanical switch)
```

## Integration with Circuit Simulator

The generated images can be directly used in the C++ circuit simulator by replacing the image paths in `App.cpp`. The higher quality and professional appearance will significantly improve the user interface.

## Benefits for Circuit Simulator

1. **Professional Appearance**: Industry-standard symbols
2. **Better Readability**: High-resolution, clear symbols
3. **Consistent Style**: Uniform appearance across all components
4. **Scalability**: Images maintain quality at different sizes
5. **Performance**: Optimized file sizes with high quality

## Comparison Summary

| Aspect      | PIL (Old)             | Schemdraw (New)      |
| ----------- | --------------------- | -------------------- |
| Resolution  | 72-200 DPI            | 300 DPI              |
| Quality     | Basic shapes          | Professional symbols |
| Rendering   | Pixel-based           | Vector-based         |
| Smoothness  | Aliased edges         | Anti-aliased         |
| Standards   | Custom designs        | IEEE/IEC standard    |
| Scalability | Pixelated when scaled | Smooth scaling       |
| File Size   | Larger for quality    | Optimized            |

The new schemdraw-generated images provide a significant upgrade in visual quality and professionalism for the circuit simulator application.
