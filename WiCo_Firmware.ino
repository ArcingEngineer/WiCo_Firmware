#define DEBUG  // <-- REMOVE THIS LINE TO DISABLE ALL DEBUG

#ifdef DEBUG
  #define DEBUG_PRINT(x) Serial.print(x)
  #define DEBUG_PRINTLN(x) Serial.println(x)
  #define DEBUG_PRINT_VAL(x, val) Serial.print(x); Serial.print(": "); Serial.print(val)
  #define DEBUG_PRINTLN_VAL(x, val) Serial.print(x); Serial.print(": "); Serial.println(val)
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
  #define DEBUG_PRINT_VAL(x, val)
  #define DEBUG_PRINT_VAL(x, val)
#endif

#include <WiFiClient.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <EEPROM.h>
#include "wifi_control_html.h"
#include "wifi_config_html.h"

// --- Configuration ---
#define MODE_BUTTON_PIN 3 // RX Pin
const int MAX_DEVICES = 8;
const int devicePins[MAX_DEVICES] = {0, LED_BUILTIN, 4, 5, 12, 13, 14, 15};

// --- Globals ---
ESP8266WebServer server(80);
bool deviceStates[MAX_DEVICES] = {false};
bool isMasterMode = false;
unsigned long buttonTimer = 0;
String clientSSID = "";
String clientPass = "";

// --- EEPROM Helpers ---
void saveWifiConfig(String s, String p) {
  EEPROM.begin(512);
  for (int i = 0; i < 32; ++i) EEPROM.write(i, i < s.length() ? s[i] : 0);
  for (int i = 0; i < 64; ++i) EEPROM.write(32 + i, i < p.length() ? p[i] : 0);
  EEPROM.commit();
  DEBUG_PRINTLN("Credentials saved to EEPROM");
}

void loadWifiConfig() {
  EEPROM.begin(512);
  clientSSID = "";
  clientPass = "";
  for (int i = 0; i < 32; ++i) { char c = EEPROM.read(i); if (c != 0) clientSSID += c; }
  for (int i = 32; i < 96; ++i) { char c = EEPROM.read(i); if (c != 0) clientPass += c; }
}

// --- Server Handlers ---
void handleRoot() {
  if (isMasterMode) {
    server.send(200, "text/html", wifi_config_html);
  } else {
    server.send(200, "text/html", wifi_control_html);
  }
}

void handleSave() {
  if (server.hasArg("s") && server.hasArg("p")) {
    saveWifiConfig(server.arg("s"), server.arg("p"));
    server.send(200, "text/plain", "Settings saved. Restarting...");
    delay(2000);
    ESP.restart();
  }
}

void setupEndpoints() {
  server.on("/", handleRoot);
  server.on("/save", HTTP_POST, handleSave);
  
  server.on("/status", HTTP_GET, [](){
    String statusText = "";
    for(int i = 0; i < MAX_DEVICES; i++) {
      statusText += (deviceStates[i] ? "1" : "0");
      if(i < MAX_DEVICES - 1) statusText += ",";
    }
    server.send(200, "text/plain", statusText);
  });

  server.on("/control", HTTP_POST, [](){
    if(server.hasArg("d") && server.hasArg("s")) {
      int deviceId = server.arg("d").toInt();
      if(deviceId >= 1 && deviceId <= MAX_DEVICES) {
        bool state = (server.arg("s") == "1");
        deviceStates[deviceId-1] = state;
        digitalWrite(devicePins[deviceId-1], state ? LOW : HIGH);
      }
    }
    server.send(200, "text/plain", "OK");
  });
}

void startMasterMode() {
  isMasterMode = true;
  WiFi.mode(WIFI_AP);
  WiFi.softAP("ESP_MASTER_SETUP", "12345678");
  DEBUG_PRINTLN("\n=== MASTER MODE ENABLED ===");
  DEBUG_PRINT_VAL("AP SSID", "ESP_MASTER_SETUP");
  DEBUG_PRINTLN_VAL("AP IP", WiFi.softAPIP().toString());
  setupEndpoints();
  server.begin();
}

void startSlaveMode() {
  isMasterMode = false;
  loadWifiConfig();
  WiFi.mode(WIFI_STA);
  
  if (clientSSID == "") {
    DEBUG_PRINTLN("No credentials found. Forcing Master Mode.");
    startMasterMode();
    return;
  }

  DEBUG_PRINT_VAL("\nConnecting to", clientSSID);
  WiFi.begin(clientSSID.c_str(), clientPass.c_str());

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 20) {
    delay(500);
    DEBUG_PRINT(".");
    retry++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    DEBUG_PRINTLN("\nConnected!");
    DEBUG_PRINTLN_VAL("IP", WiFi.localIP().toString());
    setupEndpoints();
    server.begin();
  } else {
    DEBUG_PRINTLN("\nFailed to connect. Falling back to Master.");
    startMasterMode();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(MODE_BUTTON_PIN, INPUT_PULLUP);
  
  for(int i = 0; i < MAX_DEVICES; i++) {
    pinMode(devicePins[i], OUTPUT);
    digitalWrite(devicePins[i], HIGH);
  }

  // Initial connection attempt
  startSlaveMode();
}

void loop() {
  server.handleClient();

  // Mode Switching Logic (1 second hold on RX/GND)
  if (digitalRead(MODE_BUTTON_PIN) == LOW) {
    if (buttonTimer == 0) buttonTimer = millis();
    
    // If held for more than 3 second
    if (millis() - buttonTimer > 3000) {
      if (isMasterMode) {
        DEBUG_PRINTLN("\nSwitching to Slave Mode via Button...");
        startSlaveMode();
      } else {
        DEBUG_PRINTLN("\nSwitching to Master Mode via Button...");
        startMasterMode();
      }
      
      // Debounce: Wait for button release before allowing another toggle
      while(digitalRead(MODE_BUTTON_PIN) == LOW) {
        delay(10);
        yield(); // Prevent WDT reset
      }
      buttonTimer = 0; 
    }
  } else {
    buttonTimer = 0;
  }
}