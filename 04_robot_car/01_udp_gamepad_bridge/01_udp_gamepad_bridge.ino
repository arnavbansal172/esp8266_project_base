#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoJson.h>
#include "MotorController.h"

// Mock the hardware! We are routing Left Forward power into the built-in LED since we lack motors!
MotorController robotDrive(LED_BUILTIN, 255, 255, 255);

// WiFi credentials (UPDATE THESE fields to your home wifi or test network)
// WiFi credentials for home network
const char* ssid = "bansal home";
const char* password = "timepass";

// UDP variables
WiFiUDP Udp;
unsigned int localUdpPort = 4210;
char incomingPacket[255]; 

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // Turn OFF by default (NodeMCU LED is active low)

  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  // Static IP Configuration (Bypassing Serial Monitor requirement!)
  IPAddress local_IP(192, 168, 29, 200);
  IPAddress gateway(192, 168, 29, 1);
  IPAddress subnet(255, 255, 255, 0);
  WiFi.config(local_IP, gateway, subnet);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("ESP8266 IP address: ");
  Serial.println(WiFi.localIP()); // Look at this IP and copy it to gamepad_bridge.py UDP_IP!!

  Udp.begin(localUdpPort);
  Serial.printf("Now listening at IP %s, UDP port %d\n", WiFi.localIP().toString().c_str(), localUdpPort);

  // Initialize the Motor Abstraction
  robotDrive.begin();
}

void loop() {
  int packetSize = Udp.parsePacket();
  
  if (packetSize) {
    // Receive incoming UDP packets
    int len = Udp.read(incomingPacket, 255);
    if (len > 0) {
      incomingPacket[len] = 0; // Null-terminate
    }
    
    // Parse JSON
    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, incomingPacket);

    if (error) {
      Serial.print("deserializeJson() failed: ");
      Serial.println(error.c_str());
      return;
    }

    // Extract values
    int x = doc["x"];
    int y = doc["y"];
    int btn_a = doc["btn_a"];

    Serial.printf("Received Control -> X: %4d | Y: %4d | Button A: %d\n", x, y, btn_a);

    // Convert -100 to 100 integer ranges into -1.0 to 1.0 floats
    float steering = x / 100.0;
    float throttle = y / 100.0;

    // The Differential Drive Math will generate PWM (0-1023) and write it to LED_BUILTIN automatically!
    robotDrive.differentialDrive(throttle, steering);
    
  }
}
