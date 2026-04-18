/**
 * Phase 0 | Lesson 3: Raw TCP Web Server
 * 
 * Goal: Prove that a "Web Server" is fundamentally just a C TCP Socket 
 * printing perfectly formatted text strings (HTTP protocol) to a connection!
 */

#include <ESP8266WiFi.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// 1. Create a raw TCP Socket Server listening on Port 80 (Standard HTTP port)
WiFiServer rawSocketServer(80);

void setup() {
  Serial.begin(9600);
  delay(10);

  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  // Wait until connected
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected!");
  Serial.print("Your ESP8266 IP address is: ");
  Serial.println(WiFi.localIP());

  // Start listening on the TCP socket
  rawSocketServer.begin();
  Serial.println("Raw TCP Socket active on port 80.");
}

void loop() {
  // 2. Check if a client (like your laptop's web browser) has connected to the TCP Socket
  WiFiClient client = rawSocketServer.available();
  
  if (!client) {
    return; // No one is here, keep looping instantly
  }

  // 3. A client is here! Wait until they send us some data
  Serial.println("\n[SYSTEM] New Client Connected!");
  while(!client.available()) {
    delay(1);
  }

  // 4. Read what the browser sent us (The Raw HTTP Request)
  String request = client.readStringUntil('\r');
  Serial.println("Browser asked us for: " + request);
  client.flush();

  // 5. Respond back over the TCP socket manually!
  // To make a browser understand us, we cannot just send text. 
  // We MUST craft an HTTP/1.1 response Header exactly according to the protocol rules (\r\n).
  
  String manual_http_response = "";
  manual_http_response += "HTTP/1.1 200 OK\r\n";
  manual_http_response += "Content-Type: text/html\r\n\r\n"; // Two newlines mean the header is over!
  
  // Now we attach the HTML Payload
  manual_http_response += "<!DOCTYPE HTML>";
  manual_http_response += "<html>";
  manual_http_response += "<head><title>Raw C Server</title></head>";
  manual_http_response += "<body style='background-color:black; color:#00FF00; font-family:monospace; text-align:center;'>";
  manual_http_response += "<h1>SUCCESS!</h1>";
  manual_http_response += "<p>You have successfully processed a raw TCP Socket request from C!</p>";
  manual_http_response += "<marquee>ESP8266 C Fundamentals Protocol Complete.</marquee>";
  manual_http_response += "</body></html>";

  // 6. Push it down the pipe and close the socket
  client.print(manual_http_response);
  Serial.println("Sent HTTP 200 OK Headers + HTML payload.");
  
  // The connection is terminated so the browser knows it has the whole file
}
