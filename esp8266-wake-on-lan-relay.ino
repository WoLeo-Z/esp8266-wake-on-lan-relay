#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <WakeOnLan.h> // Visit https://github.com/a7md0/WakeOnLan for Installation

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

const char* MACAddress = "10:FF:E0:E0:14:20";
const char* BroadcastAddress = "192.168.71.100"; // 192.168.0.255

const char* url = "https://SERVER_IP:PORT/count";
const unsigned long POLL_INTERVAL_MS = 10000;

WiFiUDP UDP;
WakeOnLan WOL(UDP);

int lastValue = -1; // We will sync the count from server when first run, see below

void setup() {
  WOL.setRepeat(3, 100);

  IPAddress broadcast;
  broadcast.fromString(BroadcastAddress);
  WOL.setBroadcastAddress(broadcast);

  pinMode(LED_BUILTIN, OUTPUT); // Initialize the LED_BUILTIN pin as an output
  digitalWrite(LED_BUILTIN, HIGH); // Turn the LED off (Yes, HIGH is off)

  Serial.begin(115200);
  Serial.println();
  
  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println();
  Serial.println("Wi-Fi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  digitalWrite(LED_BUILTIN, LOW); // Turn the LED on (Yes, LOW is on)
  delay(300);
  digitalWrite(LED_BUILTIN, HIGH); // Turn the LED off (Yes, HIGH is off)

  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    HTTPClient https;
    
    client.setInsecure();
    client.setTimeout(10000);
    
    Serial.println("Sending HTTP request...");
    
    if (https.begin(client, url)) {
      int httpCode = https.GET();
      
      if (httpCode == HTTP_CODE_OK) {
        String payload = https.getString();
        payload.trim();
        // Serial.print("Payload: ");
        // Serial.println(payload);

        int currentValue = payload.toInt();

        // Sync the count from server when first run
        if (lastValue == -1) {
          Serial.print("Initialize count from server: ");
          Serial.println(payload);
          lastValue = currentValue;
        }

        if (currentValue > lastValue) {
          Serial.println("Sending Magic Packet...");
          WOL.sendMagicPacket(MACAddress);
          Serial.println("Done!");
        } else {
          Serial.println("Waiting...");
        }

        lastValue = currentValue;
      } else {
        Serial.printf("HTTP request failed: %s\n", https.errorToString(httpCode).c_str());
      }
      
      https.end();
    } else {
      Serial.println("Cannot connect to server");
    }

  } else {
    Serial.println("Wi-Fi reconnecting...");
    WiFi.reconnect();
  }
  
  delay(POLL_INTERVAL_MS);
}
