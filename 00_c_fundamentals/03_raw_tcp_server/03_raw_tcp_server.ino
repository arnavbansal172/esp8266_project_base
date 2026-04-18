/**
 * Phase 0 | Lesson 3: Raw TCP Web Server (Automated AP Version)
 */

#include <ESP8266WiFi.h>

// Creating a dummy network so I can automate this without needing your home Wi-Fi password!
const char* ssid = "ESP_TEST_NETWORK";
const char* password = "password123";

// 1. Create a raw TCP Socket Server listening on Port 80
WiFiServer rawSocketServer(80);

void setup() {
  Serial.begin(9600);
  delay(10);

  Serial.println("\n\nConfiguring Access Point...");
  
  // Set ESP8266 to broadcast its own Wi-Fi network!
  WiFi.softAP(ssid, password);

  Serial.println("Access Point Started.");
  Serial.print("Wi-Fi Name: ");
  Serial.println(ssid);
  Serial.print("Wi-Fi Password: ");
  Serial.println(password);
  
  // IP address is always 192.168.4.1 in default SoftAP mode
  Serial.print("Access this IP in your browser: ");
  Serial.println(WiFi.softAPIP());

  // Start listening on the TCP socket
  rawSocketServer.begin();
}

void loop() {
  // 2. Check if a client (like your laptop's web browser) has connected
  WiFiClient client = rawSocketServer.available();
  
  if (!client) {
    return; // No one is here
  }

  // 3. A client is here! Wait until they send data
  Serial.println("\n[SYSTEM] New Client Connected!");
  while(!client.available()) {
    delay(1);
  }

  // 4. Read what the browser sent us (The Raw HTTP Request)
  String request = client.readStringUntil('\r');
  Serial.println("Browser requested: " + request);
  client.flush();

  // 5. Respond back over the TCP socket manually!
  String manual_http_response = "";
  manual_http_response += "HTTP/1.1 200 OK\r\n";
  manual_http_response += "Content-Type: text/html\r\n\r\n"; 
  
  manual_http_response += "<!DOCTYPE HTML><html><head><title>Raw C Server</title></head>";
  manual_http_response += "<body style='background-color:black; color:#00FF00; font-family:monospace; text-align:center;'>";
  manual_http_response += "<h1>SUCCESS!</h1>";
  manual_http_response += "<p>You have successfully processed a raw TCP Socket request from C!</p>";
  manual_http_response += "</body></html>";

  // 6. Push it down the pipe and close the socket
  client.print(manual_http_response);
  Serial.println("Sent HTTP 200 OK Headers + HTML payload. Connection Closed.");
}
