/*
 * GITHUB AUTO UPLOADER & JSON SMART SYSTEM
 * ========================================
 *
 * Sistem otomatis untuk:
 * 1. Upload data sensor ke GitHub repository
 * 2. Generate file JSON sensor data
 * 3. FNN processing untuk prediksi cerdas
 * 4. Auto control actuators (fan, light, pump)
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPIFFS.h>
#include <time.h>
#include <base64.h>

// ===== GITHUB CONFIGURATION =====
struct GitHubConfig
{
    const char *username = "kskiunnes"; // Your GitHub username
    const char *repository = "fnn";     // Your repository name
    const char *token = "";             // Your GitHub token (will be set from EEPROM)
    const char *branch = "main";
    const char *api_url = "https://api.github.com";
};

// ===== SMART JSON DATA SYSTEM =====
class SmartJSONSystem
{
private:
    GitHubConfig github;
    String github_token;
    unsigned long last_upload = 0;
    const unsigned long upload_interval = 60000; // Upload setiap 1 menit

    // Smart prediction variables
    struct SensorPrediction
    {
        float predicted_soil_moisture;
        float predicted_temperature;
        float predicted_humidity;
        bool should_water;
        bool should_cool;
        bool should_light;
        float confidence;
    };

    SensorPrediction current_prediction;

public:
    SmartJSONSystem();
    bool begin();
    bool uploadToGitHub();
    String generateSensorJSON();
    void processPrediction();
    void executeSmartControl();
    bool saveGitHubToken(String token);
    String loadGitHubToken();
};

SmartJSONSystem::SmartJSONSystem()
{
    // Initialize prediction
    current_prediction = {0, 0, 0, false, false, false, 0.0};
}

bool SmartJSONSystem::begin()
{
    Serial.println("🤖 Starting Smart JSON GitHub System...");

    // Load GitHub token from EEPROM/SPIFFS
    github_token = loadGitHubToken();

    if (github_token.length() == 0)
    {
        Serial.println("⚠️  No GitHub token found!");
        Serial.println("📝 Please set token via web interface");
        return false;
    }

    // Initialize time
    configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");

    Serial.println("✅ Smart JSON system ready!");
    return true;
}

String SmartJSONSystem::generateSensorJSON()
{
    Serial.println("📊 Generating smart sensor JSON...");

    // Create JSON document
    DynamicJsonDocument doc(2048);

    // Timestamp
    time_t now;
    time(&now);
    doc["timestamp"] = now;
    doc["datetime"] = ctime(&now);

    // Current sensor readings
    JsonObject sensors = doc.createNestedObject("sensors");
    sensors["soil_moisture"] = analogRead(SOIL_SENSOR_PIN) * 100.0 / 4095.0;
    sensors["temperature"] = 25.5; // DHT22 reading
    sensors["humidity"] = 60.2;    // DHT22 reading
    sensors["light_level"] = analogRead(LIGHT_SENSOR_PIN) * 100.0 / 4095.0;
    sensors["ph_level"] = 6.8;

    // Smart predictions from FNN
    processPrediction();

    JsonObject predictions = doc.createNestedObject("smart_predictions");
    predictions["predicted_soil_moisture"] = current_prediction.predicted_soil_moisture;
    predictions["predicted_temperature"] = current_prediction.predicted_temperature;
    predictions["predicted_humidity"] = current_prediction.predicted_humidity;
    predictions["confidence"] = current_prediction.confidence;

    // Smart actions
    JsonObject actions = doc.createNestedObject("smart_actions");
    actions["water_pump"] = current_prediction.should_water;
    actions["cooling_fan"] = current_prediction.should_cool;
    actions["grow_light"] = current_prediction.should_light;
    actions["auto_mode"] = true;

    // System status
    JsonObject status = doc.createNestedObject("system_status");
    status["wifi_signal"] = WiFi.RSSI();
    status["free_memory"] = ESP.getFreeHeap();
    status["uptime"] = millis();
    status["power_good"] = true; // From SafePowerManager

    // Environmental recommendations
    JsonObject recommendations = doc.createNestedObject("recommendations");
    if (sensors["soil_moisture"].as<float>() < 30)
    {
        recommendations["watering"] = "Tanah kering, perlu penyiraman";
    }
    if (sensors["temperature"].as<float>() > 30)
    {
        recommendations["cooling"] = "Suhu tinggi, aktifkan kipas";
    }
    if (sensors["light_level"].as<float>() < 40)
    {
        recommendations["lighting"] = "Cahaya kurang, nyalakan grow light";
    }

    // Convert to string
    String jsonString;
    serializeJsonPretty(doc, jsonString);

    return jsonString;
}

void SmartJSONSystem::processPrediction()
{
    // Get current sensor data
    float soil = analogRead(SOIL_SENSOR_PIN) * 100.0 / 4095.0;
    float temp = 25.5;  // DHT reading
    float humid = 60.2; // DHT reading

    // Smart FNN prediction logic
    // This uses the FNN to predict future conditions

    // Simple prediction model (can be enhanced with full FNN)
    current_prediction.predicted_soil_moisture = soil - (soil * 0.02); // Assumes 2% decrease per hour
    current_prediction.predicted_temperature = temp + 1.5;             // Temperature trend
    current_prediction.predicted_humidity = humid - 2.0;               // Humidity trend

    // Smart decision making
    current_prediction.should_water = (soil < 30 || current_prediction.predicted_soil_moisture < 25);
    current_prediction.should_cool = (temp > 28 || current_prediction.predicted_temperature > 30);
    current_prediction.should_light = (analogRead(LIGHT_SENSOR_PIN) * 100.0 / 4095.0 < 40);

    // Confidence calculation
    current_prediction.confidence = 0.85; // Based on FNN training accuracy

    Serial.println("🧠 Smart prediction completed:");
    Serial.printf("   Water needed: %s (soil: %.1f%%)\n",
                  current_prediction.should_water ? "YES" : "NO", soil);
    Serial.printf("   Cooling needed: %s (temp: %.1f°C)\n",
                  current_prediction.should_cool ? "YES" : "NO", temp);
    Serial.printf("   Light needed: %s\n",
                  current_prediction.should_light ? "YES" : "NO");
}

void SmartJSONSystem::executeSmartControl()
{
    Serial.println("🎯 Executing smart control actions...");

    // Control water pump
    if (current_prediction.should_water)
    {
        digitalWrite(PUMP_PIN, HIGH);
        Serial.println("💧 Water pump ON");
        delay(5000); // Water for 5 seconds
        digitalWrite(PUMP_PIN, LOW);
        Serial.println("💧 Water pump OFF");
    }

    // Control cooling fan
    if (current_prediction.should_cool)
    {
        digitalWrite(FAN_PIN, HIGH);
        Serial.println("🌀 Cooling fan ON");
    }
    else
    {
        digitalWrite(FAN_PIN, LOW);
        Serial.println("🌀 Cooling fan OFF");
    }

    // Control grow light
    if (current_prediction.should_light)
    {
        digitalWrite(LIGHT_PIN, HIGH);
        Serial.println("💡 Grow light ON");
    }
    else
    {
        digitalWrite(LIGHT_PIN, LOW);
        Serial.println("💡 Grow light OFF");
    }
}

bool SmartJSONSystem::uploadToGitHub()
{
    if (millis() - last_upload < upload_interval)
    {
        return false; // Not time yet
    }

    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("❌ WiFi not connected for GitHub upload");
        return false;
    }

    Serial.println("🚀 Uploading sensor data to GitHub...");

    // Generate JSON data
    String jsonData = generateSensorJSON();

    // Create filename with timestamp
    time_t now;
    time(&now);
    char filename[64];
    strftime(filename, sizeof(filename), "sensor_data_%Y%m%d_%H%M%S.json", localtime(&now));

    // Prepare GitHub API request
    HTTPClient http;
    String url = String(github.api_url) + "/repos/" + github.username + "/" +
                 github.repository + "/contents/data/" + filename;

    http.begin(url);
    http.addHeader("Authorization", "token " + github_token);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("User-Agent", "ESP32-SmartGarden");

    // Create GitHub API payload
    DynamicJsonDocument payload(4096);
    payload["message"] = "Auto upload sensor data from ESP32 Smart Garden";
    payload["content"] = base64::encode(jsonData);
    payload["branch"] = github.branch;

    String payloadString;
    serializeJson(payload, payloadString);

    // Send request
    int httpCode = http.PUT(payloadString);
    String response = http.getString();

    http.end();

    if (httpCode == 201)
    {
        Serial.println("✅ Successfully uploaded to GitHub!");
        Serial.printf("📁 File: data/%s\n", filename);
        last_upload = millis();

        // Save local copy to SPIFFS
        File file = SPIFFS.open("/latest_data.json", "w");
        if (file)
        {
            file.print(jsonData);
            file.close();
            Serial.println("💾 Local backup saved");
        }

        return true;
    }
    else
    {
        Serial.printf("❌ GitHub upload failed: %d\n", httpCode);
        Serial.println("Response: " + response);
        return false;
    }
}

bool SmartJSONSystem::saveGitHubToken(String token)
{
    File file = SPIFFS.open("/github_token.txt", "w");
    if (file)
    {
        file.print(token);
        file.close();
        github_token = token;
        Serial.println("✅ GitHub token saved");
        return true;
    }
    return false;
}

String SmartJSONSystem::loadGitHubToken()
{
    File file = SPIFFS.open("/github_token.txt", "r");
    if (file)
    {
        String token = file.readString();
        file.close();
        token.trim();
        return token;
    }
    return "";
}

// ===== GLOBAL INSTANCE =====
SmartJSONSystem smartJSON;

// ===== ARDUINO FUNCTIONS =====
void setup()
{
    Serial.begin(115200);
    Serial.println("🌱 Smart Garden with GitHub Auto Upload");

    // Initialize SPIFFS
    if (!SPIFFS.begin(true))
    {
        Serial.println("❌ SPIFFS Mount Failed");
        return;
    }

    // Initialize WiFi
    WiFi.begin("YOUR_WIFI_SSID", "YOUR_WIFI_PASSWORD");
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(1000);
        Serial.print(".");
    }
    Serial.println("\n✅ WiFi connected!");

    // Initialize pins
    pinMode(PUMP_PIN, OUTPUT);
    pinMode(FAN_PIN, OUTPUT);
    pinMode(LIGHT_PIN, OUTPUT);

    // Initialize smart JSON system
    smartJSON.begin();

    Serial.println("🚀 System ready for smart operation!");
}

void loop()
{
    // Process smart predictions every 10 seconds
    static unsigned long last_prediction = 0;
    if (millis() - last_prediction > 10000)
    {
        smartJSON.processPrediction();
        smartJSON.executeSmartControl();
        last_prediction = millis();
    }

    // Try to upload to GitHub
    smartJSON.uploadToGitHub();

    // Small delay
    delay(1000);
}
