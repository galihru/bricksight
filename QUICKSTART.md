# Smart Garden System - Quick Start Guide

## 🚀 Quick Installation

### Prerequisites

- Arduino IDE 1.8.19+ or PlatformIO
- ESP32 development board
- Required sensors and components (see BOM)

### 1-Minute Setup

```bash
# Clone the repository
git clone https://github.com/galihru/smartgarden.git
cd smartgarden

# Install PlatformIO (recommended)
pip install platformio

# Build and upload (PlatformIO)
pio run -t upload

# OR using Arduino IDE:
# 1. Open arduino/SmartGarden.ino
# 2. Install required libraries
# 3. Update WiFi credentials
# 4. Upload to board
```

### WiFi Configuration

Edit `arduino/SmartGarden.ino`:

```cpp
const String WIFI_SSID = "YourWiFiName";
const String WIFI_PASSWORD = "YourWiFiPassword";
```

### Hardware Connections

| ESP32 Pin | Component | Wire Color |
|-----------|-----------|------------|
| GPIO4     | DHT22     | Yellow     |
| GPIO5     | Pump Relay| Blue       |
| A0        | Soil Sensor| Brown     |
| 3.3V      | Sensors VCC| Red       |
| GND       | Common GND | Black      |

### Access Dashboard

1. Power on the system
2. Check LCD for IP address
3. Open browser: `http://[ESP32_IP]/`

## 📱 Features

- ✅ Real-time monitoring
- ✅ Automated watering  
- ✅ AI plant health analysis
- ✅ Mobile-responsive web interface
- ✅ Manual override controls

## 🔧 Troubleshooting

- **No WiFi**: Check credentials and signal strength
- **Sensor errors**: Verify wiring and power supply
- **Web access**: Confirm IP address and network connection

## 📖 Full Documentation

See [README.md](README.md) for complete setup instructions.
