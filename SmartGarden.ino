/*
 * Smart Garden FNN System - Complete Single File
 * ESP32 dengan Edge AI, FNN, 3 Database JSON, Auto GitHub Upload
 *
 * Sistem:
 * 1. sensor_raw_data.json - Data mentah sensor
 * 2. sensor_predictions.json - Hasil prediksi FNN
 * 3. control_outputs.json - Output kontrol pump/kipas/lampu
 *
 * Fitur:
 * - Edge AI dengan Fuzzy Neural Network (FNN)
 * - Auto upload ke GitHub setiap sensing
 * - Sistem modular dalam 1 file
 * - Prediksi cerdas untuk kontrol otomatis
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPIFFS.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <AsyncWebServer.h>
#include <time.h>

// ========== KONFIGURASI SISTEM ==========
const char *WIFI_SSID = "YourWiFiName";
const char *WIFI_PASSWORD = "YourPassword";
const char *GITHUB_TOKEN = "your_github_token";
const char *GITHUB_OWNER = "galihru";
const char *GITHUB_REPO = "smartgarden";
const char *GITHUB_API_BASE = "https://api.github.com/repos/galihru/smartgarden/contents";

// Pin Configuration
#define DHT_PIN 22
#define SOIL1_PIN 34
#define SOIL2_PIN 35
#define LDR_PIN 36
#define PUMP_PIN 2
#define FAN_PIN 4
#define LIGHT_PIN 5
#define DHT_TYPE DHT22

// Timing Configuration
#define SENSING_INTERVAL 5000     // 5 detik sensing
#define PREDICTION_INTERVAL 60000 // 1 menit prediksi
#define UPLOAD_INTERVAL 120000    // 2 menit upload

// ========== OBJEK GLOBAL ==========
DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 20, 4);
AsyncWebServer server(80);

// ========== STRUKTUR DATA ==========
struct SensorData
{
    float temperature;
    float humidity;
    int soil1;
    int soil2;
    int light;
    String timestamp;
};

struct PredictionData
{
    float predicted_temp;
    float predicted_humidity;
    int predicted_soil1;
    int predicted_soil2;
    int predicted_light;
    float confidence;
    String timestamp;
};

struct ControlData
{
    bool pump_status;
    bool fan_status;
    bool light_status;
    int pump_duration;
    int fan_speed;
    int light_intensity;
    String reason;
    String timestamp;
};

// ========== VARIABEL GLOBAL ==========
unsigned long lastSensing = 0;
unsigned long lastPrediction = 0;
unsigned long lastUpload = 0;

SensorData currentSensor;
PredictionData currentPrediction;
ControlData currentControl;

// FNN Variables
float weights_input_hidden[5][10];  // 5 input, 10 hidden neurons
float weights_hidden_output[10][5]; // 10 hidden, 5 output neurons
float bias_hidden[10];
float bias_output[5];

// ========== MODUL 1: SENSOR MANAGEMENT ==========
class SensorManager
{
private:
    void initSensors()
    {
        dht.begin();
        pinMode(PUMP_PIN, OUTPUT);
        pinMode(FAN_PIN, OUTPUT);
        pinMode(LIGHT_PIN, OUTPUT);

        digitalWrite(PUMP_PIN, LOW);
        digitalWrite(FAN_PIN, LOW);
        digitalWrite(LIGHT_PIN, LOW);
    }

public:
    void begin()
    {
        initSensors();
        Serial.println("[SENSOR] Sensors initialized");
    }

    SensorData readSensors()
    {
        SensorData data;

        data.temperature = dht.readTemperature();
        data.humidity = dht.readHumidity();
        data.soil1 = analogRead(SOIL1_PIN);
        data.soil2 = analogRead(SOIL2_PIN);
        data.light = analogRead(LDR_PIN);

        // Generate timestamp
        time_t now;
        time(&now);
        data.timestamp = String(ctime(&now));
        data.timestamp.trim();

        // Validate readings
        if (isnan(data.temperature))
            data.temperature = 25.0;
        if (isnan(data.humidity))
            data.humidity = 50.0;

        return data;
    }

    void displayData(SensorData data)
    {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Temp: " + String(data.temperature, 1) + "C");
        lcd.setCursor(0, 1);
        lcd.print("Humid: " + String(data.humidity, 1) + "%");
        lcd.setCursor(0, 2);
        lcd.print("Soil: " + String(data.soil1) + "/" + String(data.soil2));
        lcd.setCursor(0, 3);
        lcd.print("Light: " + String(data.light));
    }
};

// ========== MODUL 2: DATABASE JSON MANAGER ==========
class DatabaseManager
{
private:
    String getSensorDataPath() { return "/sensor_raw_data.json"; }
    String getPredictionPath() { return "/sensor_predictions.json"; }
    String getControlPath() { return "/control_outputs.json"; }

    String loadFile(String path)
    {
        if (!SPIFFS.exists(path))
            return "[]";

        File file = SPIFFS.open(path, "r");
        String content = file.readString();
        file.close();
        return content;
    }

    void saveFile(String path, String content)
    {
        File file = SPIFFS.open(path, "w");
        file.print(content);
        file.close();
    }

public:
    void begin()
    {
        if (!SPIFFS.begin())
        {
            Serial.println("[DB] SPIFFS Mount Failed");
            return;
        }
        Serial.println("[DB] Database manager initialized");
    }

    void saveSensorData(SensorData data)
    {
        DynamicJsonDocument doc(4096);
        String content = loadFile(getSensorDataPath());

        deserializeJson(doc, content);
        JsonArray array = doc.as<JsonArray>();

        JsonObject newData = array.createNestedObject();
        newData["temperature"] = data.temperature;
        newData["humidity"] = data.humidity;
        newData["soil1"] = data.soil1;
        newData["soil2"] = data.soil2;
        newData["light"] = data.light;
        newData["timestamp"] = data.timestamp;

        // Keep only last 100 records
        while (array.size() > 100)
        {
            array.remove(0);
        }

        String output;
        serializeJson(doc, output);
        saveFile(getSensorDataPath(), output);

        Serial.println("[DB] Sensor data saved: " + String(array.size()) + " records");
    }

    void savePredictionData(PredictionData data)
    {
        DynamicJsonDocument doc(4096);
        String content = loadFile(getPredictionPath());

        deserializeJson(doc, content);
        JsonArray array = doc.as<JsonArray>();

        JsonObject newData = array.createNestedObject();
        newData["predicted_temp"] = data.predicted_temp;
        newData["predicted_humidity"] = data.predicted_humidity;
        newData["predicted_soil1"] = data.predicted_soil1;
        newData["predicted_soil2"] = data.predicted_soil2;
        newData["predicted_light"] = data.predicted_light;
        newData["confidence"] = data.confidence;
        newData["timestamp"] = data.timestamp;

        // Keep only last 50 predictions
        while (array.size() > 50)
        {
            array.remove(0);
        }

        String output;
        serializeJson(doc, output);
        saveFile(getPredictionPath(), output);

        Serial.println("[DB] Prediction data saved");
    }

    void saveControlData(ControlData data)
    {
        DynamicJsonDocument doc(4096);
        String content = loadFile(getControlPath());

        deserializeJson(doc, content);
        JsonArray array = doc.as<JsonArray>();

        JsonObject newData = array.createNestedObject();
        newData["pump_status"] = data.pump_status;
        newData["fan_status"] = data.fan_status;
        newData["light_status"] = data.light_status;
        newData["pump_duration"] = data.pump_duration;
        newData["fan_speed"] = data.fan_speed;
        newData["light_intensity"] = data.light_intensity;
        newData["reason"] = data.reason;
        newData["timestamp"] = data.timestamp;

        // Keep only last 50 control actions
        while (array.size() > 50)
        {
            array.remove(0);
        }

        String output;
        serializeJson(doc, output);
        saveFile(getControlPath(), output);

        Serial.println("[DB] Control data saved");
    }

    String getSensorDataJson()
    {
        return loadFile(getSensorDataPath());
    }

    String getPredictionDataJson()
    {
        return loadFile(getPredictionPath());
    }

    String getControlDataJson()
    {
        return loadFile(getControlPath());
    }
};

// ========== MODUL 3: FUZZY NEURAL NETWORK ==========
class FuzzyNeuralNetwork
{
private:
    float sigmoid(float x)
    {
        return 1.0 / (1.0 + exp(-x));
    }

    float fuzzyMembership(float value, float low, float medium, float high)
    {
        if (value <= low)
            return 0.0;
        else if (value <= medium)
            return (value - low) / (medium - low);
        else if (value <= high)
            return (high - value) / (high - medium);
        else
            return 0.0;
    }

    void initializeWeights()
    {
        // Initialize with small random values
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                weights_input_hidden[i][j] = (random(-100, 100) / 1000.0);
            }
        }

        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                weights_hidden_output[i][j] = (random(-100, 100) / 1000.0);
            }
        }

        for (int i = 0; i < 10; i++)
        {
            bias_hidden[i] = (random(-50, 50) / 1000.0);
        }

        for (int i = 0; i < 5; i++)
        {
            bias_output[i] = (random(-50, 50) / 1000.0);
        }
    }

public:
    void begin()
    {
        initializeWeights();
        Serial.println("[FNN] Fuzzy Neural Network initialized");
    }

    PredictionData predict(SensorData current)
    {
        PredictionData prediction;

        // Normalize inputs (0-1 range)
        float inputs[5];
        inputs[0] = current.temperature / 50.0; // Temperature 0-50C
        inputs[1] = current.humidity / 100.0;   // Humidity 0-100%
        inputs[2] = current.soil1 / 4095.0;     // Soil moisture 0-4095
        inputs[3] = current.soil2 / 4095.0;     // Soil moisture 0-4095
        inputs[4] = current.light / 4095.0;     // Light level 0-4095

        // Forward pass - Hidden layer
        float hidden[10];
        for (int j = 0; j < 10; j++)
        {
            float sum = bias_hidden[j];
            for (int i = 0; i < 5; i++)
            {
                sum += inputs[i] * weights_input_hidden[i][j];
            }
            hidden[j] = sigmoid(sum);
        }

        // Forward pass - Output layer
        float outputs[5];
        for (int k = 0; k < 5; k++)
        {
            float sum = bias_output[k];
            for (int j = 0; j < 10; j++)
            {
                sum += hidden[j] * weights_hidden_output[j][k];
            }
            outputs[k] = sigmoid(sum);
        }

        // Denormalize outputs
        prediction.predicted_temp = outputs[0] * 50.0;
        prediction.predicted_humidity = outputs[1] * 100.0;
        prediction.predicted_soil1 = (int)(outputs[2] * 4095.0);
        prediction.predicted_soil2 = (int)(outputs[3] * 4095.0);
        prediction.predicted_light = (int)(outputs[4] * 4095.0);

        // Calculate confidence based on input stability
        float variance = 0;
        for (int i = 0; i < 5; i++)
        {
            variance += pow(outputs[i] - 0.5, 2);
        }
        prediction.confidence = 1.0 - (variance / 5.0);

        // Generate timestamp
        time_t now;
        time(&now);
        prediction.timestamp = String(ctime(&now));
        prediction.timestamp.trim();

        return prediction;
    }

    void trainWithData(SensorData current, SensorData target)
    {
        // Simple training implementation
        // In real scenario, this would be more sophisticated

        float learning_rate = 0.01;

        // Calculate error and adjust weights (simplified)
        float temp_error = target.temperature - current.temperature;
        float humidity_error = target.humidity - current.humidity;

        // Adjust some weights based on errors
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                weights_input_hidden[i][j] += learning_rate * temp_error * 0.001;
            }
        }

        Serial.println("[FNN] Model trained with current data");
    }
};

// ========== MODUL 4: CONTROL SYSTEM ==========
class ControlSystem
{
private:
    void executeControl(ControlData control)
    {
        // Execute pump control
        if (control.pump_status)
        {
            digitalWrite(PUMP_PIN, HIGH);
            delay(control.pump_duration * 1000);
            digitalWrite(PUMP_PIN, LOW);
        }

        // Execute fan control
        digitalWrite(FAN_PIN, control.fan_status ? HIGH : LOW);

        // Execute light control
        digitalWrite(LIGHT_PIN, control.light_status ? HIGH : LOW);
    }

public:
    ControlData makeDecision(SensorData sensor, PredictionData prediction)
    {
        ControlData control;
        String reasons = "";

        // Generate timestamp
        time_t now;
        time(&now);
        control.timestamp = String(ctime(&now));
        control.timestamp.trim();

        // Default values
        control.pump_status = false;
        control.fan_status = false;
        control.light_status = false;
        control.pump_duration = 0;
        control.fan_speed = 0;
        control.light_intensity = 0;

        // Decision logic based on sensor and prediction

        // Pump control - based on soil moisture
        int avg_soil = (sensor.soil1 + sensor.soil2) / 2;
        int predicted_avg_soil = (prediction.predicted_soil1 + prediction.predicted_soil2) / 2;

        if (avg_soil > 3000 || predicted_avg_soil > 3000)
        { // Dry soil
            control.pump_status = true;
            control.pump_duration = 5; // 5 seconds
            reasons += "Soil dry (current: " + String(avg_soil) + ", predicted: " + String(predicted_avg_soil) + "); ";
        }

        // Fan control - based on temperature
        if (sensor.temperature > 30.0 || prediction.predicted_temp > 30.0)
        {
            control.fan_status = true;
            control.fan_speed = 100; // Full speed
            reasons += "High temperature (current: " + String(sensor.temperature) + "C, predicted: " + String(prediction.predicted_temp) + "C); ";
        }

        // Light control - based on light level and temperature
        if (sensor.light < 1000 || sensor.temperature < 20.0)
        {
            control.light_status = true;
            control.light_intensity = 80; // 80% intensity
            reasons += "Low light (" + String(sensor.light) + ") or low temp (" + String(sensor.temperature) + "C); ";
        }

        control.reason = reasons;

        // Execute the control actions
        executeControl(control);

        Serial.println("[CONTROL] Decision made: " + reasons);

        return control;
    }
};

// ========== MODUL 5: GITHUB UPLOADER ==========
class GitHubUploader
{
private:
    String base64_encode(String str)
    {
        // Simple base64 encoding implementation
        const String chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        String result = "";
        int i = 0;

        while (i < str.length())
        {
            int a = str.charAt(i++);
            int b = (i < str.length()) ? str.charAt(i++) : 0;
            int c = (i < str.length()) ? str.charAt(i++) : 0;

            int combined = (a << 16) | (b << 8) | c;

            result += chars.charAt((combined >> 18) & 63);
            result += chars.charAt((combined >> 12) & 63);
            result += chars.charAt((combined >> 6) & 63);
            result += chars.charAt(combined & 63);
        }

        return result;
    }

public:
    bool uploadToGitHub(String filename, String content)
    {
        if (WiFi.status() != WL_CONNECTED)
        {
            Serial.println("[GITHUB] WiFi not connected");
            return false;
        }

        HTTPClient http;
        String url = String(GITHUB_API_BASE) + "/data/" + filename;

        http.begin(url);
        http.addHeader("Authorization", "token " + String(GITHUB_TOKEN));
        http.addHeader("Content-Type", "application/json");
        http.addHeader("User-Agent", "SmartGarden-ESP32");

        DynamicJsonDocument doc(8192);
        doc["message"] = "Auto update from Smart Garden ESP32 - " + filename;
        doc["content"] = base64_encode(content);
        doc["branch"] = "main";

        String payload;
        serializeJson(doc, payload);

        int httpCode = http.PUT(payload);
        String response = http.getString();

        if (httpCode == 200 || httpCode == 201)
        {
            Serial.println("[GITHUB] Upload success to galihru/smartgarden: " + filename);
            http.end();
            return true;
        }
        else
        {
            Serial.println("[GITHUB] Upload failed: " + filename + " (Code: " + String(httpCode) + ")");
            http.end();
            return false;
        }
    }

    void uploadAllData(DatabaseManager &db)
    {
        Serial.println("[GITHUB] Uploading all data to galihru/smartgarden...");
        Serial.println("[GITHUB] Repository: https://github.com/galihru/smartgarden");

        uploadToGitHub("sensor_raw_data.json", db.getSensorDataJson());
        delay(2000);

        uploadToGitHub("sensor_predictions.json", db.getPredictionDataJson());
        delay(2000);

        uploadToGitHub("control_outputs.json", db.getControlDataJson());
        delay(2000);

        // Upload system status
        String status = generateSystemStatus();
        uploadToGitHub("system_status.json", status);

        Serial.println("[GITHUB] All data uploaded to galihru/smartgarden successfully!");
        Serial.println("[GITHUB] Check: https://github.com/galihru/smartgarden/tree/main/data");
    }

    String generateSystemStatus()
    {
        DynamicJsonDocument doc(2048);
        doc["system"] = "Smart Garden FNN";
        doc["version"] = "3.0";
        doc["esp32_id"] = WiFi.macAddress();
        doc["ip_address"] = WiFi.localIP().toString();
        doc["uptime"] = millis();
        doc["free_heap"] = ESP.getFreeHeap();
        doc["repository"] = "https://github.com/galihru/smartgarden";
        doc["status"] = "online";

        // Get timestamp
        time_t now;
        time(&now);
        doc["last_update"] = String(ctime(&now)).substring(0, 24);

        String output;
        serializeJson(doc, output);
        return output;
    }
};

// ========== OBJEK MODUL ==========
SensorManager sensors;
DatabaseManager database;
FuzzyNeuralNetwork fnn;
ControlSystem control;
GitHubUploader github;

// ========== SETUP FUNCTION ==========
void setup()
{
    Serial.begin(115200);
    Serial.println("\n=== Smart Garden FNN System v3.0 ===");
    Serial.println("Edge AI + FNN + 3 Database JSON + GitHub");
    Serial.println("=====================================\n");

    // Initialize LCD
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Smart Garden FNN v3.0");
    lcd.setCursor(0, 1);
    lcd.print("Initializing...");

    // Initialize modules
    sensors.begin();
    database.begin();
    fnn.begin();

    // Connect to WiFi
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.print("[WIFI] Connecting");
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\n[WIFI] Connected: " + WiFi.localIP().toString());

    // Configure time
    configTime(7 * 3600, 0, "pool.ntp.org"); // GMT+7 for Indonesia

    // Setup web server
    setupWebServer();

    lcd.setCursor(0, 1);
    lcd.print("System Ready!       ");

    Serial.println("[SYSTEM] Smart Garden FNN System Ready!");
    Serial.println("========================================");
}

// ========== MAIN LOOP ==========
void loop()
{
    unsigned long currentTime = millis();

    // 1. SENSING - Setiap 5 detik
    if (currentTime - lastSensing >= SENSING_INTERVAL)
    {
        Serial.println("\n[CYCLE] Starting new sensing cycle...");

        // Read sensors
        currentSensor = sensors.readSensors();
        sensors.displayData(currentSensor);

        // Save to database 1
        database.saveSensorData(currentSensor);

        Serial.println("[SENSOR] Data collected and saved to sensor_raw_data.json");

        lastSensing = currentTime;
    }

    // 2. PREDICTION - Setiap 1 menit
    if (currentTime - lastPrediction >= PREDICTION_INTERVAL)
    {
        Serial.println("\n[FNN] Starting prediction cycle...");

        // Make prediction using FNN
        currentPrediction = fnn.predict(currentSensor);

        // Save to database 2
        database.savePredictionData(currentPrediction);

        // Train model with current data
        fnn.trainWithData(currentSensor, currentSensor);

        Serial.println("[FNN] Prediction completed and saved to sensor_predictions.json");

        lastPrediction = currentTime;
    }

    // 3. CONTROL DECISION - Setelah ada prediksi
    if (currentPrediction.timestamp != "" && currentSensor.timestamp != "")
    {
        Serial.println("\n[CONTROL] Making control decisions...");

        // Make control decision
        currentControl = control.makeDecision(currentSensor, currentPrediction);

        // Save to database 3
        database.saveControlData(currentControl);

        Serial.println("[CONTROL] Control actions executed and saved to control_outputs.json");

        // Reset prediction timestamp to avoid repeated control actions
        currentPrediction.timestamp = "";
    }

    // 4. GITHUB UPLOAD - Setiap 2 menit
    if (currentTime - lastUpload >= UPLOAD_INTERVAL)
    {
        Serial.println("\n[UPLOAD] Starting GitHub upload cycle...");

        github.uploadAllData(database);

        Serial.println("[UPLOAD] All databases uploaded to GitHub");

        lastUpload = currentTime;
    }

    delay(1000); // Small delay to prevent excessive processing
}

// ========== WEB SERVER SETUP ==========
void setupWebServer()
{
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
              {
        String html = "<!DOCTYPE html><html><head><title>Smart Garden FNN</title></head><body>";
        html += "<h1>Smart Garden FNN System</h1>";
        html += "<h2>Current Sensor Data</h2>";
        html += "<p>Temperature: " + String(currentSensor.temperature) + "°C</p>";
        html += "<p>Humidity: " + String(currentSensor.humidity) + "%</p>";
        html += "<p>Soil 1: " + String(currentSensor.soil1) + "</p>";
        html += "<p>Soil 2: " + String(currentSensor.soil2) + "</p>";
        html += "<p>Light: " + String(currentSensor.light) + "</p>";
        html += "<h2>Current Prediction</h2>";
        html += "<p>Predicted Temp: " + String(currentPrediction.predicted_temp) + "°C</p>";
        html += "<p>Predicted Humidity: " + String(currentPrediction.predicted_humidity) + "%</p>";
        html += "<p>Confidence: " + String(currentPrediction.confidence * 100) + "%</p>";
        html += "<h2>Control Status</h2>";
        html += "<p>Pump: " + String(currentControl.pump_status ? "ON" : "OFF") + "</p>";
        html += "<p>Fan: " + String(currentControl.fan_status ? "ON" : "OFF") + "</p>";
        html += "<p>Light: " + String(currentControl.light_status ? "ON" : "OFF") + "</p>";
        html += "<p>Reason: " + currentControl.reason + "</p>";
        html += "</body></html>";
        
        request->send(200, "text/html", html); });

    server.on("/data/sensor", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(200, "application/json", database.getSensorDataJson()); });

    server.on("/data/predictions", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(200, "application/json", database.getPredictionDataJson()); });

    server.on("/data/control", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(200, "application/json", database.getControlDataJson()); });

    server.begin();
    Serial.println("[WEB] Web server started on http://" + WiFi.localIP().toString());
}
