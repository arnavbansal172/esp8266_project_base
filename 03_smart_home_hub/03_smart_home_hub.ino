#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>

// Home Wi-Fi Credentials
// IMPORTANT: Your device MUST be connected to the internet to talk to Google servers!
#define WIFI_SSID         "Bansal-Home"
#define WIFI_PASS         "14019688"

// SINRIC PRO DEVELOPER KEYS
// Register at sinric.pro -> Devices -> Add Device (Switch) -> Copy the 3 keys here!
#define APP_KEY           "YOUR-APP-KEY-HERE"
#define APP_SECRET        "YOUR-APP-SECRET-HERE"
#define SWITCH_ID         "YOUR-DEVICE-ID-HERE"

// Hardware Mapping
#define RELAY_PIN         LED_BUILTIN   // We are using the tiny blue LED to mock a massive smart-plug relay

// State Storage
bool globalPowerState = false;

/*
 * Callback Function: Triggered instantly by Google servers when you say "Turn on my device"
 * We physically switch the hardware ON/OFF in this C++ function!
 */
bool onPowerState(const String &deviceId, bool &state) {
  Serial.printf("[Cloud Command] Device %s turned %s\r\n", deviceId.c_str(), state ? "ON" : "OFF");
  
  if (state) {
    // Note: NodeMCU built-in LED is active LOW. Using LOW turns it ON.
    digitalWrite(RELAY_PIN, LOW);   
  } else {
    digitalWrite(RELAY_PIN, HIGH);
  }
  
  // Save state
  globalPowerState = state;
  return true; // Request handled successfully
}

// ----------------------------------------------------
// Setup Routines
// ----------------------------------------------------

void setupWiFi() {
  Serial.printf("\r\n[Wifi]: Connecting to %s", WIFI_SSID);
  
  // Set ESP8266 to strict Station Mode (Client)
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  
  while (WiFi.status() != WL_CONNECTED) {
    Serial.printf(".");
    delay(500);
  }
  
  Serial.printf(" Connected!\r\n[WiFi]: IP-Address is %s\r\n", WiFi.localIP().toString().c_str());
}

void setupSinricPro() {
  // Bind our Custom Switch Device Class
  SinricProSwitch& mySwitch = SinricPro[SWITCH_ID];
  
  // Map Google's Cloud request to our physical C++ function
  mySwitch.onPowerState(onPowerState);

  // Connection Event Callbacks
  SinricPro.onConnected([](){ Serial.printf("[Sinric] Connected to Cloud Bridge!\r\n"); });
  SinricPro.onDisconnected([](){ Serial.printf("[Sinric] Disconnected from Cloud Bridge...\r\n"); });

  // Initialize the Cloud Websocket!
  SinricPro.begin(APP_KEY, APP_SECRET);
}

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Turn OFF by default
  delay(100);

  // 1. Authenticate Hardware to Home Router Router
  setupWiFi();

  // 2. Open Secure WebSockets to Cloud Fulfillment
  setupSinricPro();
}

void loop() {
  // Rapidly handle incoming TCP WebSocket frames from the cloud
  SinricPro.handle();
}
