/*
  Bus Tracker System with 4x4 Keypad
  ESP32 + Keypad for Manual Bus Status Updates
  Sends arrival/departure status to backend API
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <Keypad.h>
#include <ArduinoJson.h>

// WiFi Configuration
const char* ssid = "Wokwi-GUEST";  
const char* password = "";

// API Configuration - Updated to use localhost for development
const char* serverURL = "http://localhost:3000/api/bus/markBusStatus";

// Keypad Configuration
const byte ROWS = 4;  
const byte COLS = 4;  

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Pin connections for keypad
byte rowPins[ROWS] = {14, 27, 26, 25};  
byte colPins[COLS] = {5, 17, 16, 4};    

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Status LEDs
#define LED_WIFI 2      // Blue LED - WiFi status
#define LED_SUCCESS 18  // Green LED - Successful API call
#define LED_ERROR 19    // Red LED - Error in API call

// Input variables
String busId = "";
String busStandId = "";
String status = "";

// State management
bool enteringBusId = true;  
bool enteringBusStandId = false;
bool enteringStatus = false;  

void setup() {
  Serial.begin(115200);
  Serial.println("=== Bus Tracker Keypad System ===");
  
  // Initialize LEDs
  pinMode(LED_WIFI, OUTPUT);
  pinMode(LED_SUCCESS, OUTPUT);
  pinMode(LED_ERROR, OUTPUT);
  
  // Connect to WiFi
  connectToWiFi();
  
  Serial.println("\n=== System Ready ===");
  printInstructions();
}

void loop() {
  // Check WiFi connection
  if (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_WIFI, LOW);
    connectToWiFi();
  } else {
    digitalWrite(LED_WIFI, HIGH);
  }
  
  char key = keypad.getKey();

  if (key) {
    handleKeyPress(key);
  }
  
  delay(100);
}

void connectToWiFi() {
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    Serial.println("IP Address: " + WiFi.localIP().toString());
    digitalWrite(LED_WIFI, HIGH);
  } else {
    Serial.println("\nWiFi Connection Failed!");
    digitalWrite(LED_WIFI, LOW);
  }
}

void handleKeyPress(char key) {
  Serial.print("Key pressed: ");
  Serial.println(key);
  Serial.print("Key ASCII: ");
  Serial.println((int)key);
  
  // Debug: Show current state
  Serial.println("Current state - BusID: " + String(enteringBusId) + 
                 ", StandID: " + String(enteringBusStandId) + 
                 ", Status: " + String(enteringStatus));
  
  if (key == '7' && !enteringBusId && !enteringBusStandId && !enteringStatus) {
    // Reset system when 7 is pressed outside of input modes
    resetSystem();
    return;
  }
  
  if (enteringBusId) {
    Serial.println("Processing Bus ID input...");
    handleBusIdInput(key);
  } else if (enteringBusStandId) {
    Serial.println("Processing Bus Stand ID input...");
    handleBusStandIdInput(key);
  } else if (enteringStatus) {
    Serial.println("Processing Status input...");
    handleStatusInput(key);
  }
}

void handleBusIdInput(char key) {
  if (key == '7') {  // Use 7 as confirmation key since # doesn't work
    if (busId.length() > 0) {
      Serial.println("\nBus ID Entered: " + busId);
      enteringBusId = false;
      enteringBusStandId = true;
      Serial.println("Enter Bus Stand ID (then press 7):");
    } else {
      Serial.println("Please enter a Bus ID first!");
    }
  } else if (key == '1' || key == '4') {  // Only working number keys
    busId += key;
    Serial.println("Bus ID: " + busId);
  } else {
    Serial.println("Invalid key. Use 1 or 4 for Bus ID, then press 7 to confirm.");
  }
}

void handleBusStandIdInput(char key) {
  if (key == '7') {  // Use 7 as confirmation key
    if (busStandId.length() > 0) {
      Serial.println("\nBus Stand ID Entered: " + busStandId);
      enteringBusStandId = false;
      enteringStatus = true;
      Serial.println("Press '1' for Arrived or '4' for Departed:");
    } else {
      Serial.println("Please enter a Bus Stand ID first!");
    }
  } else if (key == '1' || key == '4') {  // Only working keys
    busStandId += key;
    Serial.println("Bus Stand ID: " + busStandId);
  } else {
    Serial.println("Invalid key. Use 1 or 4 for Bus Stand ID, then press 7 to confirm.");
  }
}

void handleStatusInput(char key) {
  if (key == '1' || key == '4') {  // Use 1 for arrived, 4 for departed
    status = (key == '1') ? "arrived" : "departed";
    Serial.println("\nStatus: " + status);
    Serial.println("Bus " + busId + " has " + status + " at Bus Stand " + busStandId);
    Serial.println("Sending request to server...");
    
    sendStatusUpdate(busId, busStandId, status);
    
    // Reset for next entry but keep bus ID
    busStandId = "";
    status = "";
    enteringStatus = false;
    enteringBusStandId = true;
    
    Serial.println("\nEnter next Bus Stand ID (or press 7 to reset):");
  } else {
    Serial.println("Invalid key! Press '1' for Arrived or '4' for Departed");
  }
}

void sendStatusUpdate(String busId, String busStandId, String status) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected!");
    digitalWrite(LED_ERROR, HIGH);
    delay(2000);
    digitalWrite(LED_ERROR, LOW);
    return;
  }

  HTTPClient http;
  http.begin(serverURL);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(10000);

  // Create JSON payload
  StaticJsonDocument<300> doc;
  doc["busId"] = busId.toInt();
  doc["busStandId"] = busStandId;
  doc["status"] = status;
  doc["timestamp"] = millis();

  String requestBody;
  serializeJson(doc, requestBody);

  Serial.println("Request URL: " + String(serverURL));
  Serial.println("Request Body: " + requestBody);

  int httpResponseCode = http.PUT(requestBody);

  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.println("Response Code: " + String(httpResponseCode));
    Serial.println("Response: " + response);
    
    if (httpResponseCode == 200) {
      Serial.println("✓ Status updated successfully!");
      digitalWrite(LED_SUCCESS, HIGH);
      delay(2000);
      digitalWrite(LED_SUCCESS, LOW);
      
      // Parse response for additional info
      parseResponse(response);
    } else {
      Serial.println("✗ Server returned error code: " + String(httpResponseCode));
      digitalWrite(LED_ERROR, HIGH);
      delay(2000);
      digitalWrite(LED_ERROR, LOW);
    }
  } else {
    Serial.println("✗ HTTP request failed: " + String(httpResponseCode));
    Serial.println("Error: " + http.errorToString(httpResponseCode));
    digitalWrite(LED_ERROR, HIGH);
    delay(2000);
    digitalWrite(LED_ERROR, LOW);
  }

  http.end();
}

void parseResponse(String response) {
  StaticJsonDocument<500> responseDoc;
  DeserializationError error = deserializeJson(responseDoc, response);

  if (!error) {
    if (responseDoc.containsKey("message")) {
      Serial.println("Server Message: " + String(responseDoc["message"].as<const char*>()));
    }
    
    if (responseDoc.containsKey("bus")) {
      JsonObject bus = responseDoc["bus"];
      if (bus.containsKey("busName")) {
        Serial.println("Bus Name: " + String(bus["busName"].as<const char*>()));
      }
      if (bus.containsKey("busNumber")) {
        Serial.println("Bus Number: " + String(bus["busNumber"].as<const char*>()));
      }
    }
  }
}

void resetSystem() {
  Serial.println("\n=== SYSTEM RESET ===");
  busId = "";
  busStandId = "";
  status = "";
  enteringBusId = true;
  enteringBusStandId = false;
  enteringStatus = false;
  
  // Flash all LEDs
  digitalWrite(LED_SUCCESS, HIGH);
  digitalWrite(LED_ERROR, HIGH);
  delay(500);
  digitalWrite(LED_SUCCESS, LOW);
  digitalWrite(LED_ERROR, LOW);
  
  printInstructions();
}

void printInstructions() {
  Serial.println("\n=== INSTRUCTIONS (SIMPLIFIED) ===");
  Serial.println("Only keys 1, 4, 7 work in Wokwi!");
  Serial.println("1. Enter Bus ID (use 1 or 4)");
  Serial.println("2. Press 7 to confirm Bus ID");
  Serial.println("3. Enter Bus Stand ID (use 1 or 4)");
  Serial.println("4. Press 7 to confirm Bus Stand ID");
  Serial.println("5. Press 1 for Arrived or 4 for Departed");
  Serial.println("================================");
  Serial.println("Enter Bus ID (then press 7):");
}

void printSystemStatus() {
  Serial.println("\n=== SYSTEM STATUS ===");
  Serial.println("WiFi: " + String(WiFi.status() == WL_CONNECTED ? "Connected" : "Disconnected"));
  Serial.println("Current Bus ID: " + (busId == "" ? "None" : busId));
  Serial.println("Current Stand ID: " + (busStandId == "" ? "None" : busStandId));
  Serial.println("Free Heap: " + String(ESP.getFreeHeap()) + " bytes");
  Serial.println("====================\n");
}
