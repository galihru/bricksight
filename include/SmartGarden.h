#ifndef SMARTGARDEN_H
#define SMARTGARDEN_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <SPIFFS.h>
#include <FS.h>
#include <time.h>
#include <math.h>
#include <vector>
#include <memory>

// Pin Definitions - Corrected for ESP32
#define DHT_PIN 4
#define DHT_TYPE DHT22
#define SOIL_MOISTURE_PIN_1 36 // ADC1_CH0
#define SOIL_MOISTURE_PIN_2 39 // ADC1_CH3
#define SOIL_MOISTURE_PIN_3 34 // ADC1_CH6
#define LDR_PIN 35             // ADC1_CH7
#define PH_SENSOR_PIN 32       // ADC1_CH4
#define EC_SENSOR_PIN 33       // ADC1_CH5
#define AIR_QUALITY_PIN 25     // ADC2_CH8
#define CO2_SENSOR_PIN 26      // ADC2_CH9

// Actuator Pins
#define WATER_PUMP_PIN 5
#define LED_GROW_PIN 18
#define FAN_PIN 19
#define FERTILIZER_PUMP_PIN 21
#define RELAY_1_PIN 22
#define RELAY_2_PIN 23
#define BUZZER_PIN 27

// I2C Pins
#define SDA_PIN 21
#define SCL_PIN 22
#define LCD_ADDRESS 0x27
#define LCD_COLS 20
#define LCD_ROWS 4

// Database and Learning Constants
#define SENSOR_READ_INTERVAL 1000     // 1 second sensor reading
#define DATABASE_SAVE_INTERVAL 300000 // 5 minutes database save
#define TRAINING_INTERVAL 600000      // 10 minutes training cycle
#define MAX_DATABASE_RECORDS 8640     // 24 hours of data (1 per 10s)
#define TRAINING_DATA_SIZE 1000       // Training samples
#define JSON_DATABASE_FILE "/sensor_data.json"
#define MODEL_WEIGHTS_FILE "/fnn_model.dat"

// Fuzzy Neural Network Constants
#define FNN_INPUT_NODES 8       // All sensor inputs
#define FNN_HIDDEN_NODES 12     // Hidden layer neurons
#define FNN_OUTPUT_NODES 4      // Pump, Light, Fan, Fertilizer
#define FNN_FUZZY_SETS 5        // Fuzzy membership sets
#define FNN_MAX_RULES 200       // Maximum fuzzy rules
#define FNN_LEARNING_RATE 0.015 // Learning rate
#define FNN_MOMENTUM 0.85       // Momentum
#define FNN_MAX_EPOCHS 500      // Training epochs

// Timing Constants
#define SENSOR_READ_INTERVAL 5000 // 5 seconds
#define WATERING_DURATION 3000    // 3 seconds
#define WATERING_COOLDOWN 30000   // 30 seconds
#define AI_UPDATE_INTERVAL 300000 // 5 minutes

// Fuzzy Membership Function Structure
struct FuzzyMembershipFunction
{
    float a, b, c, d; // Trapezoidal parameters
    String label;

    FuzzyMembershipFunction(float _a = 0, float _b = 0, float _c = 0, float _d = 0, String _label = "")
        : a(_a), b(_b), c(_c), d(_d), label(_label) {}

    float getMembership(float x) const;
};

// Fuzzy Rule Structure
struct FuzzyRule
{
    int premise[FNN_INPUT_NODES];     // Input fuzzy sets
    int conclusion[FNN_OUTPUT_NODES]; // Output fuzzy sets
    float weight;
    float confidence;

    FuzzyRule() : weight(1.0), confidence(1.0)
    {
        for (int i = 0; i < FNN_INPUT_NODES; i++)
            premise[i] = 0;
        for (int i = 0; i < FNN_OUTPUT_NODES; i++)
            conclusion[i] = 0;
    }
};

// Neural Network Neuron Structure
struct Neuron
{
    float activation;
    float bias;
    float delta;
    std::vector<float> weights;
    std::vector<float> prev_weights;

    Neuron(int input_size = 0) : activation(0), bias(0), delta(0)
    {
        weights.resize(input_size);
        prev_weights.resize(input_size);
        initializeWeights();
    }

    void initializeWeights();
    float sigmoid(float x);
    float sigmoidDerivative(float x);
};

// Fuzzy Neural Network Layer Structure
struct FNNLayer
{
    std::vector<Neuron> neurons;
    int size;

    FNNLayer(int neuron_count, int input_size = 0) : size(neuron_count)
    {
        neurons.reserve(neuron_count);
        for (int i = 0; i < neuron_count; i++)
        {
            neurons.emplace_back(input_size);
        }
    }
};

// Edge AI Processing Structure
struct EdgeAIProcessor
{
    float sensor_history[FNN_INPUT_NODES][SENSOR_FUSION_WINDOW];
    float prediction_buffer[FNN_OUTPUT_NODES][PREDICTION_HORIZON];
    float anomaly_scores[FNN_INPUT_NODES];
    int history_index;
    unsigned long last_update;
    bool is_trained;

    EdgeAIProcessor() : history_index(0), last_update(0), is_trained(false)
    {
        memset(sensor_history, 0, sizeof(sensor_history));
        memset(prediction_buffer, 0, sizeof(prediction_buffer));
        memset(anomaly_scores, 0, sizeof(anomaly_scores));
    }
};

// IoT Data Package Structure
struct IoTDataPackage
{
    unsigned long timestamp;
    float sensor_readings[FNN_INPUT_NODES];
    float fnn_outputs[FNN_OUTPUT_NODES];
    float plant_health_score;
    float energy_consumption;
    float water_usage;
    int system_status;
    String device_id;

    IoTDataPackage() : timestamp(0), plant_health_score(0), energy_consumption(0),
                       water_usage(0), system_status(0), device_id("")
    {
        memset(sensor_readings, 0, sizeof(sensor_readings));
        memset(fnn_outputs, 0, sizeof(fnn_outputs));
    }
};

// Advanced Sensor Data with Statistical Analysis
struct AdvancedSensorData
{
    float temperature;
    float humidity;
    float soilMoisture;
    float lightLevel;
    float soilPH;     // Additional sensor
    float soilEC;     // Electrical conductivity
    float airQuality; // Air quality index
    float co2Level;   // CO2 concentration

    // Statistical measures
    float temp_variance;
    float humidity_trend;
    float moisture_rate_change;
    float light_integral;

    // Fusion results
    float environmental_index;
    float stress_indicator;
    float growth_potential;

    unsigned long timestamp;
    bool is_valid;

    AdvancedSensorData() : temperature(0), humidity(0), soilMoisture(0), lightLevel(0),
                           soilPH(7.0), soilEC(1.0), airQuality(50), co2Level(400),
                           temp_variance(0), humidity_trend(0), moisture_rate_change(0),
                           light_integral(0), environmental_index(0), stress_indicator(0),
                           growth_potential(0), timestamp(0), is_valid(false) {}
};

// Advanced Fuzzy Neural Network Class
class FuzzyNeuralNetwork
{
private:
    // Network layers
    FNNLayer input_layer;
    FNNLayer hidden_layer;
    FNNLayer output_layer;

    // Fuzzy system components
    std::vector<std::vector<FuzzyMembershipFunction>> input_fuzzy_sets;
    std::vector<std::vector<FuzzyMembershipFunction>> output_fuzzy_sets;
    std::vector<FuzzyRule> rule_base;

    // Training parameters
    float learning_rate;
    float momentum;
    int max_epochs;
    float min_error;

    // Performance metrics
    float training_error;
    float validation_error;
    int training_epochs;
    bool is_converged;

    // Edge AI components
    EdgeAIProcessor *edge_processor;

public:
    FuzzyNeuralNetwork();
    ~FuzzyNeuralNetwork();

    // Initialization methods
    void initializeFuzzySets();
    void initializeRuleBase();
    void initializeNetwork();

    // Fuzzy logic methods
    float fuzzify(float input, int variable_index, int fuzzy_set_index);
    std::vector<float> fuzzyInference(const std::vector<float> &inputs);
    float defuzzify(const std::vector<float> &fuzzy_outputs, int output_index);

    // Neural network methods
    std::vector<float> feedForward(const std::vector<float> &inputs);
    void backpropagate(const std::vector<float> &targets);
    float calculateError(const std::vector<float> &outputs, const std::vector<float> &targets);

    // Training methods
    bool trainNetwork(const std::vector<std::vector<float>> &training_inputs,
                      const std::vector<std::vector<float>> &training_targets);
    void adaptiveTraining(const std::vector<float> &inputs, const std::vector<float> &targets);
    void updateWeights();

    // Inference methods
    std::vector<float> predict(const std::vector<float> &inputs);
    float getConfidence(const std::vector<float> &inputs);
    std::vector<float> getPredictionUncertainty(const std::vector<float> &inputs);

    // Edge AI methods
    void processEdgeAI(const AdvancedSensorData &sensor_data);
    std::vector<float> detectAnomalies(const std::vector<float> &inputs);
    std::vector<float> predictFuture(int time_horizon);
    void adaptToEnvironment();

    // Rule extraction and optimization
    void extractRules();
    void optimizeRuleBase();
    void pruneNetwork();

    // Performance analysis
    float getAccuracy();
    float getPrecision();
    float getRecall();
    void generatePerformanceReport();

    // Serialization for persistence
    bool saveModel(const String &filename);
    bool loadModel(const String &filename);
};

// Plant Growth Model with Scientific Algorithms
class PlantGrowthModel
{
private:
    // Growth parameters based on scientific literature
    float photosynthesis_rate;
    float respiration_rate;
    float transpiration_rate;
    float nutrient_uptake_rate;

    // Environmental response curves
    float temperature_response_curve[101]; // 0-100°C
    float light_response_curve[1001];      // 0-1000 μmol/m²/s
    float water_response_curve[101];       // 0-100% moisture
    float co2_response_curve[201];         // 0-2000 ppm

    // Plant physiological state
    float biomass_accumulation;
    float leaf_area_index;
    float root_development_index;
    float stress_accumulation;

    // Growth prediction models
    float daily_growth_increment;
    float weekly_yield_prediction;
    float seasonal_performance_forecast;

public:
    PlantGrowthModel();

    void initializeResponseCurves();
    float calculatePhotosynthesis(float light, float co2, float temperature);
    float calculateRespiration(float temperature, float biomass);
    float calculateTranspiration(float humidity, float temperature, float light);
    float calculateNutrientUptake(float moisture, float ec, float ph);

    void updatePlantState(const AdvancedSensorData &sensor_data);
    float predictGrowthRate(const AdvancedSensorData &sensor_data);
    float calculateOptimalConditions(int parameter_index);

    std::vector<float> generateGrowthRecommendations();
    float calculatePlantHealthScore();
    String generateDetailedReport();
};

// Advanced IoT Communication Manager
class IoTCommunicationManager
{
private:
    String device_id;
    String cloud_endpoint;
    String api_key;

    // Communication buffers
    std::vector<IoTDataPackage> data_buffer;
    std::vector<String> command_queue;

    // Network status
    bool is_connected;
    int signal_strength;
    unsigned long last_heartbeat;
    int retry_count;

    // Security components
    String session_token;
    unsigned long token_expiry;
    bool encryption_enabled;

public:
    IoTCommunicationManager(const String &device_id);

    bool initializeConnection();
    void maintainConnection();
    void sendHeartbeat();

    bool sendSensorData(const IoTDataPackage &data);
    bool receiveCommands();
    void processCommand(const String &command);

    bool synchronizeWithCloud();
    void handleDataBuffer();

    // Security methods
    bool authenticateDevice();
    String encryptData(const String &data);
    String decryptData(const String &encrypted_data);

    // Status reporting
    String getConnectionStatus();
    int getSignalQuality();
    float getDataTransferRate();
};

// Structure for system status
struct SystemStatus
{
    bool waterPumpActive;
    bool growLightActive;
    bool automaticMode;
    unsigned long lastWatering;
    unsigned long lastAIUpdate;
    String systemHealth;
};

class SmartGarden
{
private:
    // Hardware components
    DHT *dht;
    LiquidCrystal_I2C *lcd;
    WebServer *server;

    // Advanced AI components
    FuzzyNeuralNetwork *fnn_controller;
    PlantGrowthModel *growth_model;
    IoTCommunicationManager *iot_manager;
    EdgeAIProcessor *edge_processor;

    // Enhanced sensor data
    AdvancedSensorData current_sensor_data;
    std::vector<AdvancedSensorData> historical_data;

    // Control outputs
    struct ControlOutputs
    {
        float water_pump_intensity; // 0.0 - 1.0
        float grow_light_intensity; // 0.0 - 1.0
        float fertilizer_dosage;    // 0.0 - 1.0
        float ventilation_speed;    // 0.0 - 1.0
        bool heating_element;
        bool cooling_fan;
        bool humidity_control;
        unsigned long last_update;

        ControlOutputs() : water_pump_intensity(0), grow_light_intensity(0),
                           fertilizer_dosage(0), ventilation_speed(0),
                           heating_element(false), cooling_fan(false),
                           humidity_control(false), last_update(0) {}
    } control_outputs;

    // System status and performance
    struct SystemStatus
    {
        bool fnn_operational;
        bool sensors_calibrated;
        bool iot_connected;
        bool edge_ai_running;
        float system_accuracy;
        float prediction_confidence;
        float anomaly_score;
        unsigned long uptime;
        float energy_efficiency;
        String last_error;

        SystemStatus() : fnn_operational(false), sensors_calibrated(false),
                         iot_connected(false), edge_ai_running(false),
                         system_accuracy(0), prediction_confidence(0),
                         anomaly_score(0), uptime(0), energy_efficiency(0),
                         last_error("") {}
    } system_status;

    // Network configuration
    String ssid;
    String password;
    String cloud_api_key;
    String device_identifier;

    // Private methods - Sensor Management
    void initializeAdvancedSensors();
    AdvancedSensorData readAdvancedSensors();
    bool calibrateSensors();
    void performSensorFusion();
    void detectSensorAnomalies();

    // Private methods - FNN Processing
    void initializeFNN();
    std::vector<float> processFNNInference(const AdvancedSensorData &data);
    void adaptFNNParameters();
    void trainFNNOnline(const AdvancedSensorData &input, const ControlOutputs &target);

    // Private methods - Edge AI
    void processEdgeAI();
    void performPredictiveAnalysis();
    void optimizeControlStrategy();
    void generateActionPlans();

    // Private methods - Control System
    void executeControlCommands(const std::vector<float> &fnn_outputs);
    void implementPWMControl(int pin, float intensity);
    void safeguardOperations();
    void monitorSystemHealth();

    // Private methods - IoT Communication
    void initializeIoTCommunication();
    void handleCloudCommands();
    void synchronizeSystemState();
    void reportSystemMetrics();

    // Private methods - Advanced Display
    void updateAdvancedDisplay();
    void displayFNNStatus();
    void displayPredictions();
    void displaySystemHealth();

    // Private methods - Data Management
    void storeHistoricalData(const AdvancedSensorData &data);
    void manageDataBuffer();
    void performDataAnalytics();
    String generateDataReport();

public:
    SmartGarden(const String &wifiSSID, const String &wifiPassword,
                const String &cloudApiKey, const String &deviceId);
    ~SmartGarden();

    // Core system methods
    void begin();
    void loop();
    void handleClient();
    void emergencyStop();
    void systemReset();

    // FNN training and adaptation methods
    bool trainFNNModel(const String &training_data_file);
    void enableOnlineLearning(bool enable);
    void performModelValidation();
    float getFNNAccuracy();

    // Advanced control methods
    void setAutonomousMode(bool enable);
    void setManualOverride(const String &parameter, float value);
    void scheduleOperation(const String &operation, unsigned long timestamp);
    void optimizeEnergyConsumption();

    // Prediction and forecasting methods
    std::vector<float> predictNextHour();
    std::vector<float> predictNextDay();
    String generateGrowthForecast(int days_ahead);
    float calculateOptimalHarvestTime();

    // System monitoring and diagnostics
    String getSystemDiagnostics();
    float getOverallSystemHealth();
    std::vector<String> getActiveAlerts();
    void performSystemCalibration();

    // Data export and analysis methods
    String exportHistoricalData(const String &format);
    void generatePerformanceReport();
    bool importConfigurationProfile(const String &profile_data);
    String exportConfigurationProfile();

    // Cloud integration methods
    bool connectToCloud();
    void syncWithCloudPlatform();
    bool receiveRemoteCommands();
    void sendTelemetryData();

    // Advanced getter methods
    AdvancedSensorData getCurrentSensorData() const;
    ControlOutputs getCurrentControlOutputs() const;
    SystemStatus getSystemStatus() const;
    std::vector<float> getFNNWeights() const;

    // Web API handlers (Enhanced)
    void handleAdvancedAPI();
    void handleFNNStatus();
    void handlePredictions();
    void handleSystemConfig();
    void handleDataExport();
    void handleModelUpdate();
    void handleDiagnostics();
};

// Utility functions
String formatTimestamp(unsigned long timestamp);
float mapFloat(float x, float in_min, float in_max, float out_min, float out_max);
bool isInRange(float value, float min_val, float max_val);
String getPlantHealthStatus(const SensorData &data);

#endif // SMARTGARDEN_H
