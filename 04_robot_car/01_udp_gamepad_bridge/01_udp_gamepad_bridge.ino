#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoJson.h>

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

    // Simple Action: If Button A is pressed, turn ON the built-in LED
    if (btn_a == 1) {
      digitalWrite(LED_BUILTIN, LOW); // Turn ON (active low)
    } else {
      digitalWrite(LED_BUILTIN, HIGH); // Turn OFF
    }
  }
}
