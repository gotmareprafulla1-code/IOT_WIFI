#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>

#define LED_BUILTIN 2
// Must match your Server Access Point credentials exactly
const char *ssid = "shubh";
const char *password = "gotya2405";

//  port 
const int localPort = 5000;

WiFiUDP udp;

void setup() {
  Serial.begin(115200);
  delay(10);

  Serial.println();
  Serial.print("Connecting to Server Wi-Fi: ");
  Serial.println(ssid);
 pinMode(LED_BUILTIN, OUTPUT);
  // Connect to the Access Point
  WiFi.begin(ssid, password);

  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Connected to Access Point!");
  Serial.print("Client Local IP Address: ");
  Serial.println(WiFi.localIP()); 

  // Begin listening for UDP packets from the server
  udp.begin(localPort);
  Serial.print("Listening for UDP data on port: ");
  Serial.println(localPort);
}

void loop() {
  // Check if a UDP packet has arrived from the server
  int packetSize = udp.parsePacket();
  
  if (packetSize) {
    int incomingData = 0;
    
    // Read the raw binary integer payload directly into our variable memory
    int len = udp.read((uint8_t*)&incomingData, sizeof(incomingData));
    
    if (len == sizeof(incomingData)) {
      
      // Print the integer data sent by the server straight to your Serial Monitor
      if(incomingData>10)
      {
         digitalWrite(LED_BUILTIN, HIGH); // Inverted logic: LOW = ON
      }
      if(incomingData<11)
      {
        digitalWrite(LED_BUILTIN, LOW);
      }
      Serial.print("Received Data from Server: ");
      Serial.println(incomingData);
    }
  }
  
  delay(10); 
}
