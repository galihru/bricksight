"""
Smart Garden PCB Layout Generator for KLayout
AIdenation Project - PCB Design Script

This script generates a PCB layout for the Smart Garden system using KLayout.
The PCB includes:
- ESP32 microcontroller placement
- Sensor connector layouts
- Power management section
- Relay and driver circuits
- I2C connector for LCD
- USB programming interface

Author: AIdenation Team
Version: 1.0
"""

import pya

class SmartGardenPCB:
    def __init__(self):
        # Initialize layout and layers
        self.layout = pya.Layout()
        self.top_cell = self.layout.create_cell("SmartGarden_PCB")
        
        # Define layers (standard PCB layers)
        self.layers = {
            'TOP_COPPER': self.layout.layer(1, 0),      # Top copper layer
            'BOTTOM_COPPER': self.layout.layer(2, 0),   # Bottom copper layer
            'TOP_SILKSCREEN': self.layout.layer(3, 0),  # Top silkscreen
            'TOP_SOLDERMASK': self.layout.layer(4, 0),  # Top soldermask
            'DRILL': self.layout.layer(5, 0),           # Drill holes
            'BOARD_OUTLINE': self.layout.layer(6, 0),   # Board outline
            'VIA': self.layout.layer(7, 0),             # Vias
            'PAD': self.layout.layer(8, 0),             # Pads
        }
        
        # PCB dimensions (in micrometers, KLayout units)
        self.pcb_width = 100000   # 100mm
        self.pcb_height = 80000   # 80mm
        
        # Component positions (x, y) in micrometers
        self.components = {
            'ESP32': (25000, 60000),
            'DHT22_CONN': (10000, 45000),
            'SOIL_CONN': (10000, 35000),
            'LDR_CONN': (10000, 25000),
            'PUMP_RELAY': (75000, 60000),
            'LIGHT_RELAY': (75000, 45000),
            'LCD_CONN': (50000, 15000),
            'POWER_CONN': (15000, 15000),
            'USB_CONN': (85000, 15000),
        }
        
    def create_pcb_outline(self):
        """Create the PCB board outline"""
        outline_box = pya.Box(0, 0, self.pcb_width, self.pcb_height)
        self.top_cell.shapes(self.layers['BOARD_OUTLINE']).insert(outline_box)
        
        # Add mounting holes (3mm diameter)
        hole_radius = 1500  # 3mm diameter = 1.5mm radius
        hole_positions = [
            (5000, 5000),     # Bottom left
            (95000, 5000),    # Bottom right
            (5000, 75000),    # Top left
            (95000, 75000),   # Top right
        ]
        
        for pos in hole_positions:
            hole = pya.Polygon.ellipse(pya.Box(-hole_radius, -hole_radius, 
                                             hole_radius, hole_radius), 32)
            hole_trans = pya.Trans(pos[0], pos[1])
            self.top_cell.shapes(self.layers['DRILL']).insert(hole, hole_trans)
    
    def create_esp32_footprint(self):
        """Create ESP32 WROOM-32 module footprint"""
        esp32_pos = self.components['ESP32']
        
        # ESP32 module outline (18mm x 25.5mm)
        module_width = 18000
        module_height = 25500
        module_box = pya.Box(-module_width//2, -module_height//2, 
                            module_width//2, module_height//2)
        
        trans = pya.Trans(esp32_pos[0], esp32_pos[1])
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(module_box, trans)
        
        # Create pads for ESP32 (simplified dual-row layout)
        pad_width = 800
        pad_height = 1600
        pad_spacing = 1270  # 1.27mm pitch
        
        # Left side pads (pins 1-19)
        for i in range(19):
            pad_y = -11430 + i * pad_spacing  # Start from pin 1
            pad_x = -module_width//2 - pad_width//2
            
            pad = pya.Box(-pad_width//2, -pad_height//2, 
                         pad_width//2, pad_height//2)
            pad_trans = pya.Trans(esp32_pos[0] + pad_x, esp32_pos[1] + pad_y)
            self.top_cell.shapes(self.layers['TOP_COPPER']).insert(pad, pad_trans)
            self.top_cell.shapes(self.layers['PAD']).insert(pad, pad_trans)
            
            # Add pad numbers
            text = pya.Text(str(i+1), pya.Trans(esp32_pos[0] + pad_x - 2000, 
                                               esp32_pos[1] + pad_y))
            self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(text)
        
        # Right side pads (pins 20-38)
        for i in range(19):
            pad_y = -11430 + i * pad_spacing
            pad_x = module_width//2 + pad_width//2
            
            pad = pya.Box(-pad_width//2, -pad_height//2, 
                         pad_width//2, pad_height//2)
            pad_trans = pya.Trans(esp32_pos[0] + pad_x, esp32_pos[1] + pad_y)
            self.top_cell.shapes(self.layers['TOP_COPPER']).insert(pad, pad_trans)
            self.top_cell.shapes(self.layers['PAD']).insert(pad, pad_trans)
            
            # Add pad numbers
            text = pya.Text(str(i+20), pya.Trans(esp32_pos[0] + pad_x + 2000, 
                                                esp32_pos[1] + pad_y))
            self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(text)
        
        # Add ESP32 label
        label = pya.Text("ESP32-WROOM-32", pya.Trans(esp32_pos[0], 
                                                    esp32_pos[1] + module_height//2 + 2000))
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(label)
    
    def create_connector_footprints(self):
        """Create footprints for various connectors"""
        
        # DHT22 3-pin connector
        self.create_3pin_connector(self.components['DHT22_CONN'], "DHT22")
        
        # Soil moisture 2-pin connector
        self.create_2pin_connector(self.components['SOIL_CONN'], "SOIL")
        
        # LDR 2-pin connector
        self.create_2pin_connector(self.components['LDR_CONN'], "LDR")
        
        # LCD I2C 4-pin connector
        self.create_4pin_connector(self.components['LCD_CONN'], "LCD_I2C")
        
        # Power connector (2-pin, larger)
        self.create_power_connector(self.components['POWER_CONN'], "POWER")
        
        # USB connector for programming
        self.create_usb_connector(self.components['USB_CONN'], "USB")
    
    def create_2pin_connector(self, position, label):
        """Create a 2-pin connector footprint"""
        pin_diameter = 1000  # 1mm
        pin_spacing = 2540   # 2.54mm
        
        for i in range(2):
            pin_x = position[0] + i * pin_spacing - pin_spacing//2
            pin_y = position[1]
            
            # Create pad
            pad = pya.Polygon.ellipse(pya.Box(-pin_diameter//2, -pin_diameter//2, 
                                            pin_diameter//2, pin_diameter//2), 16)
            pad_trans = pya.Trans(pin_x, pin_y)
            self.top_cell.shapes(self.layers['TOP_COPPER']).insert(pad, pad_trans)
            self.top_cell.shapes(self.layers['PAD']).insert(pad, pad_trans)
            
            # Create drill hole
            drill = pya.Polygon.ellipse(pya.Box(-400, -400, 400, 400), 16)
            self.top_cell.shapes(self.layers['DRILL']).insert(drill, pad_trans)
        
        # Add label
        label_text = pya.Text(label, pya.Trans(position[0], position[1] + 3000))
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(label_text)
    
    def create_3pin_connector(self, position, label):
        """Create a 3-pin connector footprint"""
        pin_diameter = 1000
        pin_spacing = 2540
        
        for i in range(3):
            pin_x = position[0] + i * pin_spacing - pin_spacing
            pin_y = position[1]
            
            pad = pya.Polygon.ellipse(pya.Box(-pin_diameter//2, -pin_diameter//2, 
                                            pin_diameter//2, pin_diameter//2), 16)
            pad_trans = pya.Trans(pin_x, pin_y)
            self.top_cell.shapes(self.layers['TOP_COPPER']).insert(pad, pad_trans)
            self.top_cell.shapes(self.layers['PAD']).insert(pad, pad_trans)
            
            drill = pya.Polygon.ellipse(pya.Box(-400, -400, 400, 400), 16)
            self.top_cell.shapes(self.layers['DRILL']).insert(drill, pad_trans)
        
        label_text = pya.Text(label, pya.Trans(position[0], position[1] + 3000))
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(label_text)
    
    def create_4pin_connector(self, position, label):
        """Create a 4-pin connector footprint"""
        pin_diameter = 1000
        pin_spacing = 2540
        
        for i in range(4):
            pin_x = position[0] + i * pin_spacing - 3 * pin_spacing//2
            pin_y = position[1]
            
            pad = pya.Polygon.ellipse(pya.Box(-pin_diameter//2, -pin_diameter//2, 
                                            pin_diameter//2, pin_diameter//2), 16)
            pad_trans = pya.Trans(pin_x, pin_y)
            self.top_cell.shapes(self.layers['TOP_COPPER']).insert(pad, pad_trans)
            self.top_cell.shapes(self.layers['PAD']).insert(pad, pad_trans)
            
            drill = pya.Polygon.ellipse(pya.Box(-400, -400, 400, 400), 16)
            self.top_cell.shapes(self.layers['DRILL']).insert(drill, pad_trans)
        
        label_text = pya.Text(label, pya.Trans(position[0], position[1] + 3000))
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(label_text)
    
    def create_power_connector(self, position, label):
        """Create a power connector footprint (larger pads)"""
        pin_diameter = 2000  # 2mm for higher current
        pin_spacing = 5000   # 5mm spacing
        
        for i in range(2):
            pin_x = position[0] + i * pin_spacing - pin_spacing//2
            pin_y = position[1]
            
            pad = pya.Polygon.ellipse(pya.Box(-pin_diameter//2, -pin_diameter//2, 
                                            pin_diameter//2, pin_diameter//2), 16)
            pad_trans = pya.Trans(pin_x, pin_y)
            self.top_cell.shapes(self.layers['TOP_COPPER']).insert(pad, pad_trans)
            self.top_cell.shapes(self.layers['PAD']).insert(pad, pad_trans)
            
            drill = pya.Polygon.ellipse(pya.Box(-800, -800, 800, 800), 16)
            self.top_cell.shapes(self.layers['DRILL']).insert(drill, pad_trans)
        
        label_text = pya.Text(label, pya.Trans(position[0], position[1] + 4000))
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(label_text)
    
    def create_usb_connector(self, position, label):
        """Create USB connector footprint"""
        # Simplified USB-C footprint
        connector_width = 9000
        connector_height = 3200
        
        connector_box = pya.Box(-connector_width//2, -connector_height//2, 
                               connector_width//2, connector_height//2)
        trans = pya.Trans(position[0], position[1])
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(connector_box, trans)
        
        # Add pads (simplified)
        pad_width = 300
        pad_height = 800
        for i in range(12):  # 12 pads for USB-C
            pad_x = position[0] - 1650 + i * 300
            pad_y = position[1] - connector_height//2
            
            pad = pya.Box(-pad_width//2, -pad_height//2, 
                         pad_width//2, pad_height//2)
            pad_trans = pya.Trans(pad_x, pad_y)
            self.top_cell.shapes(self.layers['TOP_COPPER']).insert(pad, pad_trans)
            self.top_cell.shapes(self.layers['PAD']).insert(pad, pad_trans)
        
        label_text = pya.Text(label, pya.Trans(position[0], position[1] + 4000))
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(label_text)
    
    def create_relay_footprints(self):
        """Create relay module footprints"""
        # Water pump relay
        self.create_relay_module(self.components['PUMP_RELAY'], "PUMP_RELAY")
        
        # Grow light relay
        self.create_relay_module(self.components['LIGHT_RELAY'], "LIGHT_RELAY")
    
    def create_relay_module(self, position, label):
        """Create a relay module footprint"""
        module_width = 15000  # 15mm
        module_height = 10000 # 10mm
        
        module_box = pya.Box(-module_width//2, -module_height//2, 
                            module_width//2, module_height//2)
        trans = pya.Trans(position[0], position[1])
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(module_box, trans)
        
        # Create pins (5-pin relay module)
        pin_diameter = 1000
        pin_spacing = 2540
        
        for i in range(5):
            pin_x = position[0] - 2 * pin_spacing + i * pin_spacing
            pin_y = position[1] - module_height//2 - pin_diameter//2
            
            pad = pya.Polygon.ellipse(pya.Box(-pin_diameter//2, -pin_diameter//2, 
                                            pin_diameter//2, pin_diameter//2), 16)
            pad_trans = pya.Trans(pin_x, pin_y)
            self.top_cell.shapes(self.layers['TOP_COPPER']).insert(pad, pad_trans)
            self.top_cell.shapes(self.layers['PAD']).insert(pad, pad_trans)
            
            drill = pya.Polygon.ellipse(pya.Box(-400, -400, 400, 400), 16)
            self.top_cell.shapes(self.layers['DRILL']).insert(drill, pad_trans)
        
        label_text = pya.Text(label, pya.Trans(position[0], position[1] + module_height//2 + 2000))
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(label_text)
    
    def create_traces(self):
        """Create basic power and signal traces"""
        trace_width = 300  # 0.3mm for signal traces
        power_trace_width = 800  # 0.8mm for power traces
        
        # Create some basic traces (simplified routing)
        # Power traces from power connector to ESP32
        power_start = self.components['POWER_CONN']
        esp32_power = (self.components['ESP32'][0] - 9000, self.components['ESP32'][1] - 12000)
        
        # Horizontal trace
        h_trace = pya.Box(power_start[0], power_start[1] - power_trace_width//2,
                         esp32_power[0], power_start[1] + power_trace_width//2)
        self.top_cell.shapes(self.layers['TOP_COPPER']).insert(h_trace)
        
        # Vertical trace
        v_trace = pya.Box(esp32_power[0] - power_trace_width//2, power_start[1],
                         esp32_power[0] + power_trace_width//2, esp32_power[1])
        self.top_cell.shapes(self.layers['TOP_COPPER']).insert(v_trace)
        
        # Add via at corner
        via = pya.Polygon.ellipse(pya.Box(-200, -200, 200, 200), 16)
        via_trans = pya.Trans(esp32_power[0], power_start[1])
        self.top_cell.shapes(self.layers['VIA']).insert(via, via_trans)
    
    def add_labels_and_info(self):
        """Add PCB information and labels"""
        # Title
        title = pya.Text("Smart Garden PCB v1.0", 
                        pya.Trans(self.pcb_width//2, self.pcb_height - 5000))
        title.size = 2000
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(title)
        
        # Copyright
        copyright_text = pya.Text("(C) 2025 AIdenation Project", 
                                 pya.Trans(5000, 2000))
        copyright_text.size = 800
        self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(copyright_text)
        
        # PCB specifications
        specs = [
            "PCB: 100x80mm, 2-layer",
            "MCU: ESP32-WROOM-32",
            "Power: 5V-12V DC",
            "Design: Smart Garden v1.0"
        ]
        
        for i, spec in enumerate(specs):
            spec_text = pya.Text(spec, pya.Trans(5000, self.pcb_height - 10000 - i * 2000))
            spec_text.size = 600
            self.top_cell.shapes(self.layers['TOP_SILKSCREEN']).insert(spec_text)
    
    def generate_pcb(self):
        """Generate the complete PCB layout"""
        print("Generating Smart Garden PCB layout...")
        
        # Create all PCB elements
        self.create_pcb_outline()
        print("✓ PCB outline created")
        
        self.create_esp32_footprint()
        print("✓ ESP32 footprint created")
        
        self.create_connector_footprints()
        print("✓ Connector footprints created")
        
        self.create_relay_footprints()
        print("✓ Relay footprints created")
        
        self.create_traces()
        print("✓ Basic traces created")
        
        self.add_labels_and_info()
        print("✓ Labels and info added")
        
        return self.layout

def main():
    """Main function to generate and save the PCB layout"""
    print("Smart Garden PCB Generator")
    print("=" * 40)
    
    # Create PCB layout
    pcb_generator = SmartGardenPCB()
    layout = pcb_generator.generate_pcb()
    
    # Save the layout
    output_file = "smart_garden_pcb.gds"
    layout.write(output_file)
    
    print(f"\n✓ PCB layout saved as: {output_file}")
    print("✓ Layout generation completed successfully!")
    print("\nTo view the PCB:")
    print("1. Open KLayout")
    print(f"2. Load the file: {output_file}")
    print("3. View different layers using the layer panel")
    
    return layout

if __name__ == "__main__":
    main()
