#ifndef SMARTGARDEN_H
#define SMARTGARDEN_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <time.h>

// Pin Definitions
#define DHT_PIN 4
#define DHT_TYPE DHT22
#define SOIL_MOISTURE_PIN A0
#define LDR_PIN A1
#define WATER_PUMP_PIN 5
#define LED_GROW_PIN 6
#define BUZZER_PIN 7
#define RELAY_PIN 8

// LCD I2C Address
#define LCD_ADDRESS 0x27
#define LCD_COLS 20
#define LCD_ROWS 4

// Sensor Thresholds
#define MOISTURE_THRESHOLD_LOW 300
#define MOISTURE_THRESHOLD_HIGH 700
#define TEMPERATURE_THRESHOLD_LOW 15.0
#define TEMPERATURE_THRESHOLD_HIGH 35.0
#define HUMIDITY_THRESHOLD_LOW 40.0
#define HUMIDITY_THRESHOLD_HIGH 80.0
#define LIGHT_THRESHOLD_LOW 200
#define LIGHT_THRESHOLD_HIGH 800

// Timing Constants
#define SENSOR_READ_INTERVAL 5000    // 5 seconds
#define WATERING_DURATION 3000       // 3 seconds
#define WATERING_COOLDOWN 30000      // 30 seconds
#define AI_UPDATE_INTERVAL 300000    // 5 minutes

// Structure for sensor data
struct SensorData {
    float temperature;
    float humidity;
    int soilMoisture;
    int lightLevel;
    unsigned long timestamp;
};

// Structure for AI recommendations
struct AIRecommendation {
    bool shouldWater;
    bool shouldTurnOnGrowLight;
    float optimalTemperature;
    float optimalHumidity;
    int optimalMoisture;
    String plantHealthStatus;
    String recommendations;
};

// Structure for system status
struct SystemStatus {
    bool waterPumpActive;
    bool growLightActive;
    bool automaticMode;
    unsigned long lastWatering;
    unsigned long lastAIUpdate;
    String systemHealth;
};

class SmartGarden {
private:
    DHT* dht;
    LiquidCrystal_I2C* lcd;
    WebServer* server;
    
    SensorData currentSensorData;
    AIRecommendation currentRecommendation;
    SystemStatus systemStatus;
    
    String ssid;
    String password;
    String apiKey;
    
    // Private methods
    void initializeHardware();
    void initializeWiFi();
    void initializeWebServer();
    void setupRoutes();
    SensorData readSensors();
    void updateDisplay();
    void controlWaterPump(bool state);
    void controlGrowLight(bool state);
    void playAlert(int duration);
    AIRecommendation getAIRecommendation();
    void logData();
    String generateHTML();
    String generateJSON();

public:
    SmartGarden(const String& wifiSSID, const String& wifiPassword, const String& openAIKey);
    ~SmartGarden();
    
    void begin();
    void loop();
    void handleClient();
    
    // Manual control methods
    void manualWater();
    void toggleGrowLight();
    void setAutomaticMode(bool mode);
    
    // Getter methods
    SensorData getCurrentSensorData() const;
    AIRecommendation getCurrentRecommendation() const;
    SystemStatus getSystemStatus() const;
    
    // Web API handlers
    void handleRoot();
    void handleAPI();
    void handleControl();
    void handleSettings();
    void handleNotFound();
};

// Utility functions
String formatTimestamp(unsigned long timestamp);
float mapFloat(float x, float in_min, float in_max, float out_min, float out_max);
bool isInRange(float value, float min_val, float max_val);
String getPlantHealthStatus(const SensorData& data);

#endif // SMARTGARDEN_H
