#define DEBUG  // <-- REMOVE THIS LINE TO DISABLE ALL DEBUG

#ifdef DEBUG
#define DEBUG_PRINT(x) Serial.print(x)
#define DEBUG_PRINTLN(x) Serial.println(x)
#define DEBUG_PRINT_VAL(x, val) \
  Serial.print(x); \
  Serial.print(": "); \
  Serial.print(val)
#define DEBUG_PRINTLN_VAL(x, val) \
  Serial.print(x); \
  Serial.print(": "); \
  Serial.println(val)
#else
#define DEBUG_PRINT(x)
#define DEBUG_PRINTLN(x)
#define DEBUG_PRINT_VAL(x, val)
#define DEBUG_PRINTLN_VAL(x, val)
#endif

#include <WiFiClient.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <EEPROM.h>
#include "wifi_control_html.h"
#include "wifi_config_html.h"

// --- Configuration ---
#define MODE_BUTTON_PIN 3  // RX Pin
const int MAX_DEVICES = 7;
const int devicePins[MAX_DEVICES] = { 0, 4, 5, 12, 13, 14, 15 };
const unsigned long MASTER_INACTIVITY_TIMEOUT = 300000;  // 5 minutes in milliseconds
const unsigned int MODE_SWITCH_TIME_MILLIS = 5000;

// --- Globals ---
ESP8266WebServer server(80);
bool deviceStates[MAX_DEVICES] = { false };
bool isMasterMode = false;
unsigned long buttonTimer = 0;
unsigned long masterActivityTimer = 0;  // Tracks last activity time in Master Mode
unsigned long ledBlinkTimer = 0;        // Timer for non-blocking LED blinking
bool masterLedState = false;            // Toggles LED state during Master Mode blink
String clientSSID = "";
String clientPass = "";

// Forward declarations
void startSlaveMode();
void startMasterMode();

// Helper to update LED_BUILTIN state matching deviceStates[0]
void updateBuiltinLed() {
  // Built-in LED on ESP8266 is Active-LOW (LOW = ON, HIGH = OFF)
  digitalWrite(LED_BUILTIN, deviceStates[0] ? HIGH : LOW);
}

// Reset the inactivity timer whenever a request is received in Master Mode
void resetMasterActivityTimer() {
  if (isMasterMode) {
    masterActivityTimer = millis();
  }
}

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
  for (int i = 0; i < 32; ++i) {
    char c = EEPROM.read(i);
    if (c != 0) clientSSID += c;
  }
  for (int i = 32; i < 96; ++i) {
    char c = EEPROM.read(i);
    if (c != 0) clientPass += c;
  }
}

// --- Server Handlers ---
void handleRoot() {
  resetMasterActivityTimer();
  if (isMasterMode) {
    server.send(200, "text/html", wifi_config_html);
  } else {
    server.send(200, "text/html", wifi_control_html);
  }
}

void handleSave() {
  resetMasterActivityTimer();
  if (server.hasArg("s") && server.hasArg("p")) {
    saveWifiConfig(server.arg("s"), server.arg("p"));
    server.send(200, "text/plain", "Settings saved. Restarting...");
    delay(2000);
    ESP.restart();
  }
}

void setupEndpoints() {
  server.on("/", handleRoot);
  server.on("/dash", HTTP_GET, []() {
    server.send(200, "text/html", wifi_control_html);
  });
  server.on("/api/save", HTTP_POST, handleSave);

  server.on("/api/status", HTTP_GET, []() {
    resetMasterActivityTimer();
    String statusText = "";
    for (int i = 0; i < MAX_DEVICES; i++) {
      statusText += (deviceStates[i] ? "1" : "0");
      if (i < MAX_DEVICES - 1) statusText += ",";
    }
    server.send(200, "text/plain", statusText);
  });

  server.on("/api/control", HTTP_POST, []() {
    resetMasterActivityTimer();
    if (server.hasArg("d") && server.hasArg("s")) {
      int deviceId = server.arg("d").toInt();
      if (deviceId >= 1 && deviceId <= MAX_DEVICES) {
        bool state = (server.arg("s") == "1");
        deviceStates[deviceId - 1] = state;
        digitalWrite(devicePins[deviceId - 1], state ? HIGH : LOW);

        // If in Slave mode, maintain Device 1 status reflection
        if (!isMasterMode && deviceId == 1) {
          updateBuiltinLed();
        }
      }
    }
    server.send(200, "text/plain", "OK");
  });
}

void startMasterMode() {
  isMasterMode = true;
  masterActivityTimer = millis();  // Initialize inactivity timer
  ledBlinkTimer = millis();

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
    updateBuiltinLed();  // Restore Device 1 state display on LED
  } else {
    DEBUG_PRINTLN("\nFailed to connect. Falling back to Master.");
    startMasterMode();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(MODE_BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);

  for (int i = 0; i < MAX_DEVICES; i++) {
    pinMode(devicePins[i], OUTPUT);
    digitalWrite(devicePins[i], LOW);  // Active-HIGH relay initial OFF
  }

  // Initial connection attempt
  startSlaveMode();
}

void loop() {
  server.handleClient();

  if (isMasterMode) {
    // 1. Non-blocking LED flash every 1 second (1000ms toggle interval)
    if (millis() - ledBlinkTimer >= 500) {
      ledBlinkTimer = millis();
      masterLedState = !masterLedState;
      digitalWrite(LED_BUILTIN, masterLedState ? LOW : HIGH);  // Active-LOW LED
    }

    // 2. Timeout check: Auto rollback to Slave Mode after 5 minutes of inactivity
    if (millis() - masterActivityTimer > MASTER_INACTIVITY_TIMEOUT) {
      DEBUG_PRINTLN("\nMaster Mode timed out (5 mins inactive). Rolling back to Slave Mode...");
      startSlaveMode();
    }
  }

  // Mode Switching Logic (MODE_SWITCH_TIME_MILLIS second hold on RX/GND)
  if (digitalRead(MODE_BUTTON_PIN) == LOW) {
    if (buttonTimer == 0) buttonTimer = millis();

    // If held for more than 3 seconds
    if (millis() - buttonTimer > MODE_SWITCH_TIME_MILLIS) {
      if (isMasterMode) {
        DEBUG_PRINTLN("\nSwitching to Slave Mode via Button...");
        startSlaveMode();
      } else {
        DEBUG_PRINTLN("\nSwitching to Master Mode via Button...");
        startMasterMode();
      }

      // Debounce: Wait for button release before allowing another toggle
      while (digitalRead(MODE_BUTTON_PIN) == LOW) {
        delay(10);
        yield();  // Prevent WDT reset
      }
      buttonTimer = 0;
    }
  } else {
    buttonTimer = 0;
  }
}