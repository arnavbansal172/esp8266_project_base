/**
 * ESP8266 Base Project
 * NodeMCU v3 / ESP-12E
 */

#include <ESP8266WiFi.h>

void setup() {
  // Initialize Serial Communication at 9600 bps
  Serial.begin(9600);
  delay(10);
  
  Serial.println();
  Serial.println("ESP8266 Started");
  
  // Setup code here...
}

void loop() {
  // Main logic here...
}
