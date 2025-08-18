#include "SmartGarden.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <EEPROM.h>

SmartGarden::SmartGarden(const String& wifiSSID, const String& wifiPassword, const String& openAIKey) 
    : ssid(wifiSSID), password(wifiPassword), apiKey(openAIKey) {
    dht = new DHT(DHT_PIN, DHT_TYPE);
    lcd = new LiquidCrystal_I2C(LCD_ADDRESS, LCD_COLS, LCD_ROWS);
    server = new WebServer(80);
    
    // Initialize system status
    systemStatus.waterPumpActive = false;
    systemStatus.growLightActive = false;
    systemStatus.automaticMode = true;
    systemStatus.lastWatering = 0;
    systemStatus.lastAIUpdate = 0;
    systemStatus.systemHealth = "Initializing";
}

SmartGarden::~SmartGarden() {
    delete dht;
    delete lcd;
    delete server;
}

void SmartGarden::begin() {
    Serial.begin(115200);
    Serial.println("Starting Smart Garden System...");
    
    initializeHardware();
    initializeWiFi();
    initializeWebServer();
    
    // Initial sensor reading
    currentSensorData = readSensors();
    updateDisplay();
    
    systemStatus.systemHealth = "Running";
    Serial.println("Smart Garden System Ready!");
}

void SmartGarden::initializeHardware() {
    // Initialize pins
    pinMode(WATER_PUMP_PIN, OUTPUT);
    pinMode(LED_GROW_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(SOIL_MOISTURE_PIN, INPUT);
    pinMode(LDR_PIN, INPUT);
    
    // Turn off all outputs initially
    digitalWrite(WATER_PUMP_PIN, LOW);
    digitalWrite(LED_GROW_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(RELAY_PIN, LOW);
    
    // Initialize DHT sensor
    dht->begin();
    
    // Initialize LCD
    lcd->init();
    lcd->backlight();
    lcd->clear();
    lcd->setCursor(0, 0);
    lcd->print("Smart Garden v1.0");
    lcd->setCursor(0, 1);
    lcd->print("Initializing...");
    
    delay(2000);
}

void SmartGarden::initializeWiFi() {
    WiFi.begin(ssid.c_str(), password.c_str());
    lcd->clear();
    lcd->setCursor(0, 0);
    lcd->print("Connecting to WiFi");
    
    int dots = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        lcd->setCursor(dots % 20, 1);
        lcd->print(".");
        dots++;
        
        if (dots > 30) {
            lcd->clear();
            lcd->setCursor(0, 0);
            lcd->print("WiFi Failed!");
            lcd->setCursor(0, 1);
            lcd->print("Check credentials");
            delay(5000);
            ESP.restart();
        }
    }
    
    lcd->clear();
    lcd->setCursor(0, 0);
    lcd->print("WiFi Connected!");
    lcd->setCursor(0, 1);
    lcd->print("IP: " + WiFi.localIP().toString());
    delay(3000);
}

void SmartGarden::initializeWebServer() {
    setupRoutes();
    server->begin();
    Serial.println("Web server started on port 80");
}

void SmartGarden::setupRoutes() {
    server->on("/", [this]() { handleRoot(); });
    server->on("/api/data", [this]() { handleAPI(); });
    server->on("/api/control", [this]() { handleControl(); });
    server->on("/api/settings", [this]() { handleSettings(); });
    server->onNotFound([this]() { handleNotFound(); });
}

void SmartGarden::loop() {
    static unsigned long lastSensorRead = 0;
    static unsigned long lastAIUpdate = 0;
    
    unsigned long currentTime = millis();
    
    // Handle web clients
    server->handleClient();
    
    // Read sensors periodically
    if (currentTime - lastSensorRead >= SENSOR_READ_INTERVAL) {
        currentSensorData = readSensors();
        updateDisplay();
        lastSensorRead = currentTime;
    }
    
    // Get AI recommendations periodically
    if (currentTime - lastAIUpdate >= AI_UPDATE_INTERVAL) {
        currentRecommendation = getAIRecommendation();
        lastAIUpdate = currentTime;
        systemStatus.lastAIUpdate = currentTime;
    }
    
    // Automatic control based on AI recommendations
    if (systemStatus.automaticMode) {
        // Water pump control
        if (currentRecommendation.shouldWater && 
            !systemStatus.waterPumpActive && 
            (currentTime - systemStatus.lastWatering) >= WATERING_COOLDOWN) {
            manualWater();
        }
        
        // Grow light control
        if (currentRecommendation.shouldTurnOnGrowLight != systemStatus.growLightActive) {
            controlGrowLight(currentRecommendation.shouldTurnOnGrowLight);
        }
    }
    
    // Log data
    logData();
    
    delay(100);
}

SensorData SmartGarden::readSensors() {
    SensorData data;
    data.timestamp = millis();
    
    // Read DHT sensor
    data.temperature = dht->readTemperature();
    data.humidity = dht->readHumidity();
    
    // Read analog sensors
    data.soilMoisture = analogRead(SOIL_MOISTURE_PIN);
    data.lightLevel = analogRead(LDR_PIN);
    
    // Validate readings
    if (isnan(data.temperature) || isnan(data.humidity)) {
        data.temperature = -999;
        data.humidity = -999;
        Serial.println("Failed to read from DHT sensor!");
    }
    
    return data;
}

void SmartGarden::updateDisplay() {
    lcd->clear();
    
    // Line 1: Temperature and Humidity
    lcd->setCursor(0, 0);
    if (currentSensorData.temperature > -100) {
        lcd->print("T:" + String(currentSensorData.temperature, 1) + "C ");
        lcd->print("H:" + String(currentSensorData.humidity, 1) + "%");
    } else {
        lcd->print("Sensor Error!");
    }
    
    // Line 2: Soil moisture and light
    lcd->setCursor(0, 1);
    lcd->print("M:" + String(currentSensorData.soilMoisture) + " ");
    lcd->print("L:" + String(currentSensorData.lightLevel));
    
    // Line 3: System status
    lcd->setCursor(0, 2);
    lcd->print("Pump:" + String(systemStatus.waterPumpActive ? "ON " : "OFF"));
    lcd->print(" LED:" + String(systemStatus.growLightActive ? "ON" : "OFF"));
    
    // Line 4: Plant health or WiFi status
    lcd->setCursor(0, 3);
    if (WiFi.status() == WL_CONNECTED) {
        lcd->print(currentRecommendation.plantHealthStatus);
    } else {
        lcd->print("WiFi Disconnected");
    }
}

void SmartGarden::controlWaterPump(bool state) {
    systemStatus.waterPumpActive = state;
    digitalWrite(WATER_PUMP_PIN, state ? HIGH : LOW);
    digitalWrite(RELAY_PIN, state ? HIGH : LOW);
    
    if (state) {
        systemStatus.lastWatering = millis();
        Serial.println("Water pump ON");
        playAlert(200);
    } else {
        Serial.println("Water pump OFF");
    }
}

void SmartGarden::controlGrowLight(bool state) {
    systemStatus.growLightActive = state;
    digitalWrite(LED_GROW_PIN, state ? HIGH : LOW);
    Serial.println("Grow light " + String(state ? "ON" : "OFF"));
}

void SmartGarden::playAlert(int duration) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(duration);
    digitalWrite(BUZZER_PIN, LOW);
}

void SmartGarden::manualWater() {
    if (!systemStatus.waterPumpActive) {
        controlWaterPump(true);
        delay(WATERING_DURATION);
        controlWaterPump(false);
    }
}

void SmartGarden::toggleGrowLight() {
    controlGrowLight(!systemStatus.growLightActive);
}

void SmartGarden::setAutomaticMode(bool mode) {
    systemStatus.automaticMode = mode;
    Serial.println("Automatic mode: " + String(mode ? "ON" : "OFF"));
}

AIRecommendation SmartGarden::getAIRecommendation() {
    AIRecommendation recommendation;
    
    // Simple rule-based AI (can be replaced with actual AI API call)
    recommendation.shouldWater = currentSensorData.soilMoisture < MOISTURE_THRESHOLD_LOW;
    recommendation.shouldTurnOnGrowLight = currentSensorData.lightLevel < LIGHT_THRESHOLD_LOW;
    
    recommendation.optimalTemperature = 25.0;
    recommendation.optimalHumidity = 60.0;
    recommendation.optimalMoisture = 500;
    
    // Determine plant health status
    recommendation.plantHealthStatus = getPlantHealthStatus(currentSensorData);
    
    // Generate recommendations
    String rec = "";
    if (currentSensorData.soilMoisture < MOISTURE_THRESHOLD_LOW) {
        rec += "Water needed. ";
    }
    if (currentSensorData.lightLevel < LIGHT_THRESHOLD_LOW) {
        rec += "More light needed. ";
    }
    if (currentSensorData.temperature < TEMPERATURE_THRESHOLD_LOW) {
        rec += "Temperature too low. ";
    } else if (currentSensorData.temperature > TEMPERATURE_THRESHOLD_HIGH) {
        rec += "Temperature too high. ";
    }
    
    recommendation.recommendations = rec.length() > 0 ? rec : "Conditions optimal.";
    
    return recommendation;
}

void SmartGarden::logData() {
    // Log to Serial for debugging
    Serial.println("=== Sensor Data ===");
    Serial.println("Temperature: " + String(currentSensorData.temperature));
    Serial.println("Humidity: " + String(currentSensorData.humidity));
    Serial.println("Soil Moisture: " + String(currentSensorData.soilMoisture));
    Serial.println("Light Level: " + String(currentSensorData.lightLevel));
    Serial.println("Plant Status: " + currentRecommendation.plantHealthStatus);
    Serial.println("==================");
}

// Web API handlers
void SmartGarden::handleRoot() {
    String html = generateHTML();
    server->send(200, "text/html", html);
}

void SmartGarden::handleAPI() {
    String json = generateJSON();
    server->send(200, "application/json", json);
}

void SmartGarden::handleControl() {
    if (server->hasArg("action")) {
        String action = server->arg("action");
        
        if (action == "water") {
            manualWater();
            server->send(200, "application/json", "{\"status\":\"success\",\"message\":\"Watering started\"}");
        } else if (action == "light") {
            toggleGrowLight();
            server->send(200, "application/json", "{\"status\":\"success\",\"message\":\"Light toggled\"}");
        } else if (action == "auto") {
            String mode = server->arg("mode");
            setAutomaticMode(mode == "true");
            server->send(200, "application/json", "{\"status\":\"success\",\"message\":\"Mode changed\"}");
        } else {
            server->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Invalid action\"}");
        }
    } else {
        server->send(400, "application/json", "{\"status\":\"error\",\"message\":\"No action specified\"}");
    }
}

void SmartGarden::handleSettings() {
    server->send(200, "application/json", "{\"status\":\"success\",\"message\":\"Settings endpoint\"}");
}

void SmartGarden::handleNotFound() {
    server->send(404, "text/plain", "Not found");
}

String SmartGarden::generateHTML() {
    String html = R"(
<!DOCTYPE html>
<html>
<head>
    <title>Smart Garden Dashboard</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; background-color: #f0f8f0; }
        .container { max-width: 800px; margin: 0 auto; }
        .header { text-align: center; color: #2e7d32; margin-bottom: 30px; }
        .card { background: white; border-radius: 10px; padding: 20px; margin: 10px 0; box-shadow: 0 2px 4px rgba(0,0,0,0.1); }
        .sensor-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 15px; }
        .sensor-item { text-align: center; padding: 15px; background: #e8f5e8; border-radius: 8px; }
        .sensor-value { font-size: 24px; font-weight: bold; color: #1b5e20; }
        .sensor-label { font-size: 14px; color: #666; margin-top: 5px; }
        .control-panel { display: flex; gap: 10px; flex-wrap: wrap; justify-content: center; }
        .btn { padding: 10px 20px; border: none; border-radius: 5px; cursor: pointer; font-size: 16px; }
        .btn-primary { background: #4caf50; color: white; }
        .btn-secondary { background: #ff9800; color: white; }
        .btn:hover { opacity: 0.8; }
        .status { padding: 10px; border-radius: 5px; text-align: center; margin: 10px 0; }
        .status.healthy { background: #c8e6c9; color: #2e7d32; }
        .status.warning { background: #ffe0b2; color: #f57c00; }
        .status.critical { background: #ffcdd2; color: #c62828; }
    </style>
    <script>
        function sendCommand(action, param = '') {
            let url = '/api/control?action=' + action;
            if (param) url += '&mode=' + param;
            
            fetch(url)
            .then(response => response.json())
            .then(data => {
                alert(data.message);
                setTimeout(() => location.reload(), 1000);
            })
            .catch(error => alert('Error: ' + error));
        }
        
        function refreshData() {
            fetch('/api/data')
            .then(response => response.json())
            .then(data => {
                document.getElementById('temp-value').textContent = data.temperature + '°C';
                document.getElementById('humidity-value').textContent = data.humidity + '%';
                document.getElementById('moisture-value').textContent = data.soilMoisture;
                document.getElementById('light-value').textContent = data.lightLevel;
                document.getElementById('plant-status').textContent = data.plantHealthStatus;
            });
        }
        
        setInterval(refreshData, 5000);
    </script>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>🌱 Smart Garden Dashboard</h1>
            <p>AIdenation Smart Garden System</p>
        </div>
        
        <div class="card">
            <h2>Sensor Readings</h2>
            <div class="sensor-grid">
                <div class="sensor-item">
                    <div class="sensor-value" id="temp-value">)" + String(currentSensorData.temperature, 1) + R"(°C</div>
                    <div class="sensor-label">Temperature</div>
                </div>
                <div class="sensor-item">
                    <div class="sensor-value" id="humidity-value">)" + String(currentSensorData.humidity, 1) + R"(%</div>
                    <div class="sensor-label">Humidity</div>
                </div>
                <div class="sensor-item">
                    <div class="sensor-value" id="moisture-value">)" + String(currentSensorData.soilMoisture) + R"(</div>
                    <div class="sensor-label">Soil Moisture</div>
                </div>
                <div class="sensor-item">
                    <div class="sensor-value" id="light-value">)" + String(currentSensorData.lightLevel) + R"(</div>
                    <div class="sensor-label">Light Level</div>
                </div>
            </div>
        </div>
        
        <div class="card">
            <h2>Plant Health Status</h2>
            <div class="status healthy">
                <span id="plant-status">)" + currentRecommendation.plantHealthStatus + R"(</span>
            </div>
            <p><strong>Recommendations:</strong> )" + currentRecommendation.recommendations + R"(</p>
        </div>
        
        <div class="card">
            <h2>Control Panel</h2>
            <div class="control-panel">
                <button class="btn btn-primary" onclick="sendCommand('water')">💧 Water Now</button>
                <button class="btn btn-secondary" onclick="sendCommand('light')">💡 Toggle Light</button>
                <button class="btn btn-primary" onclick="sendCommand('auto', 'true')">🤖 Auto Mode ON</button>
                <button class="btn btn-secondary" onclick="sendCommand('auto', 'false')">👤 Manual Mode</button>
            </div>
        </div>
        
        <div class="card">
            <h2>System Status</h2>
            <p><strong>Water Pump:</strong> )" + String(systemStatus.waterPumpActive ? "ON" : "OFF") + R"(</p>
            <p><strong>Grow Light:</strong> )" + String(systemStatus.growLightActive ? "ON" : "OFF") + R"(</p>
            <p><strong>Automatic Mode:</strong> )" + String(systemStatus.automaticMode ? "ON" : "OFF") + R"(</p>
            <p><strong>WiFi:</strong> )" + WiFi.localIP().toString() + R"(</p>
        </div>
    </div>
</body>
</html>
)";
    return html;
}

String SmartGarden::generateJSON() {
    DynamicJsonDocument doc(1024);
    
    doc["temperature"] = currentSensorData.temperature;
    doc["humidity"] = currentSensorData.humidity;
    doc["soilMoisture"] = currentSensorData.soilMoisture;
    doc["lightLevel"] = currentSensorData.lightLevel;
    doc["timestamp"] = currentSensorData.timestamp;
    
    doc["plantHealthStatus"] = currentRecommendation.plantHealthStatus;
    doc["recommendations"] = currentRecommendation.recommendations;
    doc["shouldWater"] = currentRecommendation.shouldWater;
    doc["shouldTurnOnGrowLight"] = currentRecommendation.shouldTurnOnGrowLight;
    
    doc["waterPumpActive"] = systemStatus.waterPumpActive;
    doc["growLightActive"] = systemStatus.growLightActive;
    doc["automaticMode"] = systemStatus.automaticMode;
    doc["systemHealth"] = systemStatus.systemHealth;
    
    String json;
    serializeJson(doc, json);
    return json;
}

// Utility functions implementation
String formatTimestamp(unsigned long timestamp) {
    unsigned long seconds = timestamp / 1000;
    unsigned long minutes = seconds / 60;
    unsigned long hours = minutes / 60;
    
    return String(hours) + ":" + String(minutes % 60) + ":" + String(seconds % 60);
}

float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

bool isInRange(float value, float min_val, float max_val) {
    return (value >= min_val && value <= max_val);
}

String getPlantHealthStatus(const SensorData& data) {
    int healthScore = 0;
    
    // Check temperature
    if (isInRange(data.temperature, TEMPERATURE_THRESHOLD_LOW, TEMPERATURE_THRESHOLD_HIGH)) {
        healthScore += 25;
    }
    
    // Check humidity
    if (isInRange(data.humidity, HUMIDITY_THRESHOLD_LOW, HUMIDITY_THRESHOLD_HIGH)) {
        healthScore += 25;
    }
    
    // Check soil moisture
    if (isInRange(data.soilMoisture, MOISTURE_THRESHOLD_LOW, MOISTURE_THRESHOLD_HIGH)) {
        healthScore += 25;
    }
    
    // Check light level
    if (isInRange(data.lightLevel, LIGHT_THRESHOLD_LOW, LIGHT_THRESHOLD_HIGH)) {
        healthScore += 25;
    }
    
    if (healthScore >= 75) return "Excellent";
    else if (healthScore >= 50) return "Good";
    else if (healthScore >= 25) return "Fair";
    else return "Poor";
}
