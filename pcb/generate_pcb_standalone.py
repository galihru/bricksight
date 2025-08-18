"""
Smart Garden PCB Layout Generator - Standalone Version
This script generates GDS files for the Smart Garden PCB without requiring pya module.
Instead, it creates a text-based GDS description that can be converted using KLayout.
"""

import os
import json

class SmartGardenPCBGenerator:
    def __init__(self):
        self.pcb_width = 100.0  # mm
        self.pcb_height = 80.0  # mm
        self.components = {
            'ESP32': {'x': 25.0, 'y': 60.0, 'rotation': 0},
            'DHT22_CONN': {'x': 10.0, 'y': 45.0, 'rotation': 0},
            'SOIL_CONN': {'x': 10.0, 'y': 35.0, 'rotation': 0},
            'LDR_CONN': {'x': 10.0, 'y': 25.0, 'rotation': 0},
            'PUMP_RELAY': {'x': 75.0, 'y': 60.0, 'rotation': 0},
            'LIGHT_RELAY': {'x': 75.0, 'y': 45.0, 'rotation': 0},
            'LCD_CONN': {'x': 50.0, 'y': 15.0, 'rotation': 0},
            'POWER_CONN': {'x': 15.0, 'y': 15.0, 'rotation': 0},
            'USB_CONN': {'x': 85.0, 'y': 15.0, 'rotation': 0},
        }
        
    def generate_klayout_script(self):
        """Generate a KLayout script that can create the PCB layout"""
        script = '''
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
'''
        return script
        
    def generate_json_description(self):
        """Generate JSON description of the PCB"""
        pcb_data = {
            "name": "Smart Garden PCB",
            "version": "1.0",
            "author": "AIdenation Team",
            "dimensions": {
                "width_mm": self.pcb_width,
                "height_mm": self.pcb_height,
                "thickness_mm": 1.6,
                "layers": 2
            },
            "components": self.components,
            "specifications": {
                "minimum_trace_width": 0.1,  # mm
                "minimum_via_size": 0.2,     # mm
                "minimum_drill_size": 0.3,   # mm
                "copper_thickness": 35,       # μm (1 oz)
                "soldermask_color": "green",
                "silkscreen_color": "white"
            },
            "connectors": {
                "DHT22": {"pins": 3, "type": "straight", "pitch": 2.54},
                "SOIL": {"pins": 2, "type": "straight", "pitch": 2.54},
                "LDR": {"pins": 2, "type": "straight", "pitch": 2.54},
                "LCD_I2C": {"pins": 4, "type": "straight", "pitch": 2.54},
                "POWER": {"pins": 2, "type": "screw_terminal", "pitch": 5.0},
                "USB": {"pins": 4, "type": "usb_c", "pitch": 0.5}
            },
            "mounting_holes": {
                "diameter_mm": 3.0,
                "positions": [
                    {"x": 5, "y": 5},
                    {"x": 95, "y": 5},
                    {"x": 5, "y": 75},
                    {"x": 95, "y": 75}
                ]
            }
        }
        return json.dumps(pcb_data, indent=2)
    
    def save_files(self):
        """Save all generated files"""
        print("Smart Garden PCB Generator - Standalone Version")
        print("=" * 50)
        
        # Save KLayout script
        script_content = self.generate_klayout_script()
        with open("smart_garden_klayout.py", "w") as f:
            f.write(script_content)
        print("✓ KLayout script saved: smart_garden_klayout.py")
        
        # Save JSON description
        json_content = self.generate_json_description()
        with open("smart_garden_pcb.json", "w") as f:
            f.write(json_content)
        print("✓ PCB description saved: smart_garden_pcb.json")
        
        # Save component placement list
        placement_list = "Smart Garden PCB - Component Placement List\n"
        placement_list += "=" * 50 + "\n\n"
        placement_list += "Ref\tComponent\tX(mm)\tY(mm)\tRotation\tPackage\n"
        placement_list += "-" * 60 + "\n"
        
        component_details = {
            'ESP32': 'ESP32-WROOM-32\t25.0\t60.0\t0°\tESP32-WROOM-32',
            'DHT22_CONN': 'DHT22 Connector\t10.0\t45.0\t0°\tPH-3P-2.54',
            'SOIL_CONN': 'Soil Sensor\t10.0\t35.0\t0°\tPH-2P-2.54',
            'LDR_CONN': 'LDR Connector\t10.0\t25.0\t0°\tPH-2P-2.54',
            'PUMP_RELAY': 'Pump Relay\t75.0\t60.0\t0°\tRELAY-5P',
            'LIGHT_RELAY': 'Light Relay\t75.0\t45.0\t0°\tRELAY-5P',
            'LCD_CONN': 'LCD I2C Conn\t50.0\t15.0\t0°\tPH-4P-2.54',
            'POWER_CONN': 'Power Terminal\t15.0\t15.0\t0°\tTB-2P-5.0',
            'USB_CONN': 'USB Connector\t85.0\t15.0\t0°\tUSB-C'
        }
        
        for ref, details in component_details.items():
            placement_list += f"{ref}\t{details}\n"
        
        placement_list += "\nMounting Holes:\n"
        placement_list += "H1\tMounting Hole\t5.0\t5.0\t0°\t3.0mm\n"
        placement_list += "H2\tMounting Hole\t95.0\t5.0\t0°\t3.0mm\n" 
        placement_list += "H3\tMounting Hole\t5.0\t75.0\t0°\t3.0mm\n"
        placement_list += "H4\tMounting Hole\t95.0\t75.0\t0°\t3.0mm\n"
        
        with open("component_placement.txt", "w") as f:
            f.write(placement_list)
        print("✓ Component placement list saved: component_placement.txt")
        
        # Save bill of materials
        bom = "Smart Garden PCB - Bill of Materials (BOM)\n"
        bom += "=" * 50 + "\n\n"
        bom += "Item\tQty\tReference\tValue\tPackage\tDescription\n"
        bom += "-" * 70 + "\n"
        bom += "1\t1\tU1\tESP32-WROOM-32\tESP32-WROOM-32\tWiFi Microcontroller\n"
        bom += "2\t1\tJ1\tDHT22\tPH-3P-2.54\tTemperature/Humidity Sensor\n"
        bom += "3\t1\tJ2\tSOIL\tPH-2P-2.54\tSoil Moisture Sensor\n"
        bom += "4\t1\tJ3\tLDR\tPH-2P-2.54\tLight Dependent Resistor\n"
        bom += "5\t1\tK1\tRELAY\tRELAY-5P\tPump Control Relay 5V\n"
        bom += "6\t1\tK2\tRELAY\tRELAY-5P\tLight Control Relay 5V\n"
        bom += "7\t1\tJ4\tLCD_I2C\tPH-4P-2.54\tI2C LCD Connector\n"
        bom += "8\t1\tJ5\tPOWER\tTB-2P-5.0\t12V Power Terminal\n"
        bom += "9\t1\tJ6\tUSB\tUSB-C\tProgramming Connector\n"
        bom += "10\t4\tH1-H4\tMOUNT\t3.0mm\tMounting Holes\n"
        bom += "\nTotal Components: 13 items\n"
        bom += "PCB Size: 100mm x 80mm\n"
        bom += "PCB Layers: 2 (Top + Bottom)\n"
        
        with open("bill_of_materials.txt", "w") as f:
            f.write(bom)
        print("✓ Bill of materials saved: bill_of_materials.txt")
        
        print("\nGeneration completed successfully!")
        print("\nNext steps:")
        print("1. Run the KLayout script: smart_garden_klayout.py")
        print("2. Review the PCB description: smart_garden_pcb.json")
        print("3. Check component placement: component_placement.txt")
        print("4. Order components from BOM: bill_of_materials.txt")
        
        return True

def main():
    generator = SmartGardenPCBGenerator()
    generator.save_files()

if __name__ == "__main__":
    main()
