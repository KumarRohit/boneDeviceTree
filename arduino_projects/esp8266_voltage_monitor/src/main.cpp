/*
 * ESP8266 Voltage Monitor with ZMPT101B Sensor
 * 
 * This project monitors AC voltage using ZMPT101B sensor and provides:
 * - Real-time voltage readings
 * - WiFi connectivity
 * - Web interface for monitoring
 * - Serial output for debugging
 * 
 * Hardware Connections:
 * ZMPT101B -> ESP8266 (NodeMCU)
 * VCC      -> 3.3V
 * GND      -> GND  
 * OUT      -> A0 (Analog Input)
 * 
 * Author: Arduino Development Assistant
 * Date: 2024
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoJson.h>

// Forward declarations
void setupWiFi();
void setupWebServer();
float readVoltage();
void updateStatistics();
void printVoltageData();
void handleRoot();
void handleVoltageAPI();
void handleSystemInfo();

// WiFi credentials (update these)
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Web server on port 80
ESP8266WebServer server(80);

// ZMPT101B configuration
const int VOLTAGE_PIN = A0;           // Analog pin for ZMPT101B
const float VREF = 3.3;              // Reference voltage
const float ADC_RESOLUTION = 1024.0; // ADC resolution
const float SENSITIVITY = 1000.0;    // ZMPT101B sensitivity (mV/A)
const float CALIBRATION_FACTOR = 1.0; // Calibration factor for accuracy

// Sampling configuration
const int SAMPLE_COUNT = 100;        // Number of samples for RMS calculation
const int SAMPLE_DELAY = 1;          // Delay between samples (ms)

// Global variables
float currentVoltage = 0.0;
float maxVoltage = 0.0;
float minVoltage = 999.0;
unsigned long lastReading = 0;
const unsigned long READING_INTERVAL = 1000; // Reading interval in ms

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== ESP8266 Voltage Monitor Starting ===");
  
  // Initialize analog pin
  pinMode(VOLTAGE_PIN, INPUT);
  
  // Connect to WiFi
  setupWiFi();
  
  // Setup web server routes
  setupWebServer();
  
  Serial.println("System ready!");
  Serial.println("Access web interface at: http://" + WiFi.localIP().toString());
}

void loop() {
  // Handle web server requests
  server.handleClient();
  
  // Read voltage periodically
  if (millis() - lastReading >= READING_INTERVAL) {
    currentVoltage = readVoltage();
    updateStatistics();
    printVoltageData();
    lastReading = millis();
  }
  
  delay(10); // Small delay to prevent watchdog reset
}

void setupWiFi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected successfully!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi connection failed!");
    Serial.println("Continuing in standalone mode...");
  }
}

void setupWebServer() {
  // Serve main page
  server.on("/", handleRoot);
  
  // API endpoint for voltage data
  server.on("/api/voltage", handleVoltageAPI);
  
  // API endpoint for system info
  server.on("/api/info", handleSystemInfo);
  
  // Start server
  server.begin();
  Serial.println("Web server started");
}

float readVoltage() {
  long sum = 0;
  int samples = 0;
  
  // Take multiple samples for RMS calculation
  for (int i = 0; i < SAMPLE_COUNT; i++) {
    int adcValue = analogRead(VOLTAGE_PIN);
    sum += (adcValue * adcValue); // Square for RMS
    samples++;
    delay(SAMPLE_DELAY);
  }
  
  // Calculate RMS
  float rms = sqrt(sum / samples);
  
  // Convert ADC value to voltage
  float voltage = (rms / ADC_RESOLUTION) * VREF;
  
  // Apply calibration and scaling for AC voltage
  voltage = voltage * CALIBRATION_FACTOR * 100; // Scale up for typical AC voltages
  
  return voltage;
}

void updateStatistics() {
  if (currentVoltage > maxVoltage) {
    maxVoltage = currentVoltage;
  }
  if (currentVoltage < minVoltage && currentVoltage > 0) {
    minVoltage = currentVoltage;
  }
}

void printVoltageData() {
  Serial.println("=== Voltage Reading ===");
  Serial.print("Current: ");
  Serial.print(currentVoltage, 2);
  Serial.println(" V");
  Serial.print("Max: ");
  Serial.print(maxVoltage, 2);
  Serial.println(" V");
  Serial.print("Min: ");
  Serial.print(minVoltage, 2);
  Serial.println(" V");
  Serial.print("WiFi Status: ");
  Serial.println(WiFi.status() == WL_CONNECTED ? "Connected" : "Disconnected");
  Serial.println("=======================");
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head><title>ESP8266 Voltage Monitor</title>";
  html += "<meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<style>body{font-family:Arial,sans-serif;margin:20px;background-color:#f0f0f0;}";
  html += ".container{max-width:800px;margin:0 auto;background:white;padding:20px;border-radius:10px;box-shadow:0 0 10px rgba(0,0,0,0.1);}";
  html += ".header{text-align:center;color:#333;border-bottom:2px solid #007bff;padding-bottom:10px;}";
  html += ".reading{font-size:2em;text-align:center;margin:20px 0;padding:20px;background:#e9ecef;border-radius:5px;}";
  html += ".stats{display:flex;justify-content:space-around;margin:20px 0;}";
  html += ".stat{text-align:center;padding:10px;background:#f8f9fa;border-radius:5px;min-width:120px;}";
  html += ".refresh-btn{display:block;margin:20px auto;padding:10px 20px;background:#007bff;color:white;border:none;border-radius:5px;cursor:pointer;font-size:16px;}";
  html += ".refresh-btn:hover{background:#0056b3;}";
  html += ".info{margin-top:20px;padding:15px;background:#d1ecf1;border-radius:5px;border-left:4px solid #bee5eb;}";
  html += "</style></head><body><div class='container'>";
  html += "<h1 class='header'>ESP8266 Voltage Monitor</h1>";
  html += "<div class='reading'><div>Current Voltage</div><div id='voltage'>Loading...</div></div>";
  html += "<div class='stats'>";
  html += "<div class='stat'><strong>Maximum</strong><br><span id='maxVoltage'>--</span> V</div>";
  html += "<div class='stat'><strong>Minimum</strong><br><span id='minVoltage'>--</span> V</div>";
  html += "<div class='stat'><strong>Status</strong><br><span id='status'>--</span></div>";
  html += "</div>";
  html += "<button class='refresh-btn' onclick='updateData()'>Refresh Data</button>";
  html += "<div class='info'><h3>System Information</h3>";
  html += "<p><strong>Sensor:</strong> ZMPT101B AC Voltage Sensor</p>";
  html += "<p><strong>Microcontroller:</strong> ESP8266 (NodeMCU)</p>";
  html += "<p><strong>Sampling Rate:</strong> 1 reading per second</p>";
  html += "<p><strong>Last Update:</strong> <span id='lastUpdate'>--</span></p>";
  html += "</div></div>";
  html += "<script>";
  html += "function updateData(){";
  html += "fetch('/api/voltage').then(response=>response.json()).then(data=>{";
  html += "document.getElementById('voltage').innerHTML=data.current.toFixed(2)+' V';";
  html += "document.getElementById('maxVoltage').innerHTML=data.max.toFixed(2);";
  html += "document.getElementById('minVoltage').innerHTML=data.min.toFixed(2);";
  html += "document.getElementById('status').innerHTML=data.wifi_connected?'Online':'Offline';";
  html += "document.getElementById('lastUpdate').innerHTML=new Date().toLocaleTimeString();";
  html += "}).catch(error=>{console.error('Error:',error);document.getElementById('voltage').innerHTML='Error';});}";
  html += "setInterval(updateData,2000);updateData();";
  html += "</script></body></html>";
  
  server.send(200, "text/html", html);
}

void handleVoltageAPI() {
  JsonDocument doc;
  
  doc["current"] = currentVoltage;
  doc["max"] = maxVoltage;
  doc["min"] = minVoltage;
  doc["timestamp"] = millis();
  doc["wifi_connected"] = (WiFi.status() == WL_CONNECTED);
  doc["sample_count"] = SAMPLE_COUNT;
  
  String response;
  serializeJson(doc, response);
  
  server.send(200, "application/json", response);
}

void handleSystemInfo() {
  JsonDocument doc;
  
  doc["chip_id"] = ESP.getChipId();
  doc["free_heap"] = ESP.getFreeHeap();
  doc["sketch_size"] = ESP.getSketchSize();
  doc["free_sketch_space"] = ESP.getFreeSketchSpace();
  doc["wifi_ssid"] = WiFi.SSID();
  doc["wifi_rssi"] = WiFi.RSSI();
  doc["ip_address"] = WiFi.localIP().toString();
  doc["uptime"] = millis();
  
  String response;
  serializeJson(doc, response);
  
  server.send(200, "application/json", response);
}