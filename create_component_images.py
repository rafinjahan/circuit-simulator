#!/usr/bin/env python3
"""
Simple script to create basic PNG component images for the circuit simulator.
Uses PIL (Python Imaging Library) to generate simple electrical component symbols.

Install PIL: pip install Pillow

Usage: python3 create_component_images.py
"""

try:
    from PIL import Image, ImageDraw
    import os
except ImportError:
    print("PIL (Pillow) not installed. Install with: pip install Pillow")
    exit(1)

def create_resistor_image(size=(200, 60)):
    """Create a resistor symbol (zigzag pattern) - Clean 6-segment design"""
    scale = 4  # draw at 4× size for smoothness
    big_size = (size[0] * scale, size[1] * scale)
    
    img = Image.new('RGBA', big_size, (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    y_center = big_size[1] // 2
    line_width = 8 * scale  # scale line width for consistency

    # Connection leads
    lead_length = 30 * scale
    start_x = lead_length
    end_x = big_size[0] - lead_length
    body_width = end_x - start_x

    # Zigzag pattern - 6 segments for smoother appearance
    segments = 6
    seg_width = body_width / segments
    amplitude = 20 * scale  # Reduced amplitude for smoother look

    # Create zigzag points
    points = [(start_x, y_center)]
    for i in range(1, segments):
        x = start_x + i * seg_width
        y = y_center - amplitude if i % 2 else y_center + amplitude
        points.append((x, y))
    points.append((end_x, y_center))

    color = (0, 51, 153, 255)

    # Draw connection leads
    draw.line([(0, y_center), (start_x, y_center)], fill=color, width=line_width)
    draw.line([(end_x, y_center), (big_size[0], y_center)], fill=color, width=line_width)

    # Draw zigzag
    for i in range(len(points) - 1):
        draw.line([points[i], points[i + 1]], fill=color, width=line_width)

    # Downsample smoothly to target size
    img = img.resize(size, Image.LANCZOS)

    return img

def create_capacitor_image(size=(200, 200)):
    """Create a capacitor symbol (two parallel lines)"""
    scale = 4  # draw at 4× size for smoothness
    big_size = (size[0] * scale, size[1] * scale)
    
    img = Image.new('RGBA', big_size, (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    y_center = big_size[1] // 2
    line_width = 12 * scale  # scale line width for consistency

    # Connection leads
    lead_length = 30 * scale
    plate_spacing = 32 * scale  # spacing between plates
    plate_height = big_size[1] - 8 * scale  # plate height (much bigger for better visibility)

    # Parallel plates positions
    center_x = big_size[0] // 2
    plate1_x = center_x - plate_spacing // 2
    plate2_x = center_x + plate_spacing // 2

    color = (0, 51, 153, 255)

    # Draw connection leads
    draw.line([(0, y_center), (plate1_x, y_center)], fill=color, width=line_width * 2)
    draw.line([(plate2_x, y_center), (big_size[0], y_center)], fill=color, width=line_width * 2)

    # Draw parallel plates
    draw.line([(plate1_x, (big_size[1] - plate_height) // 2), 
               (plate1_x, (big_size[1] + plate_height) // 2)], fill=color, width=line_width)
    draw.line([(plate2_x, (big_size[1] - plate_height) // 2), 
               (plate2_x, (big_size[1] + plate_height) // 2)], fill=color, width=line_width)

    # Downsample smoothly to target size
    img = img.resize(size, Image.LANCZOS)

    return img

def create_inductor_image(size=(200, 60)):
    """Create an inductor symbol (coil loops)"""
    scale = 4  # draw at 4× size for smoothness
    big_size = (size[0] * scale, size[1] * scale)
    
    img = Image.new('RGBA', big_size, (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    y_center = big_size[1] // 2
    line_width = 8 * scale  # scale line width for consistency

    # Connection leads
    lead_length = 30 * scale
    start_x = lead_length
    end_x = big_size[0] - lead_length
    body_width = end_x - start_x

    # Coil parameters
    coils = 4
    coil_radius = 24 * scale
    coil_spacing = body_width // coils

    color = (0, 51, 153, 255)

    # Draw connection leads
    draw.line([(0, y_center), (start_x, y_center)], fill=color, width=line_width)
    draw.line([(end_x, y_center), (big_size[0], y_center)], fill=color, width=line_width)

    # Draw coils
    for i in range(coils):
        center_x = start_x + i * coil_spacing + coil_spacing // 2
        # Draw semi-circles for coil effect (upside down)
        bbox = [center_x - coil_radius, y_center - coil_radius, 
                center_x + coil_radius, y_center + coil_radius]
        draw.arc(bbox, 180, 360, fill=color, width=line_width)

    # Downsample smoothly to target size
    img = img.resize(size, Image.LANCZOS)

    return img

def create_voltage_source_image(size=(400, 400)):
    """Create a voltage source symbol (circle with + and -)"""
    scale = 4  # draw at 4× size for smoothness
    big_size = (size[0] * scale, size[1] * scale)
    
    img = Image.new('RGBA', big_size, (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    y_center = big_size[1] // 2
    line_width = 12 * scale  # scale line width for consistency

    # Connection leads - 2x longer
    lead_length = 60 * scale
    
    # Circle parameters - much larger radius
    center_x = big_size[0] // 2
    center_y = y_center
    radius = (big_size[0] // 2) - 15 * scale  # Minimal margin for maximum circle size

    # Symbol parameters - bigger plus and minus
    plus_size = 40 * scale  # Make symbols much bigger

    color = (0, 51, 153, 255)

    # Draw connection leads - three times longer
    draw.line([(center_x - radius - lead_length*3, y_center), (center_x - radius, y_center)], fill=color, width=line_width*2)
    draw.line([(center_x + radius, y_center), (center_x + radius + lead_length*3, y_center)], fill=color, width=line_width*2)

    # Draw circle
    bbox = [center_x - radius, center_y - radius, center_x + radius, center_y + radius]
    draw.ellipse(bbox, outline=color, width=line_width*2)

    # Draw bigger + symbol (left - node1) 
    plus_size = plus_size * 2  # Double the plus size
    draw.line([(center_x - radius//2 - plus_size//2, center_y), 
               (center_x - radius//2 + plus_size//2, center_y)], fill=color, width=line_width*2)
    draw.line([(center_x - radius//2, center_y - plus_size//2), 
               (center_x - radius//2, center_y + plus_size//2)], fill=color, width=line_width*2)

    # Draw bigger - symbol (right - node2)
    draw.line([(center_x + radius//2 - plus_size//2, center_y), 
               (center_x + radius//2 + plus_size//2, center_y)], fill=color, width=line_width*2)

    # Downsample smoothly to target size
    img = img.resize(size, Image.LANCZOS)

    return img

def create_current_source_image(size=(200, 200)):
    """Create a current source symbol (circle with arrow)"""
    scale = 4  # draw at 4× size for smoothness
    big_size = (size[0] * scale, size[1] * scale)
    
    img = Image.new('RGBA', big_size, (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    y_center = big_size[1] // 2
    line_width = 8 * scale  # scale line width for consistency

    # Connection leads
    lead_length = 60 * scale
    
    # Circle parameters
    center_x = big_size[0] // 2
    center_y = y_center
    radius = (big_size[0] // 2) - 15 * scale  # Minimal margin for maximum circle size

    color = (0, 51, 153, 255)

    # Draw connection leads - from circle edge extending by lead_length
    draw.line([(center_x - radius - lead_length, y_center), (center_x - radius, y_center)], fill=color, width=line_width)
    draw.line([(center_x + radius, y_center), (center_x + radius + lead_length, y_center)], fill=color, width=line_width)

    # Draw circle
    bbox = [center_x - radius, center_y - radius, center_x + radius, center_y + radius]
    draw.ellipse(bbox, outline=color, width=line_width)

    # Draw arrow inside circle (pointing right to indicate current direction)
    arrow_length = radius // 2
    arrow_head_size = 20 * scale
    
    # Arrow shaft (horizontal line)
    start_x = center_x - arrow_length
    end_x = center_x + arrow_length
    draw.line([(start_x, center_y), (end_x, center_y)], fill=color, width=line_width)
    
    # Arrow head (triangle pointing right)
    arrow_tip = end_x
    arrow_head_points = [
        (arrow_tip, center_y),
        (arrow_tip - arrow_head_size, center_y - arrow_head_size//2),
        (arrow_tip - arrow_head_size, center_y + arrow_head_size//2)
    ]
    draw.polygon(arrow_head_points, fill=color)

    # Downsample smoothly to target size
    img = img.resize(size, Image.LANCZOS)

    return img

def create_ground_image(size=(200, 60)):
    """Create a ground symbol (triangle with lines)"""
    scale = 4  # draw at 4× size for smoothness
    big_size = (size[0] * scale, size[1] * scale)
    
    img = Image.new('RGBA', big_size, (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    y_center = big_size[1] // 2
    line_width = 6 * scale  # scale line width for consistency

    # Ground symbol parameters
    center_x = big_size[0] // 2
    connection_length = 32 * scale

    color = (0, 51, 153, 255)

    # Draw vertical connection line from center upward
    draw.line([(center_x, y_center), (center_x, y_center - connection_length*4)], fill=color, width=line_width*2)

    # Draw horizontal ground lines - wider and decreasing in length
    line_spacing = 14 * scale
    # Long line (base) - made wider
    draw.line([(center_x - 90 * scale, y_center), (center_x + 90 * scale, y_center)], 
              fill=color, width=line_width)
    # Medium line - made wider
    draw.line([(center_x - 60 * scale, y_center + line_spacing), (center_x + 60 * scale, y_center + line_spacing)], 
              fill=color, width=line_width)
    # Short line - made wider
    draw.line([(center_x - 30 * scale, y_center + 2 * line_spacing), (center_x + 30 * scale, y_center + 2 * line_spacing)], 
              fill=color, width=line_width)

    # Downsample smoothly to target size
    img = img.resize(size, Image.LANCZOS)

    return img

def create_wire_image(size=(200, 60)):
    """Create a wire symbol (simple line with connection dots)"""
    scale = 4  # draw at 4× size for smoothness
    big_size = (size[0] * scale, size[1] * scale)
    
    img = Image.new('RGBA', big_size, (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    y_center = big_size[1] // 2
    line_width = 8 * scale  # scale line width for consistency

    # Wire parameters
    margin = 20 * scale
    start_x = margin
    end_x = big_size[0] - margin
    dot_radius = 12 * scale

    color = (0, 51, 153, 255)

    # Draw main wire line
    draw.line([(start_x, y_center), (end_x, y_center)], fill=color, width=line_width)

    # Draw connection dots at both ends
    # Left dot
    draw.ellipse([(start_x - dot_radius, y_center - dot_radius), 
                  (start_x + dot_radius, y_center + dot_radius)], 
                 fill=color)
    
    # Right dot
    draw.ellipse([(end_x - dot_radius, y_center - dot_radius), 
                  (end_x + dot_radius, y_center + dot_radius)], 
                 fill=color)

    # Downsample smoothly to target size
    img = img.resize(size, Image.LANCZOS)

    return img

def main():
    # Create output directory
    output_dir = "resources/components"
    os.makedirs(output_dir, exist_ok=True)
    
    # Create component images
    components = {
        "resistor": (create_resistor_image, (200, 60)),
        "capacitor": (create_capacitor_image, (200, 200)),
        "inductor": (create_inductor_image, (200, 60)),
        "voltage_source": (create_voltage_source_image, (400, 400)),
        "current_source": (create_current_source_image, (200, 200)),
        "ground": (create_ground_image, (200, 60)),
        "wire": (create_wire_image, (200, 60))
    }
    
    for name, (func, size) in components.items():
        print(f"Creating {name}.png...")
        img = func(size)
        filepath = os.path.join(output_dir, f"{name}.png")
        img.save(filepath)
        print(f"  Saved: {filepath}")
    
    print(f"\nAll component images created in {output_dir}/")
    print("The circuit simulator should now load these images instead of drawing shapes.")

if __name__ == "__main__":
    main()