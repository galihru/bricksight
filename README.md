# 🌱 Smart Garden System - AIdenation Project

An intelligent IoT-based plant monitoring and care system that combines sensors, automation, and AI to optimize plant growth conditions.

## 🚀 Features

### 🔧 Hardware Capabilities

- **Real-time Environmental Monitoring**: Temperature, humidity, soil moisture, and light levels
- **Automated Plant Care**: Smart watering system based on soil moisture levels
- **Intelligent Lighting**: Automated grow light control based on ambient light conditions
- **LCD Display**: Local monitoring with 20x4 character display
- **Web Interface**: Remote monitoring and control via WiFi
- **Manual Override**: Physical and web-based manual control options

### 🤖 AI Integration

- **Plant Health Assessment**: AI-powered analysis of plant conditions
- **Smart Recommendations**: Personalized care suggestions
- **Predictive Watering**: Learns optimal watering patterns
- **Growth Optimization**: Adjusts conditions for maximum plant health

### 📱 Connectivity

- **WiFi Enabled**: Remote access from anywhere
- **RESTful API**: JSON-based data exchange
- **Real-time Updates**: Live sensor data streaming
- **Mobile Responsive**: Works on all devices

## 📋 Hardware Requirements

### 🧠 Microcontroller

- **ESP32 or ESP8266** development board
- Minimum 4MB flash memory
- WiFi capability

### 📡 Sensors

- **DHT22**: Temperature and humidity sensor
- **Soil Moisture Sensor**: Capacitive or resistive type
- **LDR (Light Dependent Resistor)**: For ambient light measurement
- **Optional**: pH sensor, EC sensor for advanced monitoring

### ⚡ Actuators

- **Water Pump**: 12V DC submersible pump (3-5L/min capacity)
- **Relay Module**: 5V relay board for pump control
- **LED Grow Light**: Full spectrum LED strip or panel
- **Buzzer**: For audio alerts

### 🖥️ Display & Interface

- **20x4 I2C LCD**: For local status display
- **Push Buttons**: For manual control (optional)
- **Status LEDs**: Visual indicators

### 🔌 Power Supply

- **12V DC Adapter**: Main power supply (2A minimum)
- **5V Regulator**: For microcontroller and sensors
- **Battery Backup**: Optional UPS functionality

## 🛠️ Installation Guide

### 1. Hardware Assembly

#### Wiring Connections (ESP32)

```
ESP32 Pin    | Component        | Wire Color
-------------|------------------|------------
GPIO4        | DHT22 Data       | Yellow
GPIO5        | Water Pump Relay | Blue
GPIO6        | LED Grow Light   | Green
GPIO7        | Buzzer          | Orange
A0 (GPIO36)  | Soil Moisture   | Brown
A1 (GPIO39)  | LDR Sensor      | Purple
GPIO21       | LCD SDA (I2C)   | White
GPIO22       | LCD SCL (I2C)   | Gray
3.3V         | Sensors VCC     | Red
GND          | Common Ground   | Black
VIN          | 5V Power Input  | Red
```

#### PCB Design

Use the provided KLayout script to generate the PCB layout:

```bash
cd pcb
generate_pcb.bat
```

### 2. Software Installation

#### Arduino IDE Setup

1. Install Arduino IDE (version 1.8.19 or later)
2. Add ESP32 board package:
   - File > Preferences
   - Additional Board Manager URLs: `https://dl.espressif.com/dl/package_esp32_index.json`
   - Tools > Board Manager > Search "ESP32" > Install

#### Required Libraries

Install these libraries through Arduino IDE Library Manager:

```
- ArduinoJson (v6.21.3+)
- DHT sensor library (v1.4.4+)
- LiquidCrystal I2C (v1.1.2+)
- WiFi (Built-in)
- WebServer (Built-in)
- HTTPClient (Built-in)
```

#### Code Upload

1. Open `arduino/SmartGarden.ino`
2. Update WiFi credentials:

   ```cpp
   const String WIFI_SSID = "YourWiFiName";
   const String WIFI_PASSWORD = "YourWiFiPassword";
   ```

3. Select board: ESP32 Dev Module
4. Upload code to microcontroller

### 3. Web Interface Setup

The web interface is embedded in the Arduino code and served automatically. Access it via:

```
http://[ESP32_IP_ADDRESS]/
```

## 🎮 Usage Guide

### Initial Setup

1. Power on the system
2. Wait for WiFi connection (check LCD display)
3. Note the IP address displayed on LCD
4. Open web browser and navigate to the IP address

### Web Interface Controls

- **💧 Water Now**: Manually trigger watering cycle
- **💡 Toggle Light**: Turn grow light on/off
- **🤖 Auto Mode**: Enable AI-controlled automation
- **👤 Manual Mode**: Switch to manual control

### Serial Commands

For debugging and testing, use these serial commands:

```
water   - Trigger manual watering
light   - Toggle grow light
auto    - Enable automatic mode
manual  - Enable manual mode
status  - Show current system status
help    - Show available commands
```

### Monitoring Features

- **Real-time sensor data**: Updated every 5 seconds
- **Plant health status**: AI-assessed condition
- **System alerts**: Visual and audio notifications
- **Historical data**: Logged to serial output

## 📊 API Documentation

### Endpoints

#### GET `/api/data`

Returns current sensor readings and system status

```json
{
  "temperature": 25.5,
  "humidity": 65.2,
  "soilMoisture": 450,
  "lightLevel": 320,
  "plantHealthStatus": "Excellent",
  "recommendations": "Conditions optimal",
  "waterPumpActive": false,
  "growLightActive": true,
  "automaticMode": true,
  "systemHealth": "Running"
}
```

#### POST `/api/control`

Control system actuators

- `?action=water` - Trigger watering
- `?action=light` - Toggle grow light
- `?action=auto&mode=true` - Enable auto mode
- `?action=auto&mode=false` - Enable manual mode

## 🔧 Configuration

### Sensor Calibration

Adjust these values in `SmartGarden.h`:

```cpp
#define MOISTURE_THRESHOLD_LOW 300    // Dry soil
#define MOISTURE_THRESHOLD_HIGH 700   // Wet soil
#define TEMPERATURE_THRESHOLD_LOW 15.0
#define TEMPERATURE_THRESHOLD_HIGH 35.0
#define LIGHT_THRESHOLD_LOW 200       // Dark
#define LIGHT_THRESHOLD_HIGH 800      // Bright
```

### Timing Settings

```cpp
#define SENSOR_READ_INTERVAL 5000     // Sensor reading frequency
#define WATERING_DURATION 3000        // Watering time (ms)
#define WATERING_COOLDOWN 30000       // Minimum time between watering
#define AI_UPDATE_INTERVAL 300000     // AI recommendation frequency
```

## 🧪 Testing & Troubleshooting

### System Tests

1. **Sensor Test**: Check serial output for sensor readings
2. **WiFi Test**: Verify connection and IP assignment
3. **Actuator Test**: Test pump and light manually
4. **Web Interface Test**: Access dashboard from browser

### Common Issues

| Problem | Solution |
|---------|----------|
| WiFi won't connect | Check credentials, signal strength |
| Sensors show -999 | Check wiring, power supply |
| Pump won't activate | Check relay wiring, power supply |
| Web page won't load | Check IP address, firewall settings |

### Debug Mode

Enable debug output by adding to setup():

```cpp
Serial.setDebugOutput(true);
```

## 🔄 Maintenance

### Regular Maintenance

- **Weekly**: Clean sensors, check water reservoir
- **Monthly**: Calibrate sensors, update firmware
- **Seasonally**: Replace sensor probes, check connections

### Firmware Updates

1. Download latest code from GitHub
2. Update libraries if needed
3. Upload new firmware via Arduino IDE
4. Test all functions after update

## 🤝 Contributing

### Development Setup

1. Fork the repository
2. Create feature branch
3. Make changes and test thoroughly
4. Submit pull request with detailed description

### Code Standards

- Use descriptive variable names
- Comment complex logic
- Follow Arduino coding style
- Test on actual hardware

### Reporting Issues

Include this information:

- Hardware configuration
- Firmware version
- Steps to reproduce
- Serial output logs
- Photos of setup (if relevant)

## 📄 License

This project is open source and available under the MIT License.

## 📞 Support

- **GitHub Issues**: [Report bugs and request features](https://github.com/galihru/smartgarden/issues)
- **Documentation**: Check this README and code comments
- **Community**: Join discussions in GitHub Discussions

## 🙏 Acknowledgments

- **AIdenation Team**: Original concept and development
- **Arduino Community**: Libraries and support
- **Open Source Contributors**: Various sensor libraries and examples

---

**Happy Growing! 🌱**

Made with ❤️ by the AIdenation Team
