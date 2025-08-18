# Smart Garden System - Library Dependencies

## Required Arduino Libraries

To compile and run this project, you need to install the following libraries through the Arduino IDE Library Manager:

### Core Libraries (ESP32/ESP8266)

1. **ESP32/ESP8266 Board Package**
   - ESP32: `https://dl.espressif.com/dl/package_esp32_index.json`
   - ESP8266: `https://arduino.esp8266.com/stable/package_esp8266com_index.json`

### Sensor Libraries

1. **DHT sensor library** by Adafruit
   - Version: 1.4.4 or higher
   - For DHT22 temperature/humidity sensor

2. **OneWire** by Jim Studt
   - Version: 2.3.7 or higher
   - Required for some temperature sensors

3. **DallasTemperature** by Miles Burton
   - Version: 3.9.0 or higher
   - For DS18B20 temperature sensors (optional)

### Display Libraries

1. **LiquidCrystal I2C** by Frank de Brabander
   - Version: 1.1.2 or higher
   - For 20x4 I2C LCD display

### Networking Libraries

1. **ArduinoJson** by Benoit Blanchon
   - Version: 6.21.3 or higher
   - For JSON data handling in web API

2. **WiFi** (Built-in)
   - Comes with ESP32/ESP8266 core

3. **WebServer** (Built-in)
   - Comes with ESP32/ESP8266 core

4. **HTTPClient** (Built-in)
   - For making HTTP requests to external APIs

### Storage Libraries

1. **EEPROM** (Built-in)
   - For persistent storage of settings

### Optional Libraries

1. **AsyncTCP** (ESP32) / **ESPAsyncTCP** (ESP8266)
   - For advanced async web server capabilities

2. **ArduinoOTA**
   - For over-the-air firmware updates

## Installation Instructions

### Method 1: Arduino IDE Library Manager

1. Open Arduino IDE
2. Go to Tools > Manage Libraries
3. Search for each library by name
4. Click Install on each required library

### Method 2: PlatformIO

If using PlatformIO, add these to your `platformio.ini`:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
lib_deps = 
    adafruit/DHT sensor library@^1.4.4
    adafruit/Adafruit Unified Sensor@^1.1.14
    marcoschwartz/LiquidCrystal_I2C@^1.1.2
    bblanchon/ArduinoJson@^6.21.3
    milesburton/DallasTemperature@^3.9.0
    paulstoffregen/OneWire@^2.3.7
```

### Method 3: Manual Installation

Download libraries from their GitHub repositories and extract to Arduino/libraries folder:

- DHT Library: <https://github.com/adafruit/DHT-sensor-library>
- ArduinoJson: <https://github.com/bblanchon/ArduinoJson>
- LiquidCrystal I2C: <https://github.com/johnrickman/LiquidCrystal_I2C>

## Board Configuration

### ESP32 Settings

- Board: "ESP32 Dev Module"
- Flash Mode: "QIO"
- Flash Size: "4MB"
- Partition Scheme: "Default 4MB with spiffs"
- Flash Frequency: "80MHz"
- Upload Speed: "921600"

### ESP8266 Settings

- Board: "NodeMCU 1.0 (ESP-12E Module)"
- Flash Size: "4M (3M SPIFFS)"
- Flash Mode: "DIO"
- Flash Frequency: "40MHz"
- Upload Speed: "115200"

## Troubleshooting

### Common Issues

1. **Library not found**: Make sure all libraries are installed correctly
2. **Compilation errors**: Check ESP32/ESP8266 core version compatibility
3. **WiFi connection issues**: Verify SSID and password in code
4. **Sensor reading errors**: Check wiring and sensor connections

### Library Conflicts

If you encounter conflicts between different versions:

1. Remove all related libraries
2. Restart Arduino IDE
3. Install the specific versions mentioned above

## Hardware Connections

Refer to the schematic in the PCB folder for proper connections:

- DHT22: Data pin to GPIO4
- Soil Moisture: Analog pin to A0
- LDR: Analog pin to A1
- Water Pump Relay: Control pin to GPIO5
- Grow Light: Control pin to GPIO6
- Buzzer: Control pin to GPIO7
- LCD I2C: SDA to GPIO21, SCL to GPIO22 (ESP32)
