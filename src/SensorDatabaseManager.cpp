/*
 * Local Database Manager Implementation
 * Autonomous data collection and training system
 * No external APIs - completely self-contained
 */

#include "SmartGarden.h"

// ===== SENSOR DATABASE MANAGER IMPLEMENTATION =====

class SensorDataManager
{
private:
    struct SensorRecord
    {
        unsigned long timestamp;
        float temperature;
        float humidity;
        float soil_moisture[3];
        float light_level;
        float ph_level;
        float ec_level;
        float air_quality;
        float co2_level;
        uint8_t pump_state;
        uint8_t light_state;
        uint8_t fan_state;
        uint8_t fertilizer_state;
        float prediction_accuracy;
    };

    std::vector<SensorRecord> sensor_database;
    unsigned long last_record_time;
    unsigned long last_save_time;
    size_t max_records;
    String json_filename;
    bool database_dirty;

public:
    SensorDataManager();
    ~SensorDataManager();

    // Core database functions
    void recordSensorData(const AdvancedSensorData &sensor_data,
                          uint8_t pump, uint8_t light, uint8_t fan, uint8_t fertilizer);
    void saveToJSON();
    bool loadFromJSON();
    void cleanOldData();

    // Training data preparation
    std::vector<std::vector<float>> getTrainingInputs(size_t count);
    std::vector<std::vector<float>> getTrainingTargets(size_t count);
    void generateTrainingData(std::vector<std::vector<float>> &inputs,
                              std::vector<std::vector<float>> &targets);

    // Analytics and statistics
    float calculateSensorAccuracy(int sensor_index);
    std::vector<float> getPredictionTrends(int hours);
    size_t getDatabaseSize() { return sensor_database.size(); }

    // Real-time learning
    void updatePredictionAccuracy(const std::vector<float> &predicted,
                                  const std::vector<float> &actual);
    bool shouldRetrain();

    // Data export
    void exportTrainingSet(const String &filename);
    void exportStatistics();
};

SensorDataManager::SensorDataManager()
    : max_records(MAX_DATABASE_RECORDS),
      json_filename(JSON_DATABASE_FILE),
      last_record_time(0),
      last_save_time(0),
      database_dirty(false)
{

    sensor_database.reserve(max_records);

    // Load existing database
    if (!loadFromJSON())
    {
        Serial.println("📊 Starting with empty database - will learn from scratch");
    }
    else
    {
        Serial.println("📊 Loaded " + String(sensor_database.size()) + " records from database");
    }
}

void SensorDataManager::recordSensorData(const AdvancedSensorData &sensor_data,
                                         uint8_t pump, uint8_t light, uint8_t fan, uint8_t fertilizer)
{

    unsigned long current_time = millis();

    // Record every second, but only if enough time has passed
    if (current_time - last_record_time < SENSOR_READ_INTERVAL)
    {
        return;
    }

    SensorRecord record;
    record.timestamp = current_time;
    record.temperature = sensor_data.temperature;
    record.humidity = sensor_data.humidity;
    record.soil_moisture[0] = sensor_data.soilMoisture;
    record.soil_moisture[1] = sensor_data.soilMoisture2;
    record.soil_moisture[2] = sensor_data.soilMoisture3;
    record.light_level = sensor_data.lightLevel;
    record.ph_level = sensor_data.soilPH;
    record.ec_level = sensor_data.soilEC;
    record.air_quality = sensor_data.airQuality;
    record.co2_level = sensor_data.co2Level;
    record.pump_state = pump;
    record.light_state = light;
    record.fan_state = fan;
    record.fertilizer_state = fertilizer;
    record.prediction_accuracy = 0.0; // Will be updated later

    // Add to database
    sensor_database.push_back(record);
    database_dirty = true;
    last_record_time = current_time;

    // Maintain maximum size
    if (sensor_database.size() > max_records)
    {
        cleanOldData();
    }

    // Periodic save to prevent data loss
    if (current_time - last_save_time > DATABASE_SAVE_INTERVAL)
    {
        saveToJSON();
        last_save_time = current_time;
    }

    // Debug output every 100 records
    if (sensor_database.size() % 100 == 0)
    {
        Serial.println("📊 Database: " + String(sensor_database.size()) + " records stored");
    }
}

void SensorDataManager::saveToJSON()
{
    if (!database_dirty || sensor_database.empty())
        return;

    Serial.println("💾 Saving database to JSON...");

    DynamicJsonDocument doc(JSON_DOC_SIZE);
    JsonArray data_array = doc.createNestedArray("sensor_data");

    // Save only recent data to manage memory
    size_t start_index = (sensor_database.size() > 1000) ? sensor_database.size() - 1000 : 0;

    for (size_t i = start_index; i < sensor_database.size(); i++)
    {
        JsonObject record = data_array.createNestedObject();

        record["timestamp"] = sensor_database[i].timestamp;
        record["temperature"] = sensor_database[i].temperature;
        record["humidity"] = sensor_database[i].humidity;

        JsonArray soil_array = record.createNestedArray("soil_moisture");
        for (int j = 0; j < 3; j++)
        {
            soil_array.add(sensor_database[i].soil_moisture[j]);
        }

        record["light_level"] = sensor_database[i].light_level;
        record["ph_level"] = sensor_database[i].ph_level;
        record["ec_level"] = sensor_database[i].ec_level;
        record["air_quality"] = sensor_database[i].air_quality;
        record["co2_level"] = sensor_database[i].co2_level;
        record["pump_state"] = sensor_database[i].pump_state;
        record["light_state"] = sensor_database[i].light_state;
        record["fan_state"] = sensor_database[i].fan_state;
        record["fertilizer_state"] = sensor_database[i].fertilizer_state;
        record["prediction_accuracy"] = sensor_database[i].prediction_accuracy;
    }

    // Add metadata
    JsonObject metadata = doc.createNestedObject("metadata");
    metadata["total_records"] = sensor_database.size();
    metadata["last_update"] = millis();
    metadata["version"] = "2.0";

    // Save to SPIFFS
    File file = SPIFFS.open(json_filename, FILE_WRITE);
    if (file)
    {
        serializeJson(doc, file);
        file.close();
        database_dirty = false;
        Serial.println("✅ Database saved successfully");
    }
    else
    {
        Serial.println("❌ Failed to save database");
    }
}

bool SensorDataManager::loadFromJSON()
{
    if (!SPIFFS.exists(json_filename))
    {
        return false;
    }

    File file = SPIFFS.open(json_filename, FILE_READ);
    if (!file)
    {
        return false;
    }

    DynamicJsonDocument doc(JSON_DOC_SIZE);
    DeserializationError error = deserializeJson(doc, file);
    file.close();

    if (error)
    {
        Serial.println("❌ JSON parsing error: " + String(error.c_str()));
        return false;
    }

    sensor_database.clear();
    JsonArray data_array = doc["sensor_data"];

    for (JsonObject record : data_array)
    {
        SensorRecord sensor_record;

        sensor_record.timestamp = record["timestamp"];
        sensor_record.temperature = record["temperature"];
        sensor_record.humidity = record["humidity"];

        JsonArray soil_array = record["soil_moisture"];
        for (int j = 0; j < 3 && j < soil_array.size(); j++)
        {
            sensor_record.soil_moisture[j] = soil_array[j];
        }

        sensor_record.light_level = record["light_level"];
        sensor_record.ph_level = record["ph_level"];
        sensor_record.ec_level = record["ec_level"];
        sensor_record.air_quality = record["air_quality"];
        sensor_record.co2_level = record["co2_level"];
        sensor_record.pump_state = record["pump_state"];
        sensor_record.light_state = record["light_state"];
        sensor_record.fan_state = record["fan_state"];
        sensor_record.fertilizer_state = record["fertilizer_state"];
        sensor_record.prediction_accuracy = record["prediction_accuracy"];

        sensor_database.push_back(sensor_record);
    }

    return true;
}

void SensorDataManager::generateTrainingData(std::vector<std::vector<float>> &inputs,
                                             std::vector<std::vector<float>> &targets)
{

    inputs.clear();
    targets.clear();

    if (sensor_database.size() < 100)
    {
        Serial.println("⚠️  Not enough data for training (need 100+ records)");
        return;
    }

    // Use historical data for training
    for (size_t i = 10; i < sensor_database.size(); i++)
    {
        const SensorRecord &current = sensor_database[i];
        const SensorRecord &previous = sensor_database[i - 1];

        // Input: current sensor readings + previous actuator states
        std::vector<float> input = {
            current.temperature,
            current.humidity,
            (current.soil_moisture[0] + current.soil_moisture[1] + current.soil_moisture[2]) / 3.0,
            current.light_level,
            current.ph_level,
            current.ec_level,
            current.air_quality,
            current.co2_level};

        // Target: what the system actually did (supervised learning)
        std::vector<float> target = {
            float(current.pump_state) / 255.0, // Normalize to 0-1
            float(current.light_state) / 255.0,
            float(current.fan_state) / 255.0,
            float(current.fertilizer_state) / 255.0};

        inputs.push_back(input);
        targets.push_back(target);
    }

    Serial.println("📊 Generated " + String(inputs.size()) + " training samples from database");
}

bool SensorDataManager::shouldRetrain()
{
    // Retrain every 10 minutes if we have enough data
    static unsigned long last_training_time = 0;
    unsigned long current_time = millis();

    if (current_time - last_training_time > TRAINING_INTERVAL &&
        sensor_database.size() > TRAINING_DATA_SIZE / 2)
    {
        last_training_time = current_time;
        return true;
    }

    return false;
}

void SensorDataManager::updatePredictionAccuracy(const std::vector<float> &predicted,
                                                 const std::vector<float> &actual)
{
    if (sensor_database.empty())
        return;

    // Calculate RMSE between predicted and actual
    float total_error = 0.0;
    for (size_t i = 0; i < predicted.size() && i < actual.size(); i++)
    {
        float error = predicted[i] - actual[i];
        total_error += error * error;
    }

    float rmse = sqrt(total_error / predicted.size());
    float accuracy = max(0.0, 1.0 - rmse); // Convert to accuracy percentage

    // Update the most recent record
    sensor_database.back().prediction_accuracy = accuracy;
    database_dirty = true;
}

// ===== AUTONOMOUS LEARNING SYSTEM =====

class AutonomousLearningSystem
{
private:
    SensorDataManager *database_manager;
    FuzzyNeuralNetwork *fnn_controller;
    bool is_training;
    float current_accuracy;
    unsigned long last_training_time;

public:
    AutonomousLearningSystem(SensorDataManager *db, FuzzyNeuralNetwork *fnn);

    void processRealtimeLearning();
    bool performPeriodicTraining();
    void adaptToEnvironmentalChanges();
    float getCurrentAccuracy() { return current_accuracy; }
    bool isCurrentlyTraining() { return is_training; }
};

AutonomousLearningSystem::AutonomousLearningSystem(SensorDataManager *db, FuzzyNeuralNetwork *fnn)
    : database_manager(db), fnn_controller(fnn), is_training(false),
      current_accuracy(0.0), last_training_time(0)
{
}

bool AutonomousLearningSystem::performPeriodicTraining()
{
    if (!database_manager->shouldRetrain() || is_training)
    {
        return false;
    }

    is_training = true;
    Serial.println("🎓 Starting autonomous training cycle...");

    // Generate training data from our database
    std::vector<std::vector<float>> training_inputs;
    std::vector<std::vector<float>> training_targets;

    database_manager->generateTrainingData(training_inputs, training_targets);

    if (training_inputs.size() < 50)
    {
        Serial.println("⚠️  Insufficient training data, skipping this cycle");
        is_training = false;
        return false;
    }

    // Train the FNN with our collected data
    bool training_success = fnn_controller->trainNetwork(training_inputs, training_targets);

    if (training_success)
    {
        current_accuracy = fnn_controller->getTrainingAccuracy();
        Serial.println("✅ Training completed - Accuracy: " + String(current_accuracy * 100, 1) + "%");

        // Save the trained model
        fnn_controller->saveModel(MODEL_WEIGHTS_FILE);
    }
    else
    {
        Serial.println("⚠️  Training did not converge, using previous model");
    }

    is_training = false;
    last_training_time = millis();

    return training_success;
}

void AutonomousLearningSystem::adaptToEnvironmentalChanges()
{
    // Monitor for significant environmental changes and adapt accordingly
    static float previous_temp = 0, previous_humidity = 0;
    static unsigned long last_adaptation_check = 0;

    if (millis() - last_adaptation_check > 60000)
    { // Check every minute
        // Get recent sensor averages
        // Implementation would analyze trends and adjust parameters
        last_adaptation_check = millis();
    }
}

#endif // SENSOR_DATABASE_MANAGER_H
