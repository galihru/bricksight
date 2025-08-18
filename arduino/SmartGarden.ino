/*
 * Smart Garden System - AIdenation Project
 * Arduino main file for ESP32/ESP8266
 *
 * Features:
 * - Automatic plant watering based on soil moisture
 * - Climate monitoring (temperature, humidity, light)
 * - Web interface for remote monitoring and control
 * - AI-powered plant health recommendations
 * - LCD display for local monitoring
 * - Manual override controls
 *
 * Hardware Requirements:
 * - ESP32 or ESP8266 microcontroller
 * - DHT22 temperature/humidity sensor
 * - Soil moisture sensor
 * - LDR (Light Dependent Resistor)
 * - Water pump with relay
 * - LED grow lights
 * - 20x4 I2C LCD display
 * - Buzzer for alerts
 *
 * Author: AIdenation Team
 * Version: 1.0
 * Date: 2025
 */

#include "SmartGarden.h"

// WiFi credentials - CHANGE THESE TO YOUR NETWORK
const String WIFI_SSID = "YourWiFiName";
const String WIFI_PASSWORD = "YourWiFiPassword";

// OpenAI API key for AI recommendations (optional)
const String OPENAI_API_KEY = "your_openai_api_key_here";

// Create SmartGarden instance
SmartGarden *garden;

void setup()
{
    Serial.begin(115200);
    Serial.println();
    Serial.println("=================================");
    Serial.println("   Smart Garden System v1.0     ");
    Serial.println("      AIdenation Project         ");
    Serial.println("=================================");
    Serial.println();

    // Initialize smart garden system
    garden = new SmartGarden(WIFI_SSID, WIFI_PASSWORD, OPENAI_API_KEY);
    garden->begin();

    Serial.println("Setup completed successfully!");
    Serial.println("Access web interface at: http://" + WiFi.localIP().toString());
    Serial.println();
}

void loop()
{
    // Main system loop
    garden->loop();

    // Small delay to prevent watchdog timer issues
    delay(10);
}

// Optional: Handle serial commands for testing
void serialEvent()
{
    if (Serial.available())
    {
        String command = Serial.readStringUntil('\n');
        command.trim();

        if (command == "water")
        {
            Serial.println("Manual watering triggered via serial");
            garden->manualWater();
        }
        else if (command == "light")
        {
            Serial.println("Grow light toggled via serial");
            garden->toggleGrowLight();
        }
        else if (command == "auto")
        {
            Serial.println("Automatic mode enabled via serial");
            garden->setAutomaticMode(true);
        }
        else if (command == "manual")
        {
            Serial.println("Manual mode enabled via serial");
            garden->setAutomaticMode(false);
        }
        else if (command == "status")
        {
            Serial.println("=== Current System Status ===");
            SensorData data = garden->getCurrentSensorData();
            SystemStatus status = garden->getSystemStatus();

            Serial.println("Temperature: " + String(data.temperature, 1) + "°C");
            Serial.println("Humidity: " + String(data.humidity, 1) + "%");
            Serial.println("Soil Moisture: " + String(data.soilMoisture));
            Serial.println("Light Level: " + String(data.lightLevel));
            Serial.println("Water Pump: " + String(status.waterPumpActive ? "ON" : "OFF"));
            Serial.println("Grow Light: " + String(status.growLightActive ? "ON" : "OFF"));
            Serial.println("Auto Mode: " + String(status.automaticMode ? "ON" : "OFF"));
            Serial.println("System Health: " + status.systemHealth);
            Serial.println("============================");
        }
        else if (command == "help")
        {
            Serial.println("Available commands:");
            Serial.println("  water  - Trigger manual watering");
            Serial.println("  light  - Toggle grow light");
            Serial.println("  auto   - Enable automatic mode");
            Serial.println("  manual - Enable manual mode");
            Serial.println("  status - Show system status");
            Serial.println("  help   - Show this help message");
        }
        else
        {
            Serial.println("Unknown command: " + command);
            Serial.println("Type 'help' for available commands");
        }
    }
}

// Optional: Handle over-the-air updates
#ifdef ESP32
#include <Update.h>
void handleOTAUpdate()
{
    // OTA update handling code can be added here
    // This is useful for remote firmware updates
}
#endif

// Optional: Deep sleep mode for battery operation
void enterDeepSleep(int minutes)
{
    Serial.println("Entering deep sleep for " + String(minutes) + " minutes");
#ifdef ESP32
    esp_sleep_enable_timer_wakeup(minutes * 60 * 1000000ULL); // Convert to microseconds
    esp_deep_sleep_start();
#elif defined(ESP8266)
    ESP.deepSleep(minutes * 60 * 1000000); // Convert to microseconds
#endif
}

// Emergency stop function
void emergencyStop()
{
    Serial.println("EMERGENCY STOP ACTIVATED!");

    // Turn off all actuators
    digitalWrite(WATER_PUMP_PIN, LOW);
    digitalWrite(LED_GROW_PIN, LOW);
    digitalWrite(RELAY_PIN, LOW);

    // Sound alarm
    for (int i = 0; i < 5; i++)
    {
        digitalWrite(BUZZER_PIN, HIGH);
        delay(200);
        digitalWrite(BUZZER_PIN, LOW);
        delay(200);
    }

    Serial.println("All systems stopped. Reset to continue.");
    while (1)
    {
        delay(1000); // Infinite loop until reset
    }
}
