
# Smart Garden PCB Layout - KLayout Script
import pya

# Create layout and top cell
layout = pya.Layout()
top_cell = layout.create_cell("SmartGarden_PCB")

# Define layers
layers = {
    'TOP_COPPER': layout.layer(1, 0),
    'BOTTOM_COPPER': layout.layer(2, 0),
    'TOP_SILKSCREEN': layout.layer(3, 0),
    'TOP_SOLDERMASK': layout.layer(4, 0),
    'DRILL': layout.layer(5, 0),
    'BOARD_OUTLINE': layout.layer(6, 0),
    'VIA': layout.layer(7, 0),
    'PAD': layout.layer(8, 0),
}

# PCB dimensions (in micrometers)
pcb_width = 100000   # 100mm
pcb_height = 80000   # 80mm

# Create board outline
outline_box = pya.Box(0, 0, pcb_width, pcb_height)
top_cell.shapes(layers['BOARD_OUTLINE']).insert(outline_box)

# Add mounting holes
hole_radius = 1500  # 3mm diameter
hole_positions = [(5000, 5000), (95000, 5000), (5000, 75000), (95000, 75000)]

for pos in hole_positions:
    hole = pya.Polygon.ellipse(pya.Box(-hole_radius, -hole_radius, hole_radius, hole_radius), 32)
    hole_trans = pya.Trans(pos[0], pos[1])
    top_cell.shapes(layers['DRILL']).insert(hole, hole_trans)

# ESP32 Module (25000, 60000)
esp32_width = 18000
esp32_height = 25500
esp32_box = pya.Box(-esp32_width//2, -esp32_height//2, esp32_width//2, esp32_height//2)
esp32_trans = pya.Trans(25000, 60000)
top_cell.shapes(layers['TOP_SILKSCREEN']).insert(esp32_box, esp32_trans)

# ESP32 Pads (simplified)
pad_width = 800
pad_height = 1600
pad_spacing = 1270

# Left side pads
for i in range(19):
    pad_y = 60000 - 11430 + i * pad_spacing
    pad_x = 25000 - esp32_width//2 - pad_width//2
    
    pad = pya.Box(-pad_width//2, -pad_height//2, pad_width//2, pad_height//2)
    pad_trans = pya.Trans(pad_x, pad_y)
    top_cell.shapes(layers['TOP_COPPER']).insert(pad, pad_trans)
    top_cell.shapes(layers['PAD']).insert(pad, pad_trans)

# Right side pads
for i in range(19):
    pad_y = 60000 - 11430 + i * pad_spacing
    pad_x = 25000 + esp32_width//2 + pad_width//2
    
    pad = pya.Box(-pad_width//2, -pad_height//2, pad_width//2, pad_height//2)
    pad_trans = pya.Trans(pad_x, pad_y)
    top_cell.shapes(layers['TOP_COPPER']).insert(pad, pad_trans)
    top_cell.shapes(layers['PAD']).insert(pad, pad_trans)

# Create connector footprints
def create_connector(x, y, pins, label):
    pin_diameter = 1000
    pin_spacing = 2540
    
    for i in range(pins):
        pin_x = x + i * pin_spacing - (pins-1) * pin_spacing // 2
        pin_y = y
        
        pad = pya.Polygon.ellipse(pya.Box(-pin_diameter//2, -pin_diameter//2, pin_diameter//2, pin_diameter//2), 16)
        pad_trans = pya.Trans(pin_x, pin_y)
        top_cell.shapes(layers['TOP_COPPER']).insert(pad, pad_trans)
        top_cell.shapes(layers['PAD']).insert(pad, pad_trans)
        
        drill = pya.Polygon.ellipse(pya.Box(-400, -400, 400, 400), 16)
        top_cell.shapes(layers['DRILL']).insert(drill, pad_trans)
    
    # Add label
    label_text = pya.Text(label, pya.Trans(x, y + 3000))
    top_cell.shapes(layers['TOP_SILKSCREEN']).insert(label_text)

# Component positions and connector creation
create_connector(10000, 45000, 3, "DHT22")      # DHT22 3-pin
create_connector(10000, 35000, 2, "SOIL")       # Soil moisture 2-pin
create_connector(10000, 25000, 2, "LDR")        # LDR 2-pin
create_connector(50000, 15000, 4, "LCD_I2C")    # LCD I2C 4-pin
create_connector(15000, 15000, 2, "POWER")      # Power 2-pin
create_connector(85000, 15000, 2, "USB")        # USB 2-pin (simplified)

# Relay modules
def create_relay(x, y, label):
    module_width = 15000
    module_height = 10000
    
    module_box = pya.Box(-module_width//2, -module_height//2, module_width//2, module_height//2)
    module_trans = pya.Trans(x, y)
    top_cell.shapes(layers['TOP_SILKSCREEN']).insert(module_box, module_trans)
    
    # 5 pins for relay module
    pin_diameter = 1000
    pin_spacing = 2540
    
    for i in range(5):
        pin_x = x - 2 * pin_spacing + i * pin_spacing
        pin_y = y - module_height//2 - pin_diameter//2
        
        pad = pya.Polygon.ellipse(pya.Box(-pin_diameter//2, -pin_diameter//2, pin_diameter//2, pin_diameter//2), 16)
        pad_trans = pya.Trans(pin_x, pin_y)
        top_cell.shapes(layers['TOP_COPPER']).insert(pad, pad_trans)
        top_cell.shapes(layers['PAD']).insert(pad, pad_trans)
        
        drill = pya.Polygon.ellipse(pya.Box(-400, -400, 400, 400), 16)
        top_cell.shapes(layers['DRILL']).insert(drill, pad_trans)
    
    # Add label
    label_text = pya.Text(label, pya.Trans(x, y + module_height//2 + 2000))
    top_cell.shapes(layers['TOP_SILKSCREEN']).insert(label_text)

create_relay(75000, 60000, "PUMP_RELAY")
create_relay(75000, 45000, "LIGHT_RELAY")

# Add basic power traces (simplified)
power_trace_width = 800
# Horizontal power trace
h_trace = pya.Box(15000, 15000 - power_trace_width//2, 25000 - 9000, 15000 + power_trace_width//2)
top_cell.shapes(layers['TOP_COPPER']).insert(h_trace)

# Vertical power trace
v_trace = pya.Box(25000 - 9000 - power_trace_width//2, 15000, 25000 - 9000 + power_trace_width//2, 60000 - 12000)
top_cell.shapes(layers['TOP_COPPER']).insert(v_trace)

# Add via at corner
via = pya.Polygon.ellipse(pya.Box(-200, -200, 200, 200), 16)
via_trans = pya.Trans(25000 - 9000, 15000)
top_cell.shapes(layers['VIA']).insert(via, via_trans)

# Add labels and information
title = pya.Text("Smart Garden PCB v1.0", pya.Trans(pcb_width//2, pcb_height - 5000))
title.size = 2000
top_cell.shapes(layers['TOP_SILKSCREEN']).insert(title)

copyright_text = pya.Text("(C) 2025 AIdenation Project", pya.Trans(5000, 2000))
copyright_text.size = 800
top_cell.shapes(layers['TOP_SILKSCREEN']).insert(copyright_text)

# PCB specifications
specs = [
    "PCB: 100x80mm, 2-layer",
    "MCU: ESP32-WROOM-32", 
    "Power: 5V-12V DC",
    "Design: Smart Garden v1.0"
]

for i, spec in enumerate(specs):
    spec_text = pya.Text(spec, pya.Trans(5000, pcb_height - 10000 - i * 2000))
    spec_text.size = 600
    top_cell.shapes(layers['TOP_SILKSCREEN']).insert(spec_text)

# Save the layout
layout.write("smart_garden_pcb.gds")
print("Smart Garden PCB layout generated successfully!")
print("Output file: smart_garden_pcb.gds")
